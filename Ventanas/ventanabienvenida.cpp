#include "ventanabienvenida.h"

#include <QVBoxLayout>
#include <QPushButton>

VentanaBienvenida::VentanaBienvenida(QWidget* padre): QWidget(padre)
{
    setObjectName("pantallaBienvenida");


    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet("QWidget#pantallaBienvenida { border-image: url(:/fondoinicial) 0 0 0 0 stretch stretch; }");
    QVBoxLayout* principal = new QVBoxLayout(this);
    principal->setSpacing(40);


    QPushButton* btnInicioSesion = new QPushButton("Iniciar sesión", this);

    QPushButton* btnCrearCuenta = new QPushButton("Crear cuenta", this);

    QPushButton* btnSalir = new QPushButton("Salir", this );

    btnInicioSesion->setFixedSize(300, 70);
    btnCrearCuenta->setFixedSize(300, 70);
    btnSalir->setFixedSize(300, 70);

    principal->addStretch(4);

    principal->addWidget(btnInicioSesion, 0, Qt::AlignHCenter);

    principal->addWidget(btnCrearCuenta, 0, Qt::AlignHCenter);

    principal->addWidget(btnSalir, 0, Qt::AlignHCenter);


    principal->addStretch(2);

    connect(btnInicioSesion,&QPushButton::clicked,this,&VentanaBienvenida::inicioSesionSolicitado);

    connect(btnCrearCuenta,&QPushButton::clicked,this,&VentanaBienvenida::registroSolicitado);

    connect(btnSalir,&QPushButton::clicked,this,&VentanaBienvenida::salirSolicitado);
}