#ifndef PANELITEMS_H
#define PANELITEMS_H

#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include "../Item/pilaitem.h"

class PanelItems {
public:
    PanelItems(QGraphicsScene* escena, int x, int y);
    ~PanelItems();

    void actualizar(const PilaItem& pila);

private:

    static const int MAXIMO = 12;
    QPixmap imagenVida;
    QPixmap imagenVelocidad;
    QPixmap imagenBomba;
    QPixmap imagenTesoro;

    TipoItem ultimoItem[MAXIMO];

    QGraphicsPixmapItem* iconos[MAXIMO];
    int xBase;
    int yBase;

    const QPixmap& imagenPara(TipoItem item) const;
};

#endif// PANELITEMS_H
