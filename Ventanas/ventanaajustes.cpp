#include "ventanaajustes.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QSlider>
#include <QPushButton>

#include "boton.h"
#include "sistemausuarios.h"

VentanaAjustes::VentanaAjustes(SistemaUsuarios& sistema, QWidget* padre): QWidget(padre), sistemaUsuarios(sistema){
    setObjectName("pantallaAjustes");


    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet("QWidget#pantallaAjustes { border-image: url(:/fondomusica) 0 0 0 0 stretch stretch; }");

    QVBoxLayout* principal = new QVBoxLayout(this);

    QLabel* titulo = new QLabel("Ajustes de audio", this);
    titulo->setAlignment(Qt::AlignCenter);

    QLabel* textoMusica = new QLabel("Música", this);
    sliderMusica = new QSlider(Qt::Horizontal, this);
    sliderMusica->setRange(0, 100);
    etiquetaMusica = new QLabel("50%", this);

    QLabel* textoEfectos = new QLabel("Efectos", this);
    sliderEfectos = new QSlider(Qt::Horizontal, this);
    sliderEfectos->setRange(0, 100);
    etiquetaEfectos = new QLabel("50%", this);

    btnVolver = new Boton(this, "Volver", 250, 70, "#2980b9");

    principal->addStretch();
    principal->addWidget(titulo);
    principal->addWidget(textoMusica);
    principal->addWidget(sliderMusica);
    principal->addWidget(etiquetaMusica);
    principal->addWidget(textoEfectos);
    principal->addWidget(sliderEfectos);
    principal->addWidget(etiquetaEfectos);
    principal->addWidget(btnVolver->obtenerBoton(), 0, Qt::AlignCenter);
    principal->addStretch();

    connect(sliderMusica, &QSlider::valueChanged, this, &VentanaAjustes::cambiarMusica);
    connect(sliderEfectos, &QSlider::valueChanged, this, &VentanaAjustes::cambiarEfectos);
    connect(btnVolver->obtenerBoton(), &QPushButton::clicked, this, &VentanaAjustes::volver);
}

VentanaAjustes::~VentanaAjustes(){
    delete btnVolver;
}

void VentanaAjustes::cargarValores(){
    Usuario* usuario = sistemaUsuarios.obtenerUsuarioActivo();

    if (usuario == nullptr){
        return;
    }

    sliderMusica->setValue(usuario->obtenerVolumenMusica());
    sliderEfectos->setValue(usuario->obtenerVolumenEfectos());

    emit volumenMusicaCambiado(sliderMusica->value());
    emit volumenEfectosCambiado(sliderEfectos->value());
}

void VentanaAjustes::cambiarMusica(int volumen){
    etiquetaMusica->setText(QString::number(volumen) + "%");

    Usuario* usuario = sistemaUsuarios.obtenerUsuarioActivo();

    if (usuario != nullptr){
        usuario->establecerVolumenMusica(volumen);
    }

    emit volumenMusicaCambiado(volumen);
}

void VentanaAjustes::cambiarEfectos(int volumen){
    etiquetaEfectos->setText(QString::number(volumen) + "%");

    Usuario* usuario = sistemaUsuarios.obtenerUsuarioActivo();

    if (usuario != nullptr){
        usuario->establecerVolumenEfectos(volumen);
    }

    emit volumenEfectosCambiado(volumen);
}

void VentanaAjustes::volver(){
    sistemaUsuarios.guardarUsuariosEnArchivo();
    emit volverSolicitado();
}

