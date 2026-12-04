#include "ventanajuego.h"
#include "controladorjuego.h"
#include <QBrush>
#include <QColor>
#include <QFont>
#include <QGraphicsTextItem>
#include <QPen>
#include <QPixmap>
#include "panelvida.h"
#include "panelItems.h"
#include <QGraphicsPixmapItem>
#include <QPushButton>
#include <QIcon>
#include <QResizeEvent>
#include <QElapsedTimer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QDateTime>
#include <algorithm>

VentanaJuego::VentanaJuego(const NivelConfiguracion& config) : config(config){
     setWindowTitle("Bomberman - Mi primera ventana");
    escena = new QGraphicsScene(this);
    setScene(escena);

     int xPanel = config.columnas * 70 + 50;
     int anchoPanel = 540;

     int anchoContenido = xPanel + anchoPanel;
     int altoContenido = qMax(770, config.filas * 70);

     int margenIzq = 20;
     int margenDer = 80;
     int margenVertical = 30;

    escena->setSceneRect(-margenIzq, -margenVertical,anchoContenido + margenIzq + margenDer,altoContenido + 2 * margenVertical);


    fondoPantalla = QPixmap(config.fondo);

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);




    controlador = new ControladorJuego(escena,config);

    crearInterfaz(xPanel);



    temporizadorNivel = new QTimer(this);
    iniciarCronometro(config.tiempoSegundos);

    connect(temporizadorNivel,&QTimer::timeout,this,&VentanaJuego::actualizarTiempo);



    temporizadorMovimiento = new QTimer(this);
    connect(temporizadorMovimiento, &QTimer::timeout,this, &VentanaJuego::actualizarPartida);
    temporizadorMovimiento->start(16);

    btnAjustes = new QPushButton(this);
    btnAjustes->setIcon(QIcon(":/altavoz"));
    btnAjustes->setIconSize(QSize(60, 60));
    btnAjustes->setFixedSize(70, 70);
    btnAjustes->setCursor(Qt::PointingHandCursor);
    btnAjustes->setToolTip("Ajustes de audio");
    btnAjustes->setFlat(true);
    btnAjustes->setFocusPolicy(Qt::NoFocus);
    btnAjustes->setStyleSheet(
        "QPushButton {"
        "   background-color: transparent;"
        "   border: none;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(255, 255, 255, 40);"
        "   border-radius: 35px;"
        "}"
        );
    btnAjustes->raise();


    connect(btnAjustes, &QPushButton::clicked, this, &VentanaJuego::ajustesSolicitados);


    setFocusPolicy(Qt::StrongFocus);
    setFocus();
}

VentanaJuego::~VentanaJuego(){
    if (temporizadorMovimiento != nullptr) {
        temporizadorMovimiento->stop();
    }
    delete controlador;
    controlador = nullptr;

    delete panelVida;
    panelVida = nullptr;
    if (temporizadorNivel != nullptr) {
        temporizadorNivel->stop();
    }
    delete panelItems;
    panelItems = nullptr;
}

void VentanaJuego::keyPressEvent(QKeyEvent* evento){
    if (evento == nullptr) {
        return;
    }
    if (estadoPartida != EstadoPartida::EnCurso|| controlador == nullptr) {
        evento->accept();
        return;
    }
    if (controlador->procesarTeclaPresionada(evento)) {
        if (cooperativoActivo) {
            int x = 0, y = 0, alcance = 0;
            if (controlador->consumirBombaCooperativa(x, y, alcance)) {
                const QJsonObject bomba{{QStringLiteral("accion"), QStringLiteral("bomba")},
                                        {QStringLiteral("x"), x}, {QStringLiteral("y"), y},
                                        {QStringLiteral("alcance"), alcance},
                                        {QStringLiteral("duracionMs"), 3000},
                                        {QStringLiteral("timestamp"), QDateTime::currentMSecsSinceEpoch()}};
                emit eventoCooperativoSolicitado(QString::fromUtf8(QJsonDocument(bomba).toJson(QJsonDocument::Compact)));
            }
        }
        evento->accept();
        return;
    }
    QGraphicsView::keyPressEvent(evento);
}

