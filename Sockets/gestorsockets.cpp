#include "gestorsockets.h"
#include "descubridorred.h"

#include <QDir>
#include <algorithm>
#include <QFile>
#include <QHostAddress>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QRandomGenerator>
#include <QStandardPaths>
#include <QTimer>
#include <QUuid>

GestorSockets::GestorSockets(QObject* parent) : QObject(parent)
{
    const QString carpeta = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(carpeta);
    rutaRanking = carpeta + "/ranking_compartido.json";
}

void GestorSockets::iniciar(const QString& host, quint16 puerto)
{
    autodescubrimiento = host.isEmpty();
    hostServidor = host;
    puertoServidor = puerto;

    const bool hostLocal = hostServidor == QStringLiteral("127.0.0.1")
        || hostServidor == QStringLiteral("localhost")
        || hostServidor == QStringLiteral("::1");

    servidor = new QTcpServer(this);
    connect(servidor, &QTcpServer::newConnection, this, &GestorSockets::aceptarConexiones);
    if (!autodescubrimiento && hostLocal) {
        esServidor = servidor->listen(QHostAddress::AnyIPv4, puertoServidor);
        if (esServidor) {
            cargarRanking();
        }
    }

    if (autodescubrimiento || esServidor) {
        descubridor = new DescubridorRed(this);
        connect(descubridor, &DescubridorRed::servidorEncontrado, this, [this](const QString& hostEncontrado) {
            if (cliente != nullptr && cliente->state() != QAbstractSocket::UnconnectedState) {
                return;
            }
            hostServidor = hostEncontrado;
            conectarAlServidor();
        });
        connect(descubridor, &DescubridorRed::servidorNoEncontrado, this, [this]() {
            if (!autodescubrimiento || esServidor || (cliente != nullptr && cliente->state() != QAbstractSocket::UnconnectedState)) {
                return;
            }
            if (servidor->listen(QHostAddress::AnyIPv4, puertoServidor)) {
                esServidor = true;
                cargarRanking();
                descubridor->iniciar(true);
                hostServidor = QStringLiteral("127.0.0.1");
                conectarAlServidor();
            } else {
                descubridor->buscar();
            }
        });
        descubridor->iniciar(esServidor);
    }

    if (esServidor) {
        hostServidor = QStringLiteral("127.0.0.1");
    }
    if (!autodescubrimiento || esServidor) {
        conectarAlServidor();
    }
}

void GestorSockets::conectarAlServidor()
{
    if (hostServidor.isEmpty()) {
        if (descubridor != nullptr) {
            descubridor->buscar();
        }
        return;
    }

    if (cliente == nullptr) {
        cliente = new QTcpSocket(this);
        connect(cliente, &QTcpSocket::connected, this, [this]() {
            reconexionProgramada = false;
            conexionFallida = false;
            emit conexionCambiada(true, esServidor
                ? QStringLiteral("Servidor local listo")
                : QStringLiteral("Conectado al servidor de ranking"));
            enviarPendientes();
        });
        connect(cliente, &QTcpSocket::readyRead, this, &GestorSockets::procesarDatosServidor);
        connect(cliente, &QTcpSocket::disconnected, this, &GestorSockets::servidorDesconectado);
        connect(cliente, &QTcpSocket::errorOccurred, this, [this](QAbstractSocket::SocketError) {
            if (cliente->state() == QAbstractSocket::UnconnectedState) {
                conexionFallida = true;
                emit conexionCambiada(false, cliente->errorString());
                if (inicioSesionPendiente) {
                    inicioSesionPendiente = false;
                    solicitudesPendientes.clear();
                    emit inicioSesionRespondido(false, QStringLiteral("No se pudo contactar al servidor de sesiones. ") + cliente->errorString());
                }
                if (autodescubrimiento && !esServidor && descubridor != nullptr) {
                    hostServidor.clear();
                    descubridor->buscar();
                } else {
                    programarReconexion();
                }
            }
        });
    } else {
        cliente->abort();
        bufferCliente.clear();
    }
    cliente->connectToHost(hostServidor, puertoServidor);
}

void GestorSockets::programarReconexion()
{
    if (reconexionProgramada) {
        return;
    }
    reconexionProgramada = true;
    QTimer::singleShot(1200, this, [this]() {
        reconexionProgramada = false;
        conectarAlServidor();
    });
}

