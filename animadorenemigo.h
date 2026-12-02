#ifndef ANIMADORENEMIGO_H
#define ANIMADORENEMIGO_H

#include <QGraphicsRectItem>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QString>

class AnimadorEnemigo
{
public:
    void configurar(QGraphicsRectItem* figura, const QString& ruta, int tamano);
    void actualizar(int dirFila, int dirColumna, bool moviendose, int milisegundos);
    void mostrarAtaque(int duracionMs = 400);

private:
    static const int ANCHO_CELDA = 256;
    static const int ALTO_CELDA = 224;
    static const int FILA_DERECHA = 0;
    static const int FILA_IZQUIERDA = 1;

    QPixmap obtenerFrame(const QPixmap& hoja, int fila, int columna) const;

    QGraphicsPixmapItem* sprite = nullptr;
    QPixmap derecha[4];
    QPixmap izquierda[4];
    QPixmap abajo[2];
    QPixmap arriba[4];
    QPixmap ataque;

    const QPixmap* ultimaMostrada = nullptr;
    int anchoSprite = 0;
    int altoSprite = 0;
    int frameActual = 0;
    int acumuladoMs = 0;
    int ataqueRestanteMs = 0;
};

#endif // ANIMADORENEMIGO_H
