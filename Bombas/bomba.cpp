#include "bomba.h"

Bomba:: Bomba(int filaInicial, int columnaInicial, int duracionInicialMs, int alcanceInicial){

    fila = filaInicial;
    columna = columnaInicial;
    tiempo = duracionInicialMs;
    alcance=alcanceInicial;

}


Bomba::~Bomba()
{
    if (forma != nullptr)
    {
        if (forma->scene() != nullptr){
            forma->scene()->removeItem(forma);
        }

        delete forma;
        forma = nullptr;
    }
}
void Bomba::dibujar(QGraphicsScene* escena, int tamanoCelda, int tamanioJugador){
    if (forma != nullptr) {
        return;
    }

    forma = escena->addRect(0, 0, tamanioJugador, tamanioJugador);
    forma->setPos(columna, fila);

    tamanoVisual = tamanioJugador * 2;

    const QPixmap prueba = obtenerCuadro(0);
    if (prueba.isNull()) {
        forma->setBrush(QBrush(Qt::black));
        return;
    }

    forma->setBrush(Qt::NoBrush);
    forma->setPen(Qt::NoPen);

    sprite = new QGraphicsPixmapItem(forma);
    sprite->setPixmap(prueba);
    sprite->setPos(-5, -30);
    sprite->setZValue(-3);
}

QPixmap Bomba::obtenerCuadro(int indice) const{
    static const QPixmap hoja(":/bomba");
    if (hoja.isNull() || tamanoVisual <= 0) {
        return QPixmap();
    }

    const int ancho = hoja.width() / cuadrosBomba;
    return hoja.copy(indice * ancho, 0, ancho, hoja.height()) .scaled(tamanoVisual, tamanoVisual, Qt::KeepAspectRatio, Qt::SmoothTransformation);
}



bool Bomba::tiempoCumplido() const{
    return transcurridoMs >= tiempo;
}

void Bomba::avanzar(int milisegundos){
    transcurridoMs += milisegundos;
    actualizarAnimacion();
}

void Bomba::actualizarAnimacion(){
    if (sprite == nullptr) {
        return;
    }

    const int indice = (transcurridoMs / msPorCuadro) % cuadrosBomba;
    if (indice != cuadroActual) {
        cuadroActual = indice;
        sprite->setPixmap(obtenerCuadro(indice));
    }
}

int Bomba::obtenerX() const
{
    return columna;
}

int Bomba::obtenerY() const
{
    return fila;
}

int Bomba::obtenerAlcance() const{

    return alcance;
}

void Bomba::cambiarAlcance( int i) {

    alcance=i;
}

bool Bomba::seSuperponeCon(double x,double y,double ancho,double alto, int anchoBomba, int altoBomba) const
{

    return x < columna + anchoBomba &&x + ancho > columna &&y < fila + altoBomba &&y + alto > fila;
}