void GestorSockets::aceptarConexiones()
{
    while (servidor != nullptr && servidor->hasPendingConnections()) {
        QTcpSocket* socket = servidor->nextPendingConnection();
        buffersServidor.insert(socket, QByteArray());
        connect(socket, &QTcpSocket::readyRead, this, &GestorSockets::procesarDatosCliente);
        connect(socket, &QTcpSocket::disconnected, this, &GestorSockets::clienteDesconectado);
    }
}

void GestorSockets::solicitarInicioSesion(const QString& nombre)
{
    if (!autodescubrimiento && conexionFallida && (cliente == nullptr || cliente->state() != QAbstractSocket::ConnectedState)) {
        emit inicioSesionRespondido(false, QStringLiteral("No se pudo contactar al servidor de sesiones."));
        return;
    }
    if (inicioSesionPendiente) {
        emit inicioSesionRespondido(false, QStringLiteral("Ya se está validando otra sesión."));
        return;
    }

    inicioSesionPendiente = true;
    nombreSesionSolicitada = nombre;
    enviarSolicitud({{QStringLiteral("tipo"), QStringLiteral("iniciar_sesion")},
                     {QStringLiteral("nombre"), nombre}});
}

void GestorSockets::cerrarSesion()
{
    if (nombreSesion.isEmpty()) {
        return;
    }
    enviarSolicitud({{QStringLiteral("tipo"), QStringLiteral("cerrar_sesion")},
                     {QStringLiteral("nombre"), nombreSesion}});
    nombreSesion.clear();
}

void GestorSockets::eliminarCuentaActiva()
{
    if (nombreSesion.isEmpty()) {
        return;
    }
    enviarSolicitud({{QStringLiteral("tipo"), QStringLiteral("eliminar_jugador")},
                     {QStringLiteral("nombre"), nombreSesion}});
    nombreSesion.clear();
}

void GestorSockets::actualizarRanking(const QString& rankingJson)
{
    QJsonParseError error;
    const QJsonDocument documento = QJsonDocument::fromJson(rankingJson.toUtf8(), &error);
    if (error.error != QJsonParseError::NoError || !documento.isArray()) {
        return;
    }
    enviarSolicitud({{QStringLiteral("tipo"), QStringLiteral("actualizar_ranking")},
                     {QStringLiteral("jugadores"), documento.array()}});
}

void GestorSockets::solicitarRanking()
{
    enviarSolicitud({{QStringLiteral("tipo"), QStringLiteral("obtener_ranking")}});
}

void GestorSockets::procesarComandoSala(const QString& comandoJson)
{
    QJsonParseError error;
    const QJsonDocument documento = QJsonDocument::fromJson(comandoJson.toUtf8(), &error);
    if (error.error == QJsonParseError::NoError && documento.isObject()) {
        enviarSolicitud(documento.object());
    }
}

void GestorSockets::procesarEventoCooperativo(const QString& eventoJson)
{
    QJsonParseError error;
    const QJsonDocument documento = QJsonDocument::fromJson(eventoJson.toUtf8(), &error);
    if (error.error != QJsonParseError::NoError || !documento.isObject() || eventoJson.toUtf8().size() > 4096) return;
    enviarSolicitud({{QStringLiteral("tipo"), QStringLiteral("cooperativo_publicar")},
                     {QStringLiteral("evento"), documento.object()}});
}

void GestorSockets::enviarSolicitud(const QJsonObject& solicitud)
{
    if (cliente == nullptr || cliente->state() != QAbstractSocket::ConnectedState) {
        solicitudesPendientes.enqueue(solicitud);
        return;
    }
    cliente->write(QJsonDocument(solicitud).toJson(QJsonDocument::Compact) + '\n');
}

void GestorSockets::enviarPendientes()
{
    while (!solicitudesPendientes.isEmpty()) {
        cliente->write(QJsonDocument(solicitudesPendientes.dequeue()).toJson(QJsonDocument::Compact) + '\n');
    }
}

void GestorSockets::procesarDatosCliente()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (socket == nullptr) {
        return;
    }

    QByteArray& buffer = buffersServidor[socket];
    buffer += socket->readAll();
    while (true) {
        const qsizetype finLinea = buffer.indexOf('\n');
        if (finLinea < 0) {
            break;
        }
        const QByteArray linea = buffer.left(finLinea);
        buffer.remove(0, finLinea + 1);
        const QJsonDocument documento = QJsonDocument::fromJson(linea);
        if (documento.isObject()) {
            procesarSolicitud(socket, documento.object());
        }
    }
}

