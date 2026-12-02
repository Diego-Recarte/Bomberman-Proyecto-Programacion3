// ENEMIGOELITE_H
// enemigoelite.h
#ifndef ENEMIGOELITE_H
#define ENEMIGOELITE_H
#include "enemigoPersecutor.h"

class EnemigoElite : public EnemigoPersecutor {
public:
    EnemigoElite(Mapa* mapa, QGraphicsScene* escena, int fila, int columna, int tam, Jugador* jugador);
    void recibirDanio(int cantidad) override { Q_UNUSED(cantidad); }
};
#endif
