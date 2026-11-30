#ifndef BOMBA_H
#define BOMBA_H

#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QGraphicsPixmapItem>
#include <QPixmap>

class Bomba{
public:
    Bomba(int filaInicial, int columnaInicial, int duracionInicialMs, int alcanceInicial);
    void dibujar(QGraphicsScene* escena, int tamanoCelda, int tamanioJugador);
    ~Bomba();

    int obtenerX() const;
    int obtenerY() const;




    Bomba(const Bomba&) = delete;
    Bomba& operator=(const Bomba&) = delete;
    bool tiempoCumplido() const;

    void cambiarAlcance( int i);
    int obtenerAlcance() const;
    bool seSuperponeCon(double x,double y,double ancho,double alto, int anchoBomba, int altoBomba) const;
    void avanzar(int milisegundos);
private:
    int fila;
    int columna;
    int tiempo;
    int alcance;

    QGraphicsRectItem* forma = nullptr;

    QPixmap obtenerCuadro(int indice) const;

    QGraphicsPixmapItem* sprite = nullptr;
    int tamanoVisual = 0;
    int cuadroActual = 0;
    const int cuadrosBomba = 3;
    const int msPorCuadro = 150;
    void actualizarAnimacion();
    int transcurridoMs = 0;
};

#endif // BOMBA_H


