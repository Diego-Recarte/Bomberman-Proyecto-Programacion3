#include "ventanacazafortuna.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

 VentanaCazaFortuna::VentanaCazaFortuna(QWidget* padre) : QWidget(padre){

     setObjectName("pantallaCazaFortuna");


     setAttribute(Qt::WA_StyledBackground, true);

     setStyleSheet("QWidget#pantallaCazaFortuna { border-image: url(:/fondocazatesoros) 0 0 0 0 stretch stretch; }");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);

    QLabel* titulo = new QLabel(" ", this);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet("font-size: 40px; font-weight: bold; color: #8e44ad;");

    btnJugar = new QPushButton("Jugar", this);
    btnJugar->setFixedSize(350, 70);
    btnJugar->setStyleSheet("font-size: 20px; background-color: #7f8c8d; color: white; border-radius: 10px;");

    btnSalir = new QPushButton("Salir", this);
    btnSalir->setFixedSize(350, 70);
    btnSalir->setStyleSheet("font-size: 20px; background-color: #7f8c8d; color: white; border-radius: 10px;");

    layout->addStretch(4);
    layout->addSpacing(30);
    layout->addWidget(btnJugar);
    layout->addWidget(btnSalir);
    layout->addStretch(2);

    connect(btnJugar, &QPushButton::clicked, this, &VentanaCazaFortuna::jugarSolicitado);
    connect(btnSalir, &QPushButton::clicked, this, &VentanaCazaFortuna::salirSolicitado);
}