#ifndef ANIMADORJUGADOR_H
#define ANIMADORJUGADOR_H

#include <QPixmap>
#include <QString>
#include <QGraphicsPixmapItem>
#include "Jugador/jugador.h"

class AnimadorJugador
{
public:
    void configurar(QGraphicsItem* padre, const QString& ruta, int tamanoVisual);
    void actualizar(Direccion direccion, int milisegundos);

    void mostrarDanio();
    void mostrarMuerte();
    void mostrarVictoria();

private:
    enum class Estado { Normal,
                        Muerto,
                        Victoria
    };

    QPixmap recortar(int fila, int columna) const;
    int columnaQuieto() const;

    QPixmap hoja;
    QGraphicsPixmapItem* sprite = nullptr;
    int anchoCuadro = 0;
    int altoCuadro = 0;
    int tamanoVisual = 0;
    int acumuladoMs = 0;
    int cuadroCaminar = 0;
    int danioRestanteMs = 0;
    const int duracionDanioMs = 400;
    Estado estado = Estado::Normal;
    Direccion ultimaDireccion = Direccion::Abajo;
};

#endif // ANIMADORJUGADOR_H