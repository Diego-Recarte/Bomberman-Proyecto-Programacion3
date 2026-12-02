#include "enemigoelite.h"

#include "enemigoelite.h"
#include <QBrush>

EnemigoElite::EnemigoElite(Mapa* mapa, QGraphicsScene* escena, int fila, int columna, int tam, Jugador* jugador) : EnemigoPersecutor(mapa, escena, fila, columna, tam, jugador){
    if (personaje != nullptr) personaje->setBrush(QBrush(Qt::black));
}