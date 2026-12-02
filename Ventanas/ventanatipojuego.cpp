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


    btnHistoria = new QPushButton("Historia", this);
    btnHistoria->setFixedSize(350, 70);
    btnHistoria->setStyleSheet(
            "QPushButton {"
            "   background-color: rgba(0, 0, 0, 130);"
            "   color: white;"
            "   border: 2px solid white;"
            "   border-radius: 12px;"
            "   font-size: 40px;"
            "   font-weight: bold;"
            "}"
            "QPushButton:hover {"
            "   background-color: rgba(0, 0, 0, 170);"
            "}"
            "QPushButton:pressed {"
            "   background-color: rgba(0, 0, 0, 210);"
            "}"
            );
    btnCazaFortunas = new QPushButton("CazaTesoros", this);
    btnCazaFortunas->setFixedSize(350, 70);
    btnCazaFortunas->setStyleSheet(
        "QPushButton {"
        "   background-color: rgba(0, 0, 0, 130);"
        "   color: white;"
        "   border: 2px solid white;"
        "   border-radius: 12px;"
        "   font-size: 40px;"
        "   font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(0, 0, 0, 170);"
        "}"
        "QPushButton:pressed {"
        "   background-color: rgba(0, 0, 0, 210);"
        "}"
        );
    btnVolver = new QPushButton("Volver", this);
    btnVolver->setFixedSize(350, 70);
    btnVolver->setStyleSheet("font-size: 20px; background-color: #e67e22; color: white; border-radius: 10px;");


    layout->addSpacing(30);
    layout->addWidget(btnHistoria);
    layout->addWidget(btnCazaFortunas);
    layout->addWidget(btnVolver);

    connect(btnHistoria, &QPushButton::clicked, this, &VentanaTipoJuego::historiaSolicitada);
    connect(btnCazaFortunas, &QPushButton::clicked, this, &VentanaTipoJuego::cazaFortunasSolicitado);
    connect(btnVolver, &QPushButton::clicked, this, &VentanaTipoJuego::volverSolicitado);
}