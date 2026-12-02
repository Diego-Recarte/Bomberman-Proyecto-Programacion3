#include "ventanajuego.h"
#include "controladorjuego.h"
#include <QBrush>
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


    fondoPantalla = QPixmap(":/ladrillosfondo.jpg");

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

    itemReloj->setPos(Panelx, 320);
    itemReloj->setZValue(102);
    escena->addItem(itemReloj);

    posicionBaseRelojX = itemReloj->x();
    posicionBaseRelojY = itemReloj->y();

    textoTiempo = escena->addText("");
    textoTiempo->setDefaultTextColor(Qt::white);
    textoTiempo->setFont(QFont("Arial", 60, QFont::Bold));

    textoTiempo->setPos(Panelx + 190, 370);

    textoTiempo->setZValue(102);

    textoVida = escena->addText("");
    textoVida->setDefaultTextColor(Qt::white);
    textoVida->setFont(QFont("Arial", 12, QFont::Bold));
    textoVida->setPos(20, 45);
    textoVida->setZValue(102);

    panelVida = new PanelVida(escena, Panelx + 40, 50);
    panelItems = new PanelItems(escena, Panelx + 20, 180);



    actualizarInterfazVida();
}
void VentanaJuego::actualizarPartida(){
    if (estadoPartida != EstadoPartida::EnCurso) {
        return;
    }
    if (controlador != nullptr) {
        controlador->actualizar(16);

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

    actualizarTiempo();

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