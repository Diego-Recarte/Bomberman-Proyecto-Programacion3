#include "popout.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

Popout::Popout(const QString& titulo, const QString& mensaje,
               const QString& textoAccion, QWidget* padre)
    : QDialog(padre), botonAccion(this, textoAccion, 340, 58, "#27ae60")
{
    setWindowTitle(titulo);
    setWindowFlags(Qt::Dialog | Qt::WindowTitleHint | Qt::WindowCloseButtonHint);
    setWindowModality(Qt::ApplicationModal);
    setFixedSize(480, 260);
    setStyleSheet(
        "QDialog {"
        "  background-color: #202b38;"
        "  border: 2px solid #ecf0f1;"
        "  border-radius: 14px;"
        "}"
        "QLabel#tituloPopout {"
        "  color: white;"
        "  font-size: 30px;"
        "  font-weight: bold;"
        "}"
        "QLabel#mensajePopout {"
        "  color: #ecf0f1;"
        "  font-size: 18px;"
        "}"
    );

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(28, 24, 28, 24);
    layout->setSpacing(18);

    auto* etiquetaTitulo = new QLabel(titulo, this);
    etiquetaTitulo->setObjectName("tituloPopout");
    etiquetaTitulo->setAlignment(Qt::AlignCenter);

    auto* etiquetaMensaje = new QLabel(mensaje, this);
    etiquetaMensaje->setObjectName("mensajePopout");
    etiquetaMensaje->setAlignment(Qt::AlignCenter);
    etiquetaMensaje->setWordWrap(true);

    layout->addWidget(etiquetaTitulo);
    layout->addWidget(etiquetaMensaje, 1);
    layout->addWidget(botonAccion.obtenerBoton(), 0, Qt::AlignCenter);

    connect(botonAccion.obtenerBoton(), &QPushButton::clicked, this, [this]() {
        emit accionSolicitada();
        accept();
    });
}
