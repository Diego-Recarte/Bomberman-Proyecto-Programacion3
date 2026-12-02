#include "ventanaseleccionnivel.h"
#include "boton.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

VentanaSeleccionNivel::VentanaSeleccionNivel(QWidget* padre) : QWidget(padre){

    setObjectName("pantallaSeleccionNivel");


    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet("QWidget#pantallaSeleccionNivel { border-image: url(:/fondoseleccion) 0 0 0 0 stretch stretch; }");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);

    QLabel* titulo = new QLabel("SELECCIONAR NIVEL", this);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet("font-size: 40px; font-weight: bold; color: white;");
    layout->addWidget(titulo);

    btnNivel1 = new Boton(this, "Nivel 1: Fortaleza Básica", 350, 70, "#27ae60");
    btnNivel2 = new Boton(this, "Nivel 2: Laberinto Subterráneo", 350, 70, "#2980b9");
    btnNivel3 = new Boton(this, "Nivel 3: Ciudadela Infernal", 350, 70, "#c0392b");
    btnVolver = new Boton(this, "Volver", 350, 70, "#e67e22");

    layout->addWidget(btnNivel1->obtenerBoton());
    layout->addWidget(btnNivel2->obtenerBoton());
    layout->addWidget(btnNivel3->obtenerBoton());

    layout->addWidget(btnVolver->obtenerBoton());

    connect(btnNivel1->obtenerBoton(), &QPushButton::clicked, this, [this]() { emit nivelSolicitado(1); });
    connect(btnNivel2->obtenerBoton(), &QPushButton::clicked, this, [this]() { emit nivelSolicitado(2); });
    connect(btnNivel3->obtenerBoton(), &QPushButton::clicked, this, [this]() { emit nivelSolicitado(3); });
     connect(btnVolver->obtenerBoton(), &QPushButton::clicked, this, &VentanaSeleccionNivel::volverSolicitado);
}

VentanaSeleccionNivel::~VentanaSeleccionNivel(){
    delete btnNivel1;
    delete btnNivel2;
    delete btnNivel3;

    delete btnVolver;
}
void VentanaSeleccionNivel::actualizarBloqueos(int nivelDesbloqueado){
    btnNivel1->obtenerBoton()->setEnabled(true);
    btnNivel2->obtenerBoton()->setEnabled(nivelDesbloqueado >= 2);
    btnNivel3->obtenerBoton()->setEnabled(nivelDesbloqueado >= 3);

}