void GestorSockets::procesarSolicitud(QTcpSocket* socket, const QJsonObject& solicitud)
{
    const QString tipo = solicitud.value(QStringLiteral("tipo")).toString();
    if (tipo == QStringLiteral("iniciar_sesion")) {
        const QString nombre = solicitud.value(QStringLiteral("nombre")).toString().trimmed();
        if (nombre.isEmpty()) {
            responder(socket, {{QStringLiteral("tipo"), QStringLiteral("inicio_sesion")},
                               {QStringLiteral("aceptado"), false},
                               {QStringLiteral("mensaje"), QStringLiteral("El nombre de usuario no es válido.")}});
            return;
        }

        QTcpSocket* sesionExistente = socketsPorSesion.value(nombre, nullptr);
        if (sesionExistente != nullptr && sesionExistente != socket) {
            responder(socket, {{QStringLiteral("tipo"), QStringLiteral("inicio_sesion")},
                               {QStringLiteral("aceptado"), false},
                               {QStringLiteral("mensaje"), QStringLiteral("Esta cuenta ya está conectada en otra sesión.")}});
            return;
        }

        quitarDeSala(sesionesPorSocket.value(socket));
        liberarSesion(socket);
        sesionesPorSocket.insert(socket, nombre);
        socketsPorSesion.insert(nombre, socket);
        responder(socket, {{QStringLiteral("tipo"), QStringLiteral("inicio_sesion")},
                           {QStringLiteral("aceptado"), true},
                           {QStringLiteral("mensaje"), QStringLiteral("Sesión autorizada.")}});
        enviarRanking(socket);
        return;
    }

    if (tipo == QStringLiteral("cerrar_sesion")) {
        quitarDeSala(sesionesPorSocket.value(socket));
        liberarSesion(socket);
        responder(socket, {{QStringLiteral("tipo"), QStringLiteral("sesion_cerrada")}});
        return;
    }

    if (tipo == QStringLiteral("eliminar_jugador")) {
        const QString nombre = solicitud.value(QStringLiteral("nombre")).toString();
        if (sesionesPorSocket.value(socket) != nombre) {
            return;
        }
        quitarDeSala(nombre);
        liberarSesion(socket);
        if (puntajes.remove(nombre) > 0) {
            guardarRanking();
            difundirRanking();
        }
        return;
    }

    if (tipo == QStringLiteral("obtener_ranking")) {
        enviarRanking(socket);
        return;
    }

    const QString usuario = sesionesPorSocket.value(socket);
    if (tipo == QStringLiteral("cooperativo_publicar")) {
        const QString idSala = salaPorUsuario.value(usuario);
        const QJsonObject sala = salas.value(idSala);
        const QJsonValue eventoValor = solicitud.value(QStringLiteral("evento"));
        if (usuario.isEmpty() || idSala.isEmpty() || !sala.value(QStringLiteral("iniciada")).toBool()
            || !eventoValor.isObject() || QJsonDocument(eventoValor.toObject()).toJson(QJsonDocument::Compact).size() > 4096) {
            return;
        }
        const QJsonObject envelope{{QStringLiteral("tipo"), QStringLiteral("cooperativo_evento")},
                                   {QStringLiteral("jugador"), usuario},
                                   {QStringLiteral("evento"), eventoValor.toObject()}};
        const QByteArray datos = QJsonDocument(envelope).toJson(QJsonDocument::Compact) + '\n';
        const QJsonArray jugadores = sala.value(QStringLiteral("jugadores")).toArray();
        for (const QJsonValue& jugador : jugadores) {
            QTcpSocket* miembro = socketsPorSesion.value(jugador.toString(), nullptr);
            if (miembro != nullptr && miembro->state() == QAbstractSocket::ConnectedState) miembro->write(datos);
        }
        return;
    }

    if (tipo == QStringLiteral("listar_salas")) {
        if (usuario.isEmpty()) {
            responder(socket, {{QStringLiteral("tipo"), QStringLiteral("sala_error")},
                               {QStringLiteral("mensaje"), QStringLiteral("Inicia sesión para ver las salas.")}});
        } else {
            QJsonArray disponibles;
            for (const QJsonObject& sala : salas) {
                if (!sala.value(QStringLiteral("iniciada")).toBool()) {
                    QJsonObject resumen{{QStringLiteral("id"), sala.value(QStringLiteral("id"))},
                                        {QStringLiteral("nombre"), sala.value(QStringLiteral("nombre"))},
                                        {QStringLiteral("admin"), sala.value(QStringLiteral("admin"))},
                                        {QStringLiteral("jugadores"), sala.value(QStringLiteral("jugadores")).toArray().size()},
                                        {QStringLiteral("maxJugadores"), sala.value(QStringLiteral("maxJugadores"))},
                                        {QStringLiteral("inicioAutomatico"), sala.value(QStringLiteral("inicioAutomatico"))}};
                    disponibles.append(resumen);
                }
            }
            responder(socket, {{QStringLiteral("tipo"), QStringLiteral("lista_salas")},
                               {QStringLiteral("salas"), disponibles}});
        }
        return;
    }

    if (tipo == QStringLiteral("crear_sala")) {
        if (usuario.isEmpty()) {
            responder(socket, {{QStringLiteral("tipo"), QStringLiteral("sala_error")},
                               {QStringLiteral("mensaje"), QStringLiteral("Inicia sesión para crear una sala.")}});
            return;
        }
        if (salaPorUsuario.contains(usuario)) quitarDeSala(usuario);
        const QString id = QUuid::createUuid().toString(QUuid::WithoutBraces);
        QJsonArray jugadores;
        jugadores.append(usuario);
        QJsonObject sala{{QStringLiteral("id"), id},
                         {QStringLiteral("nombre"), solicitud.value(QStringLiteral("nombre")).toString().trimmed().left(32)},
                         {QStringLiteral("admin"), usuario},
                         {QStringLiteral("jugadores"), jugadores},
                         {QStringLiteral("maxJugadores"), std::clamp(solicitud.value(QStringLiteral("maxJugadores")).toInt(5), 2, 5)},
                         {QStringLiteral("inicioAutomatico"), solicitud.value(QStringLiteral("inicioAutomatico")).toBool()},
                         {QStringLiteral("iniciada"), false}};
        if (sala.value(QStringLiteral("nombre")).toString().isEmpty()) sala.insert(QStringLiteral("nombre"), QStringLiteral("Sala de %1").arg(usuario));
        salas.insert(id, sala);
        salaPorUsuario.insert(usuario, id);
        difundirSala({{QStringLiteral("tipo"), QStringLiteral("sala_estado")}, {QStringLiteral("sala"), sala}});
        publicarSalas();
        return;
    }

    if (tipo == QStringLiteral("unirse_sala")) {
        const QString id = solicitud.value(QStringLiteral("idSala")).toString();
        if (usuario.isEmpty() || !salas.contains(id)) {
            responder(socket, {{QStringLiteral("tipo"), QStringLiteral("sala_error")},
                               {QStringLiteral("mensaje"), QStringLiteral("La sala ya no está disponible.")}});
            return;
        }
        QJsonObject sala = salas.value(id);
        QJsonArray jugadores = sala.value(QStringLiteral("jugadores")).toArray();
        if (sala.value(QStringLiteral("iniciada")).toBool() || jugadores.size() >= sala.value(QStringLiteral("maxJugadores")).toInt()) {
            responder(socket, {{QStringLiteral("tipo"), QStringLiteral("sala_error")},
                               {QStringLiteral("mensaje"), QStringLiteral("La sala está llena o ya comenzó.")}});
            return;
        }
        if (salaPorUsuario.value(usuario) == id) {
            responder(socket, {{QStringLiteral("tipo"), QStringLiteral("sala_error")},
                               {QStringLiteral("mensaje"), QStringLiteral("Ya estás en esta sala.")}});
            return;
        }
        if (salaPorUsuario.contains(usuario)) quitarDeSala(usuario);
        jugadores.append(usuario);
        sala.insert(QStringLiteral("jugadores"), jugadores);
        salas.insert(id, sala);
        salaPorUsuario.insert(usuario, id);
        const bool iniciarAhora = sala.value(QStringLiteral("inicioAutomatico")).toBool()
            && jugadores.size() == sala.value(QStringLiteral("maxJugadores")).toInt();
        if (iniciarAhora) {
            sala.insert(QStringLiteral("iniciada"), true);
            sala.insert(QStringLiteral("semilla"), static_cast<qint64>(QRandomGenerator::global()->generate()));
            salas.insert(id, sala);
            difundirSala({{QStringLiteral("tipo"), QStringLiteral("sala_iniciada")}, {QStringLiteral("sala"), sala}});
            publicarSalas();
        } else {
            difundirSala({{QStringLiteral("tipo"), QStringLiteral("sala_estado")}, {QStringLiteral("sala"), sala}});
            publicarSalas();
        }
        return;
    }

    if (tipo == QStringLiteral("salir_sala")) {
        quitarDeSala(usuario);
        return;
    }

    if (tipo == QStringLiteral("iniciar_sala")) {
        const QString id = salaPorUsuario.value(usuario);
        QJsonObject sala = salas.value(id);
        const QJsonArray jugadores = sala.value(QStringLiteral("jugadores")).toArray();
        if (id.isEmpty() || sala.value(QStringLiteral("admin")).toString() != usuario
            || sala.value(QStringLiteral("inicioAutomatico")).toBool() || jugadores.size() < 2) {
            responder(socket, {{QStringLiteral("tipo"), QStringLiteral("sala_error")},
                               {QStringLiteral("mensaje"), QStringLiteral("Solo el administrador puede iniciar la sala, y deben ser al menos dos jugadores.")}});
            return;
        }
        sala.insert(QStringLiteral("iniciada"), true);
        sala.insert(QStringLiteral("semilla"), static_cast<qint64>(QRandomGenerator::global()->generate()));
        salas.insert(id, sala);
        difundirSala({{QStringLiteral("tipo"), QStringLiteral("sala_iniciada")}, {QStringLiteral("sala"), sala}});
        publicarSalas();
        return;
    }

    if (tipo == QStringLiteral("actualizar_ranking")) {
        const QJsonArray jugadores = solicitud.value(QStringLiteral("jugadores")).toArray();
        bool cambio = false;
        for (const QJsonValue& valor : jugadores) {
            if (!valor.isObject()) {
                continue;
            }
            QJsonObject jugador = valor.toObject();
            const QString nombre = jugador.value(QStringLiteral("nombre")).toString().trimmed();
            if (nombre.isEmpty()) {
                continue;
            }
            jugador.insert(QStringLiteral("nombre"), nombre);
            jugador.insert(QStringLiteral("nivel"), qMax(1, jugador.value(QStringLiteral("nivel")).toInt(1)));
            jugador.insert(QStringLiteral("trofeos"), qMax(0, jugador.value(QStringLiteral("trofeos")).toInt()));

            const QJsonObject existente = puntajes.value(nombre);
            const int nivel = qMax(existente.value(QStringLiteral("nivel")).toInt(), jugador.value(QStringLiteral("nivel")).toInt());
            const int trofeos = qMax(existente.value(QStringLiteral("trofeos")).toInt(), jugador.value(QStringLiteral("trofeos")).toInt());
            QJsonObject combinado{{QStringLiteral("nombre"), nombre},
                                  {QStringLiteral("nivel"), nivel},
                                  {QStringLiteral("trofeos"), trofeos}};
            if (existente != combinado) {
                puntajes.insert(nombre, combinado);
                cambio = true;
            }
        }

        if (cambio) {
            guardarRanking();
            difundirRanking();
        }
    }
}

