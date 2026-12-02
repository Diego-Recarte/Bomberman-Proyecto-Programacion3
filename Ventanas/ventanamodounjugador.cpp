#include "ventanamodounjugador.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

VentanaModoUnJugador::VentanaModoUnJugador(QWidget* padre) : QWidget(padre){
    setObjectName("pantallaModoUnJugador");


    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet("QWidget#pantallaModoUnJugador { border-image: url(:/fondoseleccion) 0 0 0 0 stretch stretch; }");


    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);

    QLabel* titulo = new QLabel("SELECCIONAR MODO", this);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet("font-size: 40px; font-weight: bold; color: white;");

    btnUnJugador = new QPushButton("1. Un jugador", this);
    btnUnJugador->setFixedSize(350, 70);
    btnUnJugador->setStyleSheet("font-size: 20px; background-color: #27ae60; color: white; border-radius: 10px;");

    btnDosJugadores = new QPushButton("2. Cooperativo en red", this);
    btnDosJugadores->setFixedSize(350, 70);
    btnDosJugadores->setStyleSheet("font-size: 20px; background-color: #2980b9; color: white; border-radius: 10px;");

    btnVolver = new QPushButton("Volver", this);
    btnVolver->setFixedSize(350, 70);
    btnVolver->setStyleSheet("font-size: 20px; background-color: #e67e22; color: white; border-radius: 10px;");

    layout->addWidget(titulo);
    layout->addSpacing(30);
    layout->addWidget(btnUnJugador);
    layout->addWidget(btnDosJugadores);
    layout->addWidget(btnVolver);

    connect(btnUnJugador, &QPushButton::clicked, this, &VentanaModoUnJugador::unJugadorSolicitado);
    connect(btnDosJugadores, &QPushButton::clicked, this, &VentanaModoUnJugador::dosJugadoresSolicitado);
    connect(btnVolver, &QPushButton::clicked, this, &VentanaModoUnJugador::volverSolicitado);
}
