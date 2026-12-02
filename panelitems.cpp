#include "panelitems.h"
#include <QPixmap>

PanelItems::PanelItems(QGraphicsScene* escena, int x, int y): xBase(x), yBase(y)
{
    for (int i = 0; i < MAXIMO; ++i) {
        ultimoItem[i] = TipoItem::Ninguno;
    }

    for (int i = 0; i < MAXIMO; ++i) {
        iconos[i] = new QGraphicsPixmapItem();
        iconos[i]->setPos(xBase + i * 45, yBase);
        iconos[i]->setZValue(102);
        iconos[i]->hide();
        escena->addItem(iconos[i]);
    }

    imagenVida = QPixmap(":/mascorazones").scaled(150, 150, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    imagenVelocidad = QPixmap(":/velocidades").scaled(150, 150, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    imagenBomba = QPixmap(":/masbombas").scaled(150, 150, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    imagenTesoro = QPixmap(":/cofre").scaled(150, 150, Qt::KeepAspectRatio, Qt::SmoothTransformation);
}

PanelItems::~PanelItems(){
    for (int i = 0; i < MAXIMO; ++i) {
        if (iconos[i] != nullptr) {
            if (iconos[i]->scene() != nullptr) {
                iconos[i]->scene()->removeItem(iconos[i]);
            }
            delete iconos[i];
            iconos[i] = nullptr;
        }
    }
}
const QPixmap& PanelItems::imagenPara(TipoItem item) const {
    switch (item) {
    case TipoItem::masVida:    return imagenVida;
    case TipoItem::Velocidad:  return imagenVelocidad;
    case TipoItem::BombaExtra: return imagenBomba;
    case TipoItem::Tesoro:     return imagenTesoro;
    default:                   return imagenVida;
    }
}

void PanelItems::actualizar(const PilaItem& pila){
    int cantidad = pila.obtenerCantidad();
    if (cantidad > MAXIMO) {
        cantidad = MAXIMO;
    }

    for (int i = 0; i < MAXIMO; ++i) {
        if (iconos[i] == nullptr) continue;

        if (i < cantidad) {
            TipoItem item = pila.obtenerItemEn(i);

            if (ultimoItem[i] != item) {
                iconos[i]->setPixmap(imagenPara(item));
                ultimoItem[i] = item;
            }
            iconos[i]->show();
        } else {
            if (ultimoItem[i] != TipoItem::Ninguno) {
                iconos[i]->hide();
                ultimoItem[i] = TipoItem::Ninguno;
            }
        }
    }
}