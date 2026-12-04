#include "ventanainstrucciones.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

VentanaInstrucciones::VentanaInstrucciones(QWidget* padre): QWidget(padre) {
   setObjectName("pantallaInstrucciones");


    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet("QWidget#pantallaInstrucciones { border-image: url(:/instruccionesinicial) 0 0 0 0 stretch stretch; }");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);


    btnSalir = new QPushButton("Salir", this);
    btnSalir->setFixedSize(350, 70);
    btnSalir->setStyleSheet("font-size: 20px; background-color: #27ae60; color: white; border-radius: 10px;");

    layout->addSpacing(800);
    layout->addWidget(btnSalir);

     connect(btnSalir, &QPushButton::clicked, this, &VentanaInstrucciones::salirSolicitado);
}