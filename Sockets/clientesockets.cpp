#include "clientesockets.h"

#include "gestorsockets.h"

#include <QByteArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QThread>

ClienteSockets::ClienteSockets(QObject* parent) : QObject(parent), hilo(new QThread(this)), trabajador(new GestorSockets)
{
    const QByteArray hostConfigurado = qgetenv("BOMBERMAN_SERVER_HOST").trimmed();
    host = QString::fromUtf8(hostConfigurado);

    trabajador->moveToThread(hilo);
    connect(hilo, &QThread::started, this, [this]() { emit inicioSolicitado(host, puerto); });
    connect(this, &ClienteSockets::inicioSolicitado, trabajador, &GestorSockets::iniciar, Qt::QueuedConnection);
    connect(this, &ClienteSockets::loginSolicitado, trabajador, &GestorSockets::solicitarInicioSesion, Qt::QueuedConnection);
    connect(this, &ClienteSockets::logoutSolicitado, trabajador, &GestorSockets::cerrarSesion, Qt::QueuedConnection);
    connect(this, &ClienteSockets::eliminarCuentaSolicitada, trabajador, &GestorSockets::eliminarCuentaActiva, Qt::QueuedConnection);
    connect(this, &ClienteSockets::rankingPublicado, trabajador, &GestorSockets::actualizarRanking, Qt::QueuedConnection);
    connect(this, &ClienteSockets::rankingSolicitado, trabajador, &GestorSockets::solicitarRanking, Qt::QueuedConnection);
    connect(this, &ClienteSockets::comandoSalaSolicitado, trabajador, &GestorSockets::procesarComandoSala, Qt::QueuedConnection);
    connect(this, &ClienteSockets::eventoCooperativoSolicitado, trabajador, &GestorSockets::procesarEventoCooperativo, Qt::QueuedConnection);

    connect(trabajador, &GestorSockets::conexionCambiada, this, &ClienteSockets::conexionCambiada, Qt::QueuedConnection);
    connect(trabajador, &GestorSockets::inicioSesionRespondido, this, &ClienteSockets::inicioSesionRespondido, Qt::QueuedConnection);
    connect(trabajador, &GestorSockets::rankingRecibido, this, &ClienteSockets::rankingRecibido, Qt::QueuedConnection);
    connect(trabajador, &GestorSockets::eventoSalaRecibido, this, &ClienteSockets::eventoSalaRecibido, Qt::QueuedConnection);
    connect(trabajador, &GestorSockets::eventoCooperativoRecibido, this, &ClienteSockets::eventoCooperativoRecibido, Qt::QueuedConnection);
    connect(hilo, &QThread::finished, trabajador, &QObject::deleteLater);
}

ClienteSockets::~ClienteSockets()
{
    if (hilo->isRunning()) {
        hilo->quit();
        hilo->wait();
    }
}

void ClienteSockets::iniciar()
{
    if (iniciado) {
        return;
    }
    iniciado = true;
    hilo->start();
}

void ClienteSockets::solicitarInicioSesion(const QString& nombre)
{
    emit loginSolicitado(nombre);
}

void ClienteSockets::cerrarSesion()
{
    emit logoutSolicitado();
}

void ClienteSockets::eliminarCuentaActiva()
{
    emit eliminarCuentaSolicitada();
}

void ClienteSockets::actualizarRanking(const QString& rankingJson)
{
    emit rankingPublicado(rankingJson);
}

void ClienteSockets::solicitarRanking()
{
    emit rankingSolicitado();
}

void ClienteSockets::publicarEventoCooperativo(const QString& eventoJson)
{
    QJsonParseError error;
    const QJsonDocument documento = QJsonDocument::fromJson(eventoJson.toUtf8(), &error);
    if (error.error != QJsonParseError::NoError || !documento.isObject() || eventoJson.toUtf8().size() > 4096) {
        return;
    }
    emit eventoCooperativoSolicitado(QString::fromUtf8(documento.toJson(QJsonDocument::Compact)));
}

void ClienteSockets::listarSalas() {
    emit comandoSalaSolicitado(QStringLiteral("{\"tipo\":\"listar_salas\"}"));
}

void ClienteSockets::crearSala(const QString& nombre, int maxJugadores, bool inicioAutomatico) {
    QJsonObject comando{{QStringLiteral("tipo"), QStringLiteral("crear_sala")},
                        {QStringLiteral("nombre"), nombre},
                        {QStringLiteral("maxJugadores"), maxJugadores},
                        {QStringLiteral("inicioAutomatico"), inicioAutomatico}};
    emit comandoSalaSolicitado(QString::fromUtf8(QJsonDocument(comando).toJson(QJsonDocument::Compact)));
}

void ClienteSockets::unirseASala(const QString& idSala) {
    QJsonObject comando{{QStringLiteral("tipo"), QStringLiteral("unirse_sala")},
                        {QStringLiteral("idSala"), idSala}};
    emit comandoSalaSolicitado(QString::fromUtf8(QJsonDocument(comando).toJson(QJsonDocument::Compact)));
}

void ClienteSockets::salirDeSala() {
    emit comandoSalaSolicitado(QStringLiteral("{\"tipo\":\"salir_sala\"}"));
}

void ClienteSockets::iniciarSala() {
    emit comandoSalaSolicitado(QStringLiteral("{\"tipo\":\"iniciar_sala\"}"));
}
