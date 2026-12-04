#ifndef MAPA_H
#define MAPA_H

#include "celda.h"
#include <QPoint>
#include <QVector>
class Mapa{
public:


Mapa(int filas, int columnas, int tamanoCelda);
~Mapa();
bool colocarTesoroEnCaja();
void crearMapa(int porcentajeCajas, int porcentajeFuertes, int cantidadSpawns = 1);
QPoint obtenerPuntoSpawn(int indice) const;
void dibujar(QGraphicsScene* escena, int tamanoJugador);
bool esObstaculo(int fila, int columna) const;
bool esPared(int fila, int columna) const;
Celda* obtenerCelda(int fila, int columna);

int obtenerFilas() const;
int obtenerColumnas() const;
int obtenerTamanoCelda() const;
bool colocarEstrellas(int cantidad);


private:
int filas;
int columnas;
int tamanoCelda;

Celda** mapa = nullptr;
    int cantidadSpawns = 1;
    QVector<QPoint> puntosSpawns;
    void generarPuntosSpawn();
    QPoint puntoSpawn(int indice) const;
    bool zonaSpawn(int fila, int columna) const;
};

#endif // MAPA_H
