#include "ventanatipojuego.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

VentanaTipoJuego::VentanaTipoJuego(QWidget* padre) : QWidget(padre){

    setObjectName("pantallaTipoJuego");


    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet("QWidget#pantallaTipoJuego { border-image: url(:/fondoseleccion) 0 0 0 0 stretch stretch; }");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);

    QLabel* titulo = new QLabel("UN JUGADOR", this);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet("font-size: 40px; font-weight: bold; color: white;");

    btnHistoria = new QPushButton("Historia", this);
    btnHistoria->setFixedSize(350, 70);
    btnHistoria->setStyleSheet("font-size: 20px; background-color: #27ae60; color: white; border-radius: 10px;");

    btnCazaFortunas = new QPushButton("Cazafortunas", this);
    btnCazaFortunas->setFixedSize(350, 70);
    btnCazaFortunas->setStyleSheet("font-size: 20px; background-color: #8e44ad; color: white; border-radius: 10px;");

    btnVolver = new QPushButton("Volver", this);
    btnVolver->setFixedSize(350, 70);
    btnVolver->setStyleSheet("font-size: 20px; background-color: #e67e22; color: white; border-radius: 10px;");

    layout->addWidget(titulo);
    layout->addSpacing(30);
    layout->addWidget(btnHistoria);
    layout->addWidget(btnCazaFortunas);
    layout->addWidget(btnVolver);

    connect(btnHistoria, &QPushButton::clicked, this, &VentanaTipoJuego::historiaSolicitada);
    connect(btnCazaFortunas, &QPushButton::clicked, this, &VentanaTipoJuego::cazaFortunasSolicitado);
    connect(btnVolver, &QPushButton::clicked, this, &VentanaTipoJuego::volverSolicitado);
}