void GestorSockets::responder(QTcpSocket* socket, const QJsonObject& respuesta)
{
    if (socket != nullptr && socket->state() == QAbstractSocket::ConnectedState) {
        socket->write(QJsonDocument(respuesta).toJson(QJsonDocument::Compact) + '\n');
    }
}

void GestorSockets::enviarRanking(QTcpSocket* socket)
{
    responder(socket, {{QStringLiteral("tipo"), QStringLiteral("ranking")},
                       {QStringLiteral("jugadores"), rankingOrdenado()}});
}

void GestorSockets::difundirRanking()
{
    const QJsonObject mensaje{{QStringLiteral("tipo"), QStringLiteral("ranking")},
                              {QStringLiteral("jugadores"), rankingOrdenado()}};
    const QByteArray datos = QJsonDocument(mensaje).toJson(QJsonDocument::Compact) + '\n';
    for (QTcpSocket* socket : buffersServidor.keys()) {
        if (socket->state() == QAbstractSocket::ConnectedState) {
            socket->write(datos);
        }
    }
}

QJsonArray GestorSockets::rankingOrdenado() const
{
    QList<QJsonObject> jugadores = puntajes.values();
    std::sort(jugadores.begin(), jugadores.end(), [](const QJsonObject& a, const QJsonObject& b) {
        const int puntajeA = a.value(QStringLiteral("nivel")).toInt() * a.value(QStringLiteral("trofeos")).toInt();
        const int puntajeB = b.value(QStringLiteral("nivel")).toInt() * b.value(QStringLiteral("trofeos")).toInt();
        if (puntajeA != puntajeB) {
            return puntajeA > puntajeB;
        }
        return a.value(QStringLiteral("nombre")).toString().localeAwareCompare(b.value(QStringLiteral("nombre")).toString()) < 0;
    });

    QJsonArray resultado;
    for (const QJsonObject& jugador : jugadores) {
        resultado.append(jugador);
    }
    return resultado;
}

