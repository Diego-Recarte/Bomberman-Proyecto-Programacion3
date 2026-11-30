#include "ventanajuego.h"
#include "controladorjuego.h"
#include "popout.h"
#include <QBrush>
#include <QFont>
#include <QGraphicsTextItem>
#include <QPen>
#include <QPixmap>
#include "panelvida.h"
#include <QGraphicsPixmapItem>
#include <QPushButton>
#include <QIcon>
#include <QResizeEvent>

VentanaJuego::VentanaJuego(){
    setWindowTitle("Bomberman - Mi primera ventana");
    escena = new QGraphicsScene(this);
    setScene(escena);
    escena->setSceneRect(0, 0, 1500, 770);

    const QPixmap fondo(":/ladrillosfondo.jpg");
    if (!fondo.isNull()){
        const QPixmap imagenAjustada = fondo.scaled(1500,770,Qt::IgnoreAspectRatio,Qt::SmoothTransformation);

        escena->setBackgroundBrush(QBrush(imagenAjustada));
    }else{
        escena->setBackgroundBrush(QBrush(Qt::yellow));
    }




    controlador = new ControladorJuego(escena);

    crearInterfaz();



    temporizadorNivel = new QTimer(this);
    iniciarCronometro(tiempoInicial);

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
    showFullScreen();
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

void VentanaJuego::crearInterfaz()
{
    if (escena == nullptr) {
        return;
    }


    QPixmap imagenReloj(":/reloj");

    itemReloj = new QGraphicsPixmapItem(imagenReloj);

    if (!imagenReloj.isNull()) {
        itemReloj->setPixmap(imagenReloj.scaled( 200, 200, Qt::KeepAspectRatio, Qt::SmoothTransformation ) );
    }

    itemReloj->setPos(960, 320);
    itemReloj->setZValue(102);
    escena->addItem(itemReloj);

    posicionBaseRelojX = itemReloj->x();
    posicionBaseRelojY = itemReloj->y();

    textoTiempo = escena->addText("");
    textoTiempo->setDefaultTextColor(Qt::white);
    textoTiempo->setFont(QFont("Arial", 60, QFont::Bold));
    textoTiempo->setPos(1150, 370);
    textoTiempo->setZValue(102);

    textoVida = escena->addText("");
    textoVida->setDefaultTextColor(Qt::white);
    textoVida->setFont(QFont("Arial", 12, QFont::Bold));
    textoVida->setPos(20, 45);
    textoVida->setZValue(102);
    panelVida = new PanelVida(escena, 1000, 50);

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
    } else if (controlador->obtenerCantidadEnemigos() == 0) {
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
        qDebug() << "2: emit sonarDano";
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
}

void VentanaJuego::finalizarPartida(bool victoria){
    if (estadoPartida != EstadoPartida::EnCurso) {
        return;
    }

    estadoPartida = victoria? EstadoPartida::Victoria: EstadoPartida::Derrota;
    if (controlador != nullptr) {
        if (victoria) {
            controlador->mostrarVictoriaJugador();
        } else {
            controlador->mostrarMuerteJugador();
        }
    }

    emit solicitudEfecto(victoria ? "victoria" : "derrota");

    if (temporizadorMovimiento != nullptr) {
        temporizadorMovimiento->stop();
    }

    detenerCronometro();

    const QString titulo = victoria ? "¡Victoria!" : "¡Derrota!";
    const QString mensaje = victoria
        ? "¡Has superado el nivel!"
        : "Se terminó la partida. ¡Inténtalo de nuevo!";
    popoutResultado = new Popout(titulo, mensaje,
                                 "Volver al menú principal", this);
    connect(popoutResultado, &Popout::accionSolicitada,
            this, &VentanaJuego::volverMenuSolicitado);
    connect(popoutResultado, &QDialog::rejected,
            this, &VentanaJuego::volverMenuSolicitado);
    popoutResultado->open();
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
        itemReloj->setPos(posicionBaseRelojX,posicionBaseRelojY);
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
        finalizarPartida(false);
    }
}


void VentanaJuego::resizeEvent(QResizeEvent* evento){
    QGraphicsView::resizeEvent(evento);

    if (btnAjustes != nullptr) {
        btnAjustes->move(width() - btnAjustes->width() - 20, 20);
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
