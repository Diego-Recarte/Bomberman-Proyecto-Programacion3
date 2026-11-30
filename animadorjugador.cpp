#include "animadorjugador.h"

void AnimadorJugador::configurar(QGraphicsItem* padre, const QString& ruta, int tamanoVisual){
    hoja = QPixmap(ruta);
    this->tamanoVisual = tamanoVisual;
    anchoCuadro = hoja.width() / 6;
    altoCuadro = hoja.height() / 3;

    sprite = new QGraphicsPixmapItem(padre);
    sprite->setPos(-(tamanoVisual-40 ) / 2, -(tamanoVisual - 40));
    sprite->setPixmap(recortar(0, 0));

}

QPixmap AnimadorJugador::recortar(int fila, int columna) const{
    return hoja.copy(columna * anchoCuadro, fila * altoCuadro, anchoCuadro, altoCuadro).scaled(tamanoVisual, tamanoVisual, Qt::KeepAspectRatio, Qt::SmoothTransformation);
}
void AnimadorJugador::actualizar(Direccion direccion, int milisegundos){
    if (sprite == nullptr || estado != Estado::Normal) {
        return;
    }

    if (direccion != Direccion::Null) {
        ultimaDireccion = direccion;
    }

    if (danioRestanteMs > 0) {
        danioRestanteMs -= milisegundos;
        sprite->setPixmap(recortar(2, columnaQuieto()));
        return;
    }

    if (direccion == Direccion::Null) {
        sprite->setPixmap(recortar(0, columnaQuieto()));
        acumuladoMs = 0;
        cuadroCaminar = 0;
        return;
    }

    acumuladoMs += milisegundos;
    if (acumuladoMs >= 150) {
        acumuladoMs = 0;
        cuadroCaminar = 1 - cuadroCaminar;
    }

    int fila = 0;
    int columna = 0;
    switch (direccion) {
    case Direccion::Derecha:{
        fila = 0; columna = 4 + cuadroCaminar;
        break;}
    case Direccion::Izquierda:{
        fila = 1; columna = 0 + cuadroCaminar;
        break;
    }
    case Direccion::Arriba:{
        fila = 1; columna = 2 + cuadroCaminar;
        break;
    }
    case Direccion::Abajo:{
        fila = 1; columna = 4 + cuadroCaminar;
        break;
    }
    default:{
        break;
    }
    }
    sprite->setPixmap(recortar(fila, columna));
}


int AnimadorJugador::columnaQuieto() const{
    switch (ultimaDireccion) {
    case Direccion::Abajo: return 0;
    case Direccion::Arriba: return 1;
    case Direccion::Derecha: return 2;
    case Direccion::Izquierda: return 3;
    default: return 0;
    }
}

void AnimadorJugador::mostrarDanio(){
    if (estado != Estado::Normal) {
        return;
    }
    danioRestanteMs = duracionDanioMs;
    if (sprite != nullptr) {
        sprite->setPixmap(recortar(2, columnaQuieto()));
    }
}

void AnimadorJugador::mostrarMuerte(){
    estado = Estado::Muerto;
    if (sprite != nullptr) {
        sprite->setPixmap(recortar(2, 4));
    }
}

void AnimadorJugador::mostrarVictoria(){
    estado = Estado::Victoria;
    if (sprite != nullptr) {
        sprite->setPixmap(recortar(2, 5));
    }
}