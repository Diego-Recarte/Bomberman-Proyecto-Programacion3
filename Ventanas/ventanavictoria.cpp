#include "ventanavictoria.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

VentanaVictoria::VentanaVictoria(QWidget* padre) : QWidget(padre){

    setObjectName("pantallaVictoria");


    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet("QWidget#pantallaVictoria { border-image: url(:/fondocompletado) 0 0 0 0 stretch stretch; }");

    textoEstrellas = new QLabel(this);
    textoEstrellas->setAlignment(Qt::AlignCenter);
    textoEstrellas->setStyleSheet(
        "font-size: 45px;"
        "font-weight: bold;"
        "color: #f1c40f;"
        );
    textoEstrellas->hide();
    iconoEstrella = new QLabel(this);
    iconoEstrella->setFixedSize(100,100);
    iconoEstrella->setPixmap(QPixmap(":/estrella").scaled(100, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    iconoEstrella->setAlignment(Qt::AlignCenter);
    iconoEstrella->hide();


    QVBoxLayout* layout = new QVBoxLayout(this);

    QLabel* titulo = new QLabel("", this);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet("font-size: 48px; font-weight: bold; color: #27ae60;");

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

    QHBoxLayout* filaInferior = new QHBoxLayout();
    filaInferior->setSpacing(5);
    filaInferior->setAlignment(Qt::AlignCenter);

    filaInferior->addWidget(iconoEstrella);
    filaInferior->addWidget(textoEstrellas);
    filaInferior->addSpacing(30);
    filaInferior->addWidget(btnSiguiente);
    filaInferior->addWidget(btnMenu);

    layout->addStretch(4);
    layout->addWidget(imagenTrofeo);
    layout->addWidget(textoTrofeo);
    layout->addWidget(titulo);

    layout->addSpacing(5);
    layout->addLayout(filaInferior);
    layout->addStretch(2);

    connect(btnSiguiente, &QPushButton::clicked, this, &VentanaVictoria::siguienteNivelSolicitado);
    connect(btnMenu, &QPushButton::clicked, this, &VentanaVictoria::volverMenuSolicitado);
}

void VentanaVictoria::configurar(int numeroTrofeo, bool modoLibre, int estrellasObtenidas){
    this->estrellasObtenidas = estrellasObtenidas;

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

    if (estrellasObtenidas>=1){
        textoEstrellas->show();
        iconoEstrella->show();
    }else{
        textoEstrellas->hide();
        iconoEstrella->hide();
    }

    textoEstrellas->setText(QString::number(estrellasObtenidas));
    textoEstrellas->show();
}