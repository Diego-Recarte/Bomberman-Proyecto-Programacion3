#include "paneltrofeos.h"
#include "trofeos.h"
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QPropertyAnimation>
#include <QPainter>
#include <QIcon>
#include "mejoras.h"

PanelTrofeos::PanelTrofeos(QWidget* padre) : QWidget(padre){
    QHBoxLayout* principal = new QHBoxLayout(this);
    principal->setContentsMargins(0, 0, 0, 0);
    principal->setSpacing(0);

    contenido = new QFrame(this);
    contenido->setObjectName("contenidoTrofeos");
    contenido->setFixedWidth(ANCHO_CONTENIDO);
    contenido->setStyleSheet("#contenidoTrofeos { background-color: rgba(20, 20, 30, 235); border-right: 3px solid #f1c40f; }");

    QVBoxLayout* columna = new QVBoxLayout(contenido);
    columna->setContentsMargins(20, 20, 20, 20);

    titulo = new QLabel(contenido);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet("font-size: 26px; font-weight: bold; color: #f1c40f;");
    columna->addWidget(titulo);

    QGridLayout* grilla = new QGridLayout();
    grilla->setSpacing(10);
    for (int i = 0; i < 16; ++i) {
        casillas[i] = new QLabel(contenido);
        casillas[i]->setFixedSize(90, 90);
        casillas[i]->setAlignment(Qt::AlignCenter);
        casillas[i]->setStyleSheet("background-color: rgba(255, 255, 255, 20); border-radius: 10px;");
        grilla->addWidget(casillas[i], i / 4, i % 4);
    }
    columna->addLayout(grilla);

    columna->addSpacing(10);

    QLabel* tituloMejoras = new QLabel("MEJORAS", contenido);
    tituloMejoras->setAlignment(Qt::AlignCenter);
    tituloMejoras->setStyleSheet("font-size: 20px; font-weight: bold; color: #f1c40f;");
    columna->addWidget(tituloMejoras);

    QHBoxLayout* filaMejoras = new QHBoxLayout();
    filaMejoras->setSpacing(10);
    for (int i = 0; i < 4; ++i) {
        tarjetas[i] = new QLabel(contenido);
        tarjetas[i]->setFixedSize(92, 100);
        tarjetas[i]->setAlignment(Qt::AlignCenter);
        tarjetas[i]->setWordWrap(true);
        filaMejoras->addWidget(tarjetas[i]);
    }
    columna->addLayout(filaMejoras);


    columna->addStretch();

    pestana = new QPushButton(this);
    pestana->setIcon(QIcon(Trofeos::imagen(16, 36)));
    pestana->setIconSize(QSize(36, 36));
    pestana->setFixedSize(ANCHO_PESTANA, 100);
    pestana->setCursor(Qt::PointingHandCursor);
    pestana->setToolTip("Trofeos");
    pestana->setFocusPolicy(Qt::NoFocus);
    pestana->setStyleSheet(
        "QPushButton { background-color: #f1c40f; border: none;"
        " border-top-right-radius: 12px; border-bottom-right-radius: 12px; }"
        "QPushButton:hover { background-color: #f39c12; }");

    QVBoxLayout* columnaPestana = new QVBoxLayout();
    columnaPestana->addStretch();
    columnaPestana->addWidget(pestana);
    columnaPestana->addStretch();

    principal->addWidget(contenido);
    principal->addLayout(columnaPestana);

    setFixedWidth(ANCHO_CONTENIDO + ANCHO_PESTANA);
    move(-ANCHO_CONTENIDO, 0);

    animacion = new QPropertyAnimation(this, "pos", this);
    animacion->setDuration(250);
    animacion->setEasingCurve(QEasingCurve::InOutCubic);

    connect(pestana, &QPushButton::clicked, this, &PanelTrofeos::alternar);

    actualizar(0);
}

void PanelTrofeos::alternar(){
    abierto = !abierto;
    animacion->stop();
    animacion->setStartValue(pos());
    animacion->setEndValue(QPoint(abierto ? 0 : -ANCHO_CONTENIDO, y()));
    animacion->start();
    raise();
}

void PanelTrofeos::ajustarAltura(int alto){
    setFixedHeight(alto);
}

void PanelTrofeos::actualizar(int trofeosObtenidos){
    titulo->setText(QString("TROFEOS %1/%2").arg(trofeosObtenidos).arg(16));

    for (int i = 0; i < 16; ++i) {
        QPixmap imagen = Trofeos::imagen(i + 1, 76);

        if (i >= trofeosObtenidos && !imagen.isNull()) {
            QPainter pintor(&imagen);
            pintor.setCompositionMode(QPainter::CompositionMode_SourceAtop);
            pintor.fillRect(imagen.rect(), QColor(0, 0, 0, 210));
            pintor.end();
        }
        casillas[i]->setPixmap(imagen);
    }

    for (int i = 0; i < 4; ++i) {
        if (Mejoras::desbloqueada(i, trofeosObtenidos)) {
            tarjetas[i]->setText(Mejoras::nombre(i));
            tarjetas[i]->setToolTip(Mejoras::descripcion(i));
            tarjetas[i]->setStyleSheet(
                "background-color: rgba(39, 174, 96, 70); border: 2px solid #2ecc71;"
                " border-radius: 10px; color: white; font-size: 13px; font-weight: bold;");
        } else {
            tarjetas[i]->setText(QString("Bloqueado\n%1 trofeos").arg(Mejoras::trofeosRequeridos(i)));
            tarjetas[i]->setToolTip(QString("Consigue %1 trofeos para desbloquearla.").arg(Mejoras::trofeosRequeridos(i)));
            tarjetas[i]->setStyleSheet(
                "background-color: rgba(255, 255, 255, 15); border: 2px solid #555;"
                " border-radius: 10px; color: #888; font-size: 12px;");
        }
    }
}