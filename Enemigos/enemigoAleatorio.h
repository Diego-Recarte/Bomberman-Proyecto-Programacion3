#ifndef ENEMIGOALEATORIO_H
#define ENEMIGOALEATORIO_H

#include <QGraphicsRectItem>
#include "../MapaYCasillas/mapa.h"
#include "animadorenemigo.h"
#include <QString>
class ColaBomba;
class Jugador;
class QGraphicsScene;

class Enemigo
{

public:
    Enemigo(Mapa* mapa, QGraphicsScene* escena, int fila, int columna, int tamJugador,const QString& rutaSprite = ":/enemigo1");
    virtual ~Enemigo();
    int obtenerTamanio();
    int obtenerFila() const;
    int obtenerColumna() const;
    void establecerVelocidad(double v);
    void actualizar(int milisegundos, Jugador* jugador, const ColaBomba* bombas);
    virtual void recibirDanio(int cantidad);
    bool estaVivo() const;
    bool estaEnCasilla(int fila, int columna) const;
    virtual bool elegirSiguienteCasilla(const ColaBomba* bombas);



    QGraphicsRectItem* obtenerPersonaje();

    Mapa* mapa = nullptr;
protected:
    QGraphicsRectItem* personaje = nullptr;
    double velocidadBase = 4.0;
    int vida = 1;
    int tamanoEnemigo = 40;
    int filaActual = 0;
    int columnaActual = 0;
    int filaDestino = 0;
    int columnaDestino = 0;
    int direccionFila = 0;
    int direccionColumna = 0;
    int cooldownAtaqueMs = 0;
    bool desplazandose = false;
    AnimadorEnemigo animador;
    void avanzar(int milisegundos, const ColaBomba* bombas);
};

#endif // ENEMIGOALEATORIO_H

