#ifndef CONTROLADORJUEGO_H
#define CONTROLADORJUEGO_H

#include "MapaYCasillas/mapa.h"
#include "Jugador/jugador.h"
#include "Enemigos/gestorenemigos.h"
#include "controladorjugador.h"
#include "sistemaitems.h"
#include "sistemabombas.h"
#include "nivel.h"
#include "animadorjugador.h"
#include <QList>
#include <QPointF>


class QGraphicsScene;
class QKeyEvent;

class ControladorJuego
{
public:
    explicit ControladorJuego(QGraphicsScene* escena, const NivelConfiguracion& config);
    ~ControladorJuego();
    void bloquearEntrada();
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
    bool consumirSonidoItemEstrella();
    void mostrarMuerteJugador();
    void mostrarVictoriaJugador();
    int obtenerEstrellas() const;

    bool victoriaAlcanzada() const;
    void invocarElites(int cantidad);
    bool tesoroRecogido() const;
    int obtenerVidasExtra() const;
    int obtenerVelocidadesExtra() const;
    int obtenerBombasExtra() const;
    int obtenerTesoros() const;
    PilaItem& obtenerItems();
    QPointF obtenerPosicionJugador() const;
    void establecerModoCooperativo(bool activo);
    bool consumirBombaCooperativa(int& x, int& y, int& alcance);
    bool colocarBombaRemota(int x, int y, int alcance, int duracionMs);
    void establecerPuntoSpawn(int indice);
    QPointF obtenerPosicionSpawn(int indice) const;
    int agregarOleadaCooperativa(int numeroOleada, const QList<QPoint>& posicionesJugadores);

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
    NivelConfiguracion config;
    bool entradaBloqueada = false;
    bool modoCooperativo = false;
    bool bombaCooperativaPendiente = false;
    int bombaCooperativaX = 0;
    int bombaCooperativaY = 0;
    int bombaCooperativaAlcance = 0;
     void aplicarMejoras();

};

#endif // CONTROLADORJUEGO_H