void VentanaJuego::keyReleaseEvent(QKeyEvent* evento)
{
    if (evento == nullptr) {
        return;
    }
    if (controlador != nullptr && controlador->procesarTeclaLiberada(evento)) {
        evento->accept();
        return;
    }
    QGraphicsView::keyReleaseEvent(evento);
}
void VentanaJuego::drawBackground(QPainter* pintor, const QRectF&){
    pintor->save();
    pintor->resetTransform();

    if (fondoEscalado.isNull()) {
        pintor->fillRect(viewport()->rect(), Qt::black);
    } else {
        QRect destino(QPoint(0, 0), fondoEscalado.size());
        destino.moveCenter(viewport()->rect().center());
        pintor->drawPixmap(destino, fondoEscalado);
    }

    pintor->restore();
}
void VentanaJuego::crearInterfaz(int Panelx){
    if (escena == nullptr) {
        return;
    }


    QPixmap imagenReloj(":/reloj");

    itemReloj = new QGraphicsPixmapItem(imagenReloj);

    if (!imagenReloj.isNull()) {
        itemReloj->setPixmap(imagenReloj.scaled( 200, 200, Qt::KeepAspectRatio, Qt::SmoothTransformation ) );
    }

    itemReloj->setPos(Panelx, 330);
    itemReloj->setZValue(102);
    escena->addItem(itemReloj);

    posicionBaseRelojX = itemReloj->x();
    posicionBaseRelojY = itemReloj->y();

    textoTiempo = escena->addText("");
    textoTiempo->setDefaultTextColor(Qt::white);
    textoTiempo->setFont(QFont("Arial", 60, QFont::Bold));

    textoTiempo->setPos(Panelx + 190, 430);

    textoTiempo->setZValue(102);

    textoVida = escena->addText("");
    textoVida->setDefaultTextColor(Qt::white);
    textoVida->setFont(QFont("Arial", 12, QFont::Bold));
    textoVida->setPos(20, 45);
    textoVida->setZValue(102);

    panelVida = new PanelVida(escena, Panelx + 40, 50);
    panelItems = new PanelItems(escena, Panelx + 20, 180);



    if (config.numero==0){

        QPixmap imagenEstrella(":/estrella");

        itemEstrella = new QGraphicsPixmapItem(imagenEstrella.scaled(150, 150, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        itemEstrella->setPos(Panelx + 30, 600);
        itemEstrella->setZValue(102);
        escena->addItem(itemEstrella);

        textoEstrellas = escena->addText("0");
        textoEstrellas->setDefaultTextColor(Qt::white);
        textoEstrellas->setFont(QFont("Arial", 90, QFont::Bold));
        textoEstrellas->setPos(Panelx + 180, 610);
        textoEstrellas->setZValue(102);
    }


    actualizarInterfazVida();
}
void VentanaJuego::actualizarPartida(){
    if (estadoPartida != EstadoPartida::EnCurso) {
        return;
    }
    if (controlador != nullptr) {
        controlador->actualizar(16);
        publicarPosicionCooperativa();

        if (controlador->consumirSonidoBombaColocada()) {
            emit solicitudEfecto("sonarPonerBomba");
        }

        const int explosiones = controlador->consumirExplosionesPendientes();
        for (int i = 0; i < explosiones; ++i) {
            emit solicitudEfecto("sonarExplosion");
        }
    }
    actualizarInterfazVida();
    if (controlador == nullptr || controlador->obtenerVidaActual() <= 0) {
        finalizarPartida(false);
    } else if (controlador->victoriaAlcanzada()) {
        finalizarPartida(true);
    }



    if (textoEstrellas != nullptr) {

        textoEstrellas->setPlainText(QString::number(controlador->obtenerEstrellas()));
    }

    if (controlador->consumirSonidoItemAlcance()) {
        emit solicitudEfecto("itemAlcance");
    }
    if (controlador->consumirSonidoItemBomba()) {
        emit solicitudEfecto("sonarMasBombas");
    }
    if (controlador->consumirSonidoItemVelocidad()) {
        emit solicitudEfecto("sonarVelocidad");
    }
    if (controlador->consumirSonidoItemCura()) {
        emit solicitudEfecto("sonarCurar");
    }
    if (controlador->consumirSonidoItemMasVida()) {
        emit solicitudEfecto("sonarMasVida");
    }
    if (controlador->consumirSonidoPortal()) {
        emit solicitudEfecto("sonarPortal");
    }
    if (controlador->consumirSonidoDano()) {

        emit solicitudEfecto("sonarDano");
    }
    if (controlador->consumirSonidoCaja()) {
        emit solicitudEfecto("sonarCaja");
    }
    if (controlador->consumirSonidoItemEstrella()) {
        emit solicitudEfecto("sonarEstrella");
    }


}
void VentanaJuego::actualizarInterfazVida(){
    if (controlador == nullptr)
    {
        return;
    }

    const int vida = controlador->obtenerVidaActual();
    const int vidaMaxima = controlador->obtenerVidaMaxima();


    if (panelVida != nullptr){
        panelVida->actualizar(vida, vidaMaxima);
    }

    if (panelItems != nullptr) {
        panelItems->actualizar(controlador->obtenerItems());
    }
}

void VentanaJuego::finalizarPartida(bool victoria){
    if (estadoPartida != EstadoPartida::EnCurso) {
        return;
    }
    estadoPartida = victoria ? EstadoPartida::Victoria : EstadoPartida::Derrota;
    if (cooperativoActivo && victoria && !procesandoResultadoCooperativoRemoto) {
        const QJsonObject resultado{{QStringLiteral("accion"), QStringLiteral("resultado")},{QStringLiteral("victoria"), true}};
        emit eventoCooperativoSolicitado(QString::fromUtf8(QJsonDocument(resultado).toJson(QJsonDocument::Compact)));
    }
    if (controlador != nullptr) {
        if (victoria) {
            controlador->mostrarVictoriaJugador();
        } else {
            controlador->mostrarMuerteJugador();
        }
    }

    emit solicitudEfecto(victoria ? "victoria" : "derrota");

    if (controlador != nullptr) {
        controlador->bloquearEntrada();
    }

    detenerCronometro();

    emit partidaFinalizada(victoria);
}

void VentanaJuego::iniciarCronometro(int segundos){
    tiempoRestante = segundos;
    if (textoTiempo != nullptr) {
        textoTiempo->setPlainText(QString::fromStdString(std::to_string(tiempoRestante)));
    }

    if (temporizadorNivel != nullptr) {
        temporizadorNivel->start(1000);
    }
}

void VentanaJuego::detenerCronometro(){
    if (temporizadorNivel != nullptr) {
        temporizadorNivel->stop();
    }

    if (itemReloj != nullptr) {
        itemReloj->setPos(posicionBaseRelojX, posicionBaseRelojY);
    }
}
void VentanaJuego::actualizarTiempo(){
    if (estadoPartida != EstadoPartida::EnCurso) {
        return;
    }

    if (tiempoRestante > 0) {
        --tiempoRestante;
    }

    if (textoTiempo != nullptr) {
        textoTiempo->setPlainText(QString::fromStdString(std::to_string(tiempoRestante)));
    }

    if (cooperativoActivo && config.tiempoSegundos - tiempoRestante > 0
        && (config.tiempoSegundos - tiempoRestante) % 60 == 0 && controlador != nullptr) {
        const int oleada = (config.tiempoSegundos - tiempoRestante) / 60;
        controlador->agregarOleadaCooperativa(oleada, obtenerPosicionesJugadoresEnCasillas());
    }

    if (tiempoRestante == 0) {
        detenerCronometro();

        if (config.elitesAlAcabarTiempo && !elitesInvocados) {
            elitesInvocados = true;
            tiempoExtraActivo = true;
            controlador->invocarElites(3);

            tiempoRestante = 30;
            if (textoTiempo != nullptr) {
                textoTiempo->setPlainText(QString::fromStdString(std::to_string(tiempoRestante)));
            }
            if (temporizadorNivel != nullptr) {
                temporizadorNivel->start(1000);
            }
        } else {
            finalizarPartida(false);
        }
    }
}

void VentanaJuego::resizeEvent(QResizeEvent* evento){
    QGraphicsView::resizeEvent(evento);

    if (btnAjustes != nullptr) {
        btnAjustes->move(width() - btnAjustes->width() - 20, 20);
    }

    if (escena != nullptr) {
        fitInView(escena->sceneRect(), Qt::KeepAspectRatio);
    }
    if (!fondoPantalla.isNull()) {
        fondoEscalado = fondoPantalla.scaled(viewport()->size(), Qt::KeepAspectRatioByExpanding,Qt::SmoothTransformation);
    }
}

void VentanaJuego::pausar(){
    if (pausado || estadoPartida != EstadoPartida::EnCurso) {
        return;
    }

    pausado = true;

    if (temporizadorMovimiento != nullptr) {
        temporizadorMovimiento->stop();
    }

    if (temporizadorNivel != nullptr) {
        temporizadorNivel->stop();
    }
}

void VentanaJuego::reanudar(){
    if (!pausado) {
        return;
    }

    pausado = false;

    if (estadoPartida != EstadoPartida::EnCurso) {
        return;
    }

    if (temporizadorMovimiento != nullptr && temporizadorNivel != nullptr) {
        temporizadorMovimiento->start(16);
         temporizadorNivel->start(1000);
    }


    setFocus();
}


void VentanaJuego::detenerTodo(){
    if (temporizadorMovimiento != nullptr) {
        temporizadorMovimiento->stop();
    }
    if (temporizadorNivel != nullptr) {
        temporizadorNivel->stop();
    }
}

bool VentanaJuego::tesoroRecogido() const {
    return controlador != nullptr && controlador->tesoroRecogido();
}












void VentanaJuego::configurarCooperativo(const QStringList& jugadores, const QString& usuarioLocal) {
    jugadoresCooperativos = jugadores.mid(0, 5);
    usuarioCooperativoLocal = usuarioLocal;
    cooperativoActivo = !usuarioCooperativoLocal.isEmpty() && jugadoresCooperativos.size() > 1;
    if (controlador != nullptr) controlador->establecerModoCooperativo(cooperativoActivo);
    if (!cooperativoActivo) return;

    config.tiempoSegundos = 300;
    detenerCronometro();
    iniciarCronometro(300);

    const QColor colores[] = {QColor("#e74c3c"), QColor("#3498db"), QColor("#2ecc71"), QColor("#f1c40f"), QColor("#9b59b6")};
    for (int i = 0; i < jugadoresCooperativos.size(); ++i) {
        const QString& jugador = jugadoresCooperativos.at(i);
        indicesJugadores.insert(jugador, i);
        if (jugador == usuarioCooperativoLocal) {
            controlador->establecerPuntoSpawn(i);
            continue;
        }
        auto* avatar = new QGraphicsRectItem(0, 0, 30, 30);
        avatar->setPen(Qt::NoPen);
        avatar->setBrush(QBrush(colores[i % 5]));
        avatar->setZValue(2);
        avatar->setPos(controlador->obtenerPosicionSpawn(i));
        avatar->setVisible(true);
        escena->addItem(avatar);
        avataresRemotos.insert(jugador, avatar);
    }
    relojPosicionCooperativa.start();
}

void VentanaJuego::publicarPosicionCooperativa() {
    if (!cooperativoActivo || controlador == nullptr || !relojPosicionCooperativa.isValid()
        || relojPosicionCooperativa.elapsed() < 66) return;
    relojPosicionCooperativa.restart();
    const QPointF posicion = controlador->obtenerPosicionJugador();
    const QJsonObject evento{{QStringLiteral("accion"), QStringLiteral("estado")},
                             {QStringLiteral("x"), qRound(posicion.x())},
                             {QStringLiteral("y"), qRound(posicion.y())}};
    emit eventoCooperativoSolicitado(QString::fromUtf8(QJsonDocument(evento).toJson(QJsonDocument::Compact)));
}

void VentanaJuego::procesarEventoCooperativo(const QString& envelopeJson) {
    if (!cooperativoActivo) return;
    QJsonParseError error;
    const QJsonDocument documento = QJsonDocument::fromJson(envelopeJson.toUtf8(), &error);
    if (error.error != QJsonParseError::NoError || !documento.isObject()) return;
    const QJsonObject envelope = documento.object();
    if (envelope.value(QStringLiteral("tipo")).toString() != QStringLiteral("cooperativo_evento")) return;
    const QString nombre = envelope.value(QStringLiteral("jugador")).toString();
    if (nombre.isEmpty() || nombre == usuarioCooperativoLocal) return;
    const QJsonObject evento = envelope.value(QStringLiteral("evento")).toObject();
    const QString accion = evento.value(QStringLiteral("accion")).toString();
    if (accion == QStringLiteral("sala_cerrada")) {
        finalizarPartida(false);
    } else if (accion == QStringLiteral("salir")) {
        QGraphicsRectItem* avatar = avataresRemotos.take(nombre);
        if (avatar != nullptr) {
            if (avatar->scene() != nullptr) avatar->scene()->removeItem(avatar);
            delete avatar;
        }
        indicesJugadores.remove(nombre);
        jugadoresCooperativos.removeAll(nombre);
    } else if (!avataresRemotos.contains(nombre)) {
        return;
    } else if (accion == QStringLiteral("estado")) {
        const qreal x = evento.value(QStringLiteral("x")).toDouble(-1);
        const qreal y = evento.value(QStringLiteral("y")).toDouble(-1);
        if (x < 0 || y < 0 || x > config.columnas * 70 || y > config.filas * 70) return;
        QGraphicsRectItem* avatar = avataresRemotos.value(nombre, nullptr);
        if (avatar != nullptr) {
            avatar->setPos(x, y);
            avatar->setVisible(true);
        }
    } else if (accion == QStringLiteral("bomba") && controlador != nullptr) {
        const qint64 ahora = QDateTime::currentMSecsSinceEpoch();
        const qint64 timestamp = static_cast<qint64>(evento.value(QStringLiteral("timestamp")).toDouble(ahora));
        const int duracion = std::clamp(evento.value(QStringLiteral("duracionMs")).toInt(3000), 1, 3000);
        const qint64 transcurrido = std::clamp<qint64>(ahora - timestamp, 0, duracion);
        const int restante = duracion - static_cast<int>(transcurrido);
        if (restante > 0) {
            // El protocolo de ColaBomba recibe coordenadas del mundo en píxeles
            // como (fila=y, columna=x), aunque derive la casilla para colisiones.
            controlador->colocarBombaRemota(evento.value(QStringLiteral("x")).toInt(-1),
                                             evento.value(QStringLiteral("y")).toInt(-1),
                                             evento.value(QStringLiteral("alcance")).toInt(3), restante);
        }
    } else if (accion == QStringLiteral("resultado") && evento.value(QStringLiteral("victoria")).toBool()) {
        procesandoResultadoCooperativoRemoto = true;
        finalizarPartida(true);
        procesandoResultadoCooperativoRemoto = false;
    }
}

QList<QPoint> VentanaJuego::obtenerPosicionesJugadoresEnCasillas() const {
    QList<QPoint> posiciones;
    if (controlador == nullptr) return posiciones;
    constexpr qreal tamanoCelda = 70.0;
    constexpr qreal offsetCentroJugador = 7.0; // Jugador::obtenerFila/ColumnaActual usa tamaño / 4.
    const QPointF propia = controlador->obtenerPosicionJugador();
    posiciones.append(QPoint(static_cast<int>((propia.x() + offsetCentroJugador) / tamanoCelda),  static_cast<int>((propia.y() + offsetCentroJugador) / tamanoCelda)));
    for (QGraphicsRectItem* avatar : avataresRemotos) {
        if (avatar == nullptr || !avatar->isVisible()) continue;
        posiciones.append(QPoint(static_cast<int>((avatar->x() + offsetCentroJugador) / tamanoCelda), static_cast<int>((avatar->y() + offsetCentroJugador) / tamanoCelda)));
    }
    return posiciones;
}

int VentanaJuego::obtenerEstrellas() const {
    return controlador != nullptr ? controlador->obtenerEstrellas() : 0;
}
