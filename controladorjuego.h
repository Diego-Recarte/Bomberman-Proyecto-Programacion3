#ifndef CONTROLADORJUEGO_H
#define CONTROLADORJUEGO_H

#include "MapaYCasillas/mapa.h"
#include "Jugador/jugador.h"
#include "Enemigos/gestorenemigos.h"
#include "controladorjugador.h"
#include "sistemaitems.h"
#include "sistemabombas.h"
#include "animadorjugador.h"


class QGraphicsScene;
class QKeyEvent;

class ControladorJuego
{
public:
    explicit ControladorJuego(QGraphicsScene* escena);
    ~ControladorJuego();

    void actualizar(int milisegundos);
    bool procesarTeclaPresionada(QKeyEvent* evento);
    bool procesarTeclaLiberada(QKeyEvent* evento);
    int obtenerVidaActual() const;
    int obtenerVidaMaxima() const;
    int obtenerCantidadEnemigos() const;
    int agregarEnemigos(int aleatorios, int inteligentes, int fantasmas);
    bool consumirSonidoBombaColocada();
    int consumirExplosionesPendientes();
    bool consumirSonidoItemAlcance();
    bool consumirSonidoItemBomba();
    bool consumirSonidoItemVelocidad();
    bool consumirSonidoItemCura();
    bool consumirSonidoItemMasVida();
    bool consumirSonidoPortal();
    bool consumirSonidoDano();
    bool consumirSonidoCaja();
    void mostrarMuerteJugador();
    void mostrarVictoriaJugador();

private:
    QGraphicsScene* escena = nullptr;
    Mapa* mapa = nullptr;
    Jugador* jugador = nullptr;
    GestorEnemigos enemigos;
    ControladorJugador controladorJugador;
    SistemaItems sistemaItems;
    SistemaBombas sistemaBombas;
    const int tamanoJugador = 30;
    AnimadorJugador animador;


};

#endif // CONTROLADORJUEGO_H
