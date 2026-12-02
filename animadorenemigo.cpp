#include "animadorenemigo.h"

QPixmap AnimadorEnemigo::obtenerFrame(const QPixmap& hoja, int fila, int columna) const{
    QPixmap celda = hoja.copy(columna * ANCHO_CELDA, fila * ALTO_CELDA, ANCHO_CELDA, ALTO_CELDA);
    return celda.scaled(anchoSprite, altoSprite, Qt::KeepAspectRatio, Qt::SmoothTransformation);
}

void AnimadorEnemigo::configurar(QGraphicsRectItem* figura, const QString& ruta, int tamano){
    if (figura == nullptr) {
        return;
    }
    QPixmap hoja(ruta);
    if (hoja.isNull()) {
        return;
    }

    anchoSprite = static_cast<int>(tamano * 2.2);
    altoSprite = anchoSprite * ALTO_CELDA / ANCHO_CELDA;

    for (int i = 0; i < 4; ++i) {
        derecha[i] = obtenerFrame(hoja, FILA_DERECHA, i);
        izquierda[i] = obtenerFrame(hoja, FILA_IZQUIERDA, i);
    }
    abajo[0] = obtenerFrame(hoja, 0, 4);
    abajo[1] = obtenerFrame(hoja, 1, 4);
    arriba[0] = obtenerFrame(hoja, 0, 5);
    arriba[1] = obtenerFrame(hoja, 0, 6);
    arriba[2] = obtenerFrame(hoja, 1, 5);
    arriba[3] = obtenerFrame(hoja, 1, 6);
    ataque = obtenerFrame(hoja, 3, 5);

    sprite = new QGraphicsPixmapItem(figura);
    sprite->setPos((tamano - anchoSprite) / 2.0, tamano - altoSprite);
    sprite->setPixmap(abajo[0]);
    ultimaMostrada = &abajo[0];
}

void AnimadorEnemigo::mostrarAtaque(int duracionMs){
    ataqueRestanteMs = duracionMs;
}

void AnimadorEnemigo::actualizar(int dirFila, int dirColumna, bool moviendose, int milisegundos){
    if (sprite == nullptr) {
        return;
    }

    if (ataqueRestanteMs > 0) {
        ataqueRestanteMs -= milisegundos;
        if (ultimaMostrada != &ataque) {
            sprite->setPixmap(ataque);
            ultimaMostrada = &ataque;
        }
        return;
    }

    acumuladoMs += milisegundos;
    if (acumuladoMs >= 120) {
        acumuladoMs = 0;
        ++frameActual;
    }
    if (!moviendose) {
        frameActual = 0;
    }

    const QPixmap* lista = abajo;
    int total = 2;
    if (dirColumna > 0) {
        lista = derecha;
        total = 4;
    } else if (dirColumna < 0) {
        lista = izquierda;
        total = 4;
    } else if (dirFila < 0) {
        lista = arriba;
        total = 4;
    }

    const QPixmap* imagen = &lista[frameActual % total];
    if (imagen != ultimaMostrada) {
        sprite->setPixmap(*imagen);
        ultimaMostrada = imagen;
    }
}