#include "ventanaderrota.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

VentanaDerrota::VentanaDerrota(QWidget* padre) : QWidget(padre){
    setObjectName("pantallaDerrota");


    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet("QWidget#pantallaDerrota{ border-image: url(:/fondofallido) 0 0 0 0 stretch stretch; }");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);


    btnReintentar = new QPushButton("Reintentar", this);
    btnReintentar->setFixedSize(350, 70);
    btnReintentar->setStyleSheet(
        "font-size: 20px;"
        "background-color: rgba(0, 0, 0, 140);"
        "color: white;"
        "border-radius: 10px;"
        );
    btnSalir = new QPushButton("Salir", this);
    btnSalir->setFixedSize(350, 70);
    btnSalir->setStyleSheet(
        "font-size: 20px;"
        "background-color: rgba(0, 0, 0, 140);"
        "color: white;"
        "border-radius: 10px;"
        );
    layout->addStretch(4);
    layout->addSpacing(30);
    layout->addWidget(btnReintentar);
    layout->addWidget(btnSalir);
    layout->addStretch(2);

    connect(btnReintentar, &QPushButton::clicked, this, &VentanaDerrota::reintentarSolicitado);
    connect(btnSalir, &QPushButton::clicked, this, &VentanaDerrota::salirSolicitado);
}