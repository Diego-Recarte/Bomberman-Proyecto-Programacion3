#include "ventanaseleccionnivel.h"
#include "boton.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPixmap>
#include <QImage>
#include <QIcon>




QPushButton* VentanaSeleccionNivel::crearBotonNivel(const QString& recurso, const QString& tooltip){

    QPixmap normal = QPixmap(recurso).scaled(TAMANO_IMAGEN, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    QImage imagenGris = normal.toImage().convertToFormat(QImage::Format_Grayscale8);
    QPixmap gris = QPixmap::fromImage(imagenGris.convertToFormat(QImage::Format_ARGB32));
    gris.setMask(normal.mask());

    QIcon icono;
    icono.addPixmap(normal, QIcon::Normal);
    icono.addPixmap(gris, QIcon::Disabled);

    QPushButton* boton = new QPushButton(this);
    boton->setIcon(icono);
    boton->setIconSize(TAMANO_IMAGEN);
    boton->setFixedSize(TAMANO_IMAGEN.width() + 20, TAMANO_IMAGEN.height() + 20);
    boton->setCursor(Qt::PointingHandCursor);
    boton->setToolTip(tooltip);
    boton->setStyleSheet(
        "QPushButton {"
        "   background-color: rgba(0, 0, 0, 130);"
        "   border: 3px solid white;"
        "   border-radius: 15px;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(0, 0, 0, 90);"
        "   border-color: #f1c40f;"
        "}"
        "QPushButton:pressed {"
        "   background-color: rgba(0, 0, 0, 180);"
        "}"
        "QPushButton:disabled {"
        "   background-color: rgba(0, 0, 0, 180);"
        "   border-color: #7f8c8d;"
        "}"
        );
    return boton;
}

VentanaSeleccionNivel::VentanaSeleccionNivel(QWidget* padre) : QWidget(padre){
    setObjectName("pantallaSeleccionarNivel");


    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet("QWidget#pantallaSeleccionarNivel { border-image: url(:/fondoseleccion) 0 0 0 0 stretch stretch; }");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(30);

    QLabel* titulo = new QLabel("SELECCIONAR NIVEL", this);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet("font-size: 40px; font-weight: bold; color: white;");
    layout->addWidget(titulo);

    btnNivel1 = crearBotonNivel(":/imagennivel1", "Nivel 1: Fortaleza Básica");
    btnNivel2 = crearBotonNivel(":/imagennivel2", "Nivel 2: Laberinto Subterráneo");
    btnNivel3 = crearBotonNivel(":/imagennivel3", "Nivel 3: Ciudadela Infernal");

    QHBoxLayout* filaNiveles = new QHBoxLayout();
    filaNiveles->setSpacing(40);
    filaNiveles->addStretch();
    filaNiveles->addWidget(btnNivel1);
    filaNiveles->addWidget(btnNivel2);
    filaNiveles->addWidget(btnNivel3);
    filaNiveles->addStretch();
    layout->addLayout(filaNiveles);

    btnVolver = new Boton(this, "VOLVER", 250, 70, "rgba(0, 0, 0, 130)");
    layout->addWidget(btnVolver->obtenerBoton(), 0, Qt::AlignHCenter);

    connect(btnNivel1, &QPushButton::clicked, this, [this]() { emit nivelSolicitado(1); });
    connect(btnNivel2, &QPushButton::clicked, this, [this]() { emit nivelSolicitado(2); });
    connect(btnNivel3, &QPushButton::clicked, this, [this]() { emit nivelSolicitado(3); });
    connect(btnVolver->obtenerBoton(), &QPushButton::clicked, this, &VentanaSeleccionNivel::volverSolicitado);
}

VentanaSeleccionNivel::~VentanaSeleccionNivel(){
    delete btnVolver;
}

void VentanaSeleccionNivel::actualizarBloqueos(int nivelDesbloqueado){
    btnNivel1->setEnabled(true);
    btnNivel2->setEnabled(nivelDesbloqueado >= 2);
    btnNivel3->setEnabled(nivelDesbloqueado >= 3);
}