void GestorSockets::cargarRanking()
{
    QFile archivo(rutaRanking);
    if (!archivo.open(QIODevice::ReadOnly)) {
        return;
    }
    const QJsonDocument documento = QJsonDocument::fromJson(archivo.readAll());
    if (!documento.isArray()) {
        return;
    }
    for (const QJsonValue& valor : documento.array()) {
        const QJsonObject jugador = valor.toObject();
        const QString nombre = jugador.value(QStringLiteral("nombre")).toString().trimmed();
        if (!nombre.isEmpty()) {
            puntajes.insert(nombre, jugador);
        }
    }
}

void GestorSockets::guardarRanking()
{
    QFile archivo(rutaRanking);
    if (archivo.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        archivo.write(QJsonDocument(rankingOrdenado()).toJson(QJsonDocument::Indented));
    }
}

void GestorSockets::liberarSesion(QTcpSocket* socket)
{
    const QString nombre = sesionesPorSocket.take(socket);
    if (!nombre.isEmpty() && socketsPorSesion.value(nombre) == socket) {
        socketsPorSesion.remove(nombre);
    }
}

void GestorSockets::procesarDatosServidor()
{
    if (cliente == nullptr) {
        return;
    }
    bufferCliente += cliente->readAll();
    while (true) {
        const qsizetype finLinea = bufferCliente.indexOf('\n');
        if (finLinea < 0) {
            break;
        }
        const QByteArray linea = bufferCliente.left(finLinea);
        bufferCliente.remove(0, finLinea + 1);
        const QJsonDocument documento = QJsonDocument::fromJson(linea);
        if (!documento.isObject()) {
            continue;
        }
        const QJsonObject respuesta = documento.object();
        const QString tipo = respuesta.value(QStringLiteral("tipo")).toString();
        if (tipo == QStringLiteral("inicio_sesion")) {
            inicioSesionPendiente = false;
            const bool aceptado = respuesta.value(QStringLiteral("aceptado")).toBool();
            if (aceptado) {
                nombreSesion = nombreSesionSolicitada;
            }
            nombreSesionSolicitada.clear();
            emit inicioSesionRespondido(aceptado, respuesta.value(QStringLiteral("mensaje")).toString());
        } else if (tipo == QStringLiteral("ranking")) {
            emit rankingRecibido(QString::fromUtf8(QJsonDocument(respuesta.value(QStringLiteral("jugadores")).toArray())
                                                    .toJson(QJsonDocument::Compact)));
        } else if (tipo.startsWith(QStringLiteral("sala_")) || tipo == QStringLiteral("lista_salas")) {
            emit eventoSalaRecibido(QString::fromUtf8(QJsonDocument(respuesta).toJson(QJsonDocument::Compact)));
        } else if (tipo == QStringLiteral("cooperativo_evento")) {
            emit eventoCooperativoRecibido(QString::fromUtf8(QJsonDocument(respuesta).toJson(QJsonDocument::Compact)));
        }
    }
}

