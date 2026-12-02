#include "panelcuenta.h"
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPropertyAnimation>
#include <QIcon>

PanelCuenta::PanelCuenta(QWidget* padre) : QWidget(padre){
    QHBoxLayout* principal = new QHBoxLayout(this);
    principal->setContentsMargins(0, 0, 0, 0);
    principal->setSpacing(0);

    pestana = new QPushButton(this);
    pestana->setIcon(QIcon(":/iconocuenta"));
    pestana->setIconSize(QSize(34, 34));
    pestana->setFixedSize(ANCHO_PESTANA, 100);
    pestana->setCursor(Qt::PointingHandCursor);
    pestana->setToolTip("Cuenta");
    pestana->setFocusPolicy(Qt::NoFocus);
    pestana->setStyleSheet(
        "QPushButton { background-color: #e67e22; border: none;"
        " border-top-left-radius: 12px; border-bottom-left-radius: 12px; }"
        "QPushButton:hover { background-color: #d35400; }");

    QVBoxLayout* columnaPestana = new QVBoxLayout();
    columnaPestana->addStretch();
    columnaPestana->addWidget(pestana);
    columnaPestana->addStretch();

    contenido = new QFrame(this);
    contenido->setObjectName("contenidoCuenta");
    contenido->setFixedWidth(ANCHO_CONTENIDO);
    contenido->setStyleSheet("#contenidoCuenta { background-color: rgba(20, 20, 30, 235); border-left: 3px solid #e67e22; }");

    QVBoxLayout* columna = new QVBoxLayout(contenido);
    columna->setContentsMargins(20, 20, 20, 20);
    columna->setSpacing(15);

    QLabel* titulo = new QLabel("CUENTA", contenido);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet("font-size: 26px; font-weight: bold; color: #e67e22;");

    btnCerrarSesion = new QPushButton("Cerrar sesión", contenido);
    btnCerrarSesion->setFixedHeight(60);
    btnCerrarSesion->setCursor(Qt::PointingHandCursor);
    btnCerrarSesion->setStyleSheet("font-size: 18px; background-color: #e67e22; color: white; border-radius: 10px;");

    btnBorrarCuenta = new QPushButton("Borrar cuenta", contenido);
    btnBorrarCuenta->setFixedHeight(60);
    btnBorrarCuenta->setCursor(Qt::PointingHandCursor);
    btnBorrarCuenta->setStyleSheet("font-size: 18px; background-color: #922b21; color: white; border-radius: 10px;");

    columna->addStretch();
    columna->addWidget(titulo);
    columna->addWidget(btnCerrarSesion);
    columna->addWidget(btnBorrarCuenta);
    columna->addStretch();

    principal->addLayout(columnaPestana);
    principal->addWidget(contenido);

    setFixedWidth(ANCHO_CONTENIDO + ANCHO_PESTANA);

    animacion = new QPropertyAnimation(this, "pos", this);
    animacion->setDuration(250);
    animacion->setEasingCurve(QEasingCurve::InOutCubic);

    connect(pestana, &QPushButton::clicked, this, &PanelCuenta::alternar);
    connect(btnCerrarSesion, &QPushButton::clicked, this, &PanelCuenta::cerrarSesionSolicitado);
    connect(btnBorrarCuenta, &QPushButton::clicked, this, &PanelCuenta::borrarCuentaSolicitado);
}

void PanelCuenta::alternar(){
    abierto = !abierto;
    animacion->stop();
    animacion->setStartValue(pos());
    animacion->setEndValue(QPoint(abierto ? anchoPadre - width() : anchoPadre - ANCHO_PESTANA, y()));
    animacion->start();
    raise();
}

void PanelCuenta::ajustarGeometria(int ancho, int alto){
    anchoPadre = ancho;
    int altoPanel = 360;
    setFixedHeight(altoPanel);
    animacion->stop();
     int x = abierto ? anchoPadre - width() : anchoPadre - ANCHO_PESTANA;
    move(x, (alto - altoPanel) / 2);
    raise();
}