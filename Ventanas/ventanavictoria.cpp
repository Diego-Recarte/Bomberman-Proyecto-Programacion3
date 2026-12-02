#include "ventanavictoria.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

VentanaVictoria::VentanaVictoria(QWidget* padre) : QWidget(padre){

    setObjectName("pantallaVictoria");


    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet("QWidget#pantallaVictoria { border-image: url(:/fondocompletado) 0 0 0 0 stretch stretch; }");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);

    QLabel* titulo = new QLabel("", this);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet("font-size: 48px; font-weight: bold; color: #27ae60;");

    QLabel* mensaje = new QLabel("¡Has superado el nivel!", this);
    mensaje->setAlignment(Qt::AlignCenter);
    mensaje->setStyleSheet("font-size: 24px; color: white;");

    imagenTrofeo = new QLabel(this);
    imagenTrofeo->setAlignment(Qt::AlignCenter);
    imagenTrofeo->hide();

    textoTrofeo = new QLabel(this);
    textoTrofeo->setAlignment(Qt::AlignCenter);
    textoTrofeo->setStyleSheet("font-size: 22px; color: #f1c40f;");
    textoTrofeo->hide();

    btnSiguiente = new QPushButton("Siguiente nivel", this);
    btnSiguiente->setFixedSize(350, 70);
    btnSiguiente->setStyleSheet("font-size: 20px; background-color: #27ae60; color: white; border-radius: 10px;");

    btnMenu = new QPushButton("Volver al menú", this);
    btnMenu->setFixedSize(350, 70);
    btnMenu->setStyleSheet("font-size: 20px; background-color: #e67e22; color: white; border-radius: 10px;");

    layout->addWidget(imagenTrofeo);
    layout->addWidget(textoTrofeo);
    layout->addWidget(titulo);
    layout->addWidget(mensaje);
    layout->addSpacing(30);
    layout->addWidget(btnSiguiente);
    layout->addWidget(btnMenu);

    connect(btnSiguiente, &QPushButton::clicked, this, &VentanaVictoria::siguienteNivelSolicitado);
    connect(btnMenu, &QPushButton::clicked, this, &VentanaVictoria::volverMenuSolicitado);
}

void VentanaVictoria::configurar(int numeroTrofeo, bool modoLibre){
    btnSiguiente->setText(modoLibre ? "Jugar de nuevo" : "Siguiente nivel");

    if (numeroTrofeo >= 1) {
        imagenTrofeo->setPixmap(Trofeos::imagen(numeroTrofeo, 160));
        textoTrofeo->setText("¡Nuevo trofeo: " + Trofeos::nombre(numeroTrofeo) + "!");
        imagenTrofeo->show();
        textoTrofeo->show();
    } else {
        imagenTrofeo->hide();
        textoTrofeo->hide();
    }
}