void GestorSockets::clienteDesconectado()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (socket == nullptr) {
        return;
    }
    quitarDeSala(sesionesPorSocket.value(socket));
    liberarSesion(socket);
    buffersServidor.remove(socket);
    socket->deleteLater();
}

void GestorSockets::difundirSala(const QJsonObject& evento)
{
    const QByteArray datos = QJsonDocument(evento).toJson(QJsonDocument::Compact);
    for (QTcpSocket* socket : buffersServidor.keys()) {
        if (sesionesPorSocket.contains(socket) && socket->state() == QAbstractSocket::ConnectedState) {
            socket->write(datos + '\n');
        }
    }
}

void GestorSockets::publicarSalas()
{
    for (QTcpSocket* socket : buffersServidor.keys()) {
        if (!sesionesPorSocket.contains(socket) || socket->state() != QAbstractSocket::ConnectedState) continue;
        QJsonArray disponibles;
        for (const QJsonObject& sala : salas) {
            if (sala.value(QStringLiteral("iniciada")).toBool()) continue;
            disponibles.append(QJsonObject{{QStringLiteral("id"), sala.value(QStringLiteral("id"))},
                                           {QStringLiteral("nombre"), sala.value(QStringLiteral("nombre"))},
                                           {QStringLiteral("admin"), sala.value(QStringLiteral("admin"))},
                                           {QStringLiteral("jugadores"), sala.value(QStringLiteral("jugadores")).toArray().size()},
                                           {QStringLiteral("maxJugadores"), sala.value(QStringLiteral("maxJugadores"))},
                                           {QStringLiteral("inicioAutomatico"), sala.value(QStringLiteral("inicioAutomatico"))}});
        }
        responder(socket, {{QStringLiteral("tipo"), QStringLiteral("lista_salas")},
                           {QStringLiteral("salas"), disponibles}});
    }
}

void GestorSockets::quitarDeSala(const QString& usuario, bool notificar)
{
    const QString id = salaPorUsuario.take(usuario);
    if (id.isEmpty() || !salas.contains(id)) return;
    QJsonObject sala = salas.value(id);
    if (sala.value(QStringLiteral("admin")).toString() == usuario) {
        const QJsonArray miembros = sala.value(QStringLiteral("jugadores")).toArray();
        salas.remove(id);
        if (notificar) {
            for (const QJsonValue& miembro : miembros) {
                if (miembro.toString() == usuario) continue;
                QTcpSocket* socketMiembro = socketsPorSesion.value(miembro.toString(), nullptr);
                responder(socketMiembro, {{QStringLiteral("tipo"), QStringLiteral("cooperativo_evento")},
                                          {QStringLiteral("jugador"), usuario},
                                          {QStringLiteral("evento"), QJsonObject{{QStringLiteral("accion"), QStringLiteral("salir")}}}});
                responder(socketMiembro, {{QStringLiteral("tipo"), QStringLiteral("cooperativo_evento")},
                                          {QStringLiteral("jugador"), usuario},
                                          {QStringLiteral("evento"), QJsonObject{{QStringLiteral("accion"), QStringLiteral("sala_cerrada")}}}});
            }
            difundirSala({{QStringLiteral("tipo"), QStringLiteral("sala_cerrada")}, {QStringLiteral("id"), id}});
        }
        publicarSalas();
        return;
    }
    QJsonArray jugadores = sala.value(QStringLiteral("jugadores")).toArray();
    for (qsizetype i = jugadores.size() - 1; i >= 0; --i) {
        if (jugadores.at(i).toString() == usuario) jugadores.removeAt(i);
    }
    sala.insert(QStringLiteral("jugadores"), jugadores);
    salas.insert(id, sala);
    if (notificar) {
        const QByteArray salida = QJsonDocument(QJsonObject{
            {QStringLiteral("tipo"), QStringLiteral("cooperativo_evento")},
            {QStringLiteral("jugador"), usuario},
            {QStringLiteral("evento"), QJsonObject{{QStringLiteral("accion"), QStringLiteral("salir")}}}
        }).toJson(QJsonDocument::Compact) + '\n';
        for (const QJsonValue& miembro : jugadores) {
            QTcpSocket* socketMiembro = socketsPorSesion.value(miembro.toString(), nullptr);
            if (socketMiembro != nullptr && socketMiembro->state() == QAbstractSocket::ConnectedState) {
                socketMiembro->write(salida);
            }
        }
    }
    if (notificar) difundirSala({{QStringLiteral("tipo"), QStringLiteral("sala_estado")}, {QStringLiteral("sala"), sala}});
    publicarSalas();
}

void GestorSockets::servidorDesconectado()
{
    bufferCliente.clear();
    nombreSesion.clear();
    inicioSesionPendiente = false;
    conexionFallida = true;
    emit conexionCambiada(false, QStringLiteral("Se perdió la conexión con el servidor de ranking."));
    if (autodescubrimiento && !esServidor && descubridor != nullptr) {
        hostServidor.clear();
        descubridor->buscar();
    } else {
        programarReconexion();
    }
}
