#include "controladorjuego.h"
#include "MapaYCasillas/celda.h"
#include <QGraphicsScene>
#include <QKeyEvent>

ControladorJuego::ControladorJuego(QGraphicsScene* escena): escena(escena)
{
    if (this->escena == nullptr) {
        return;
    }

    mapa = new Mapa(11, 13, 70);
    mapa->crearMapa();
    mapa->dibujar(escena, tamanoJugador);

    jugador = new Jugador(100, 100, tamanoJugador, 5, mapa);
    escena->addItem(jugador->obtenerFigura());
    animador.configurar(jugador->obtenerFigura(), ":/bomberman", tamanoJugador*3);

    enemigos.crearEnemigos(mapa, escena, jugador->obtenerFilaActual(), jugador->obtenerColumnaActual(), 3, 2, 1, tamanoJugador, jugador);
    controladorJugador.configurar(jugador, mapa);
    sistemaItems.configurar(mapa, jugador, tamanoJugador);
    sistemaBombas.configurar(mapa, escena, jugador, &enemigos, tamanoJugador);
}

ControladorJuego::~ControladorJuego()
{
    delete jugador;
    jugador = nullptr;
    delete mapa;
    mapa = nullptr;
}

void ControladorJuego::actualizar(int milisegundos){
    if (jugador == nullptr || mapa == nullptr || milisegundos <= 0) {
        return;
    }

    const int vidaAntes = jugador->obtenerVidaActual();

    controladorJugador.actualizarMovimiento();
    sistemaItems.actualizar();
    sistemaBombas.actualizar(milisegundos);
    controladorJugador.actualizarTemporizadores(milisegundos);
    enemigos.actualizar(milisegundos, jugador, &jugador->obtenerBombas());

    if (jugador->obtenerVidaActual() < vidaAntes) {
        animador.mostrarDanio();
    }

    animador.actualizar(jugador->obtenerDireccion(), milisegundos);

}
bool ControladorJuego::procesarTeclaPresionada(QKeyEvent* evento){
    if (evento == nullptr || jugador == nullptr) {
        return false;
    }
    if (evento->key() == Qt::Key_Space) {
        if (!evento->isAutoRepeat()) {
            sistemaBombas.colocarBomba();
        }
        return true;
    }
    return controladorJugador.procesarTeclaPresionada(evento);
}

bool ControladorJuego::procesarTeclaLiberada(QKeyEvent* evento){
    return controladorJugador.procesarTeclaLiberada(evento);
}

int ControladorJuego::obtenerVidaActual() const{
    return jugador != nullptr ? jugador->obtenerVidaActual() : 0;
}

int ControladorJuego::obtenerVidaMaxima() const{
    return jugador != nullptr ? jugador->obtenerVidaMaxima() : 0;
}

int ControladorJuego::obtenerCantidadEnemigos() const
{
    return enemigos.obtenerCantidad();
}

int ControladorJuego::agregarEnemigos(int aleatorios, int inteligentes,int fantasmas)
{
    if (mapa == nullptr || jugador == nullptr) {
        return 0;
    }
    return enemigos.agregarEnemigos(mapa, escena, jugador->obtenerFilaActual(),jugador->obtenerColumnaActual(), aleatorios, inteligentes, fantasmas,tamanoJugador, jugador);
}

bool ControladorJuego::consumirSonidoBombaColocada(){
    return sistemaBombas.consumirSonidoBombaColocada();
}

int ControladorJuego::consumirExplosionesPendientes(){
    return sistemaBombas.consumirExplosionesPendientes();
}


bool ControladorJuego::consumirSonidoItemBomba(){
    return sistemaItems.consumirSonidoItemBomba();
}

bool ControladorJuego::consumirSonidoItemVelocidad(){
    return sistemaItems.consumirSonidoItemVelocidad();
}

bool ControladorJuego::consumirSonidoItemCura(){
    return sistemaItems.consumirSonidoItemCura();
}

bool ControladorJuego::consumirSonidoItemMasVida(){
    return sistemaItems.consumirSonidoItemMasVida();
}

bool ControladorJuego::consumirSonidoPortal(){
    return sistemaItems.consumirSonidoPortal();
}


bool ControladorJuego::consumirSonidoDano(){
    return sistemaBombas.consumirSonidoDano();
}

bool ControladorJuego::consumirSonidoItemAlcance(){
    return sistemaBombas.consumirSonidoItemAlcance();
}

void ControladorJuego::mostrarMuerteJugador(){
    animador.mostrarMuerte();
}

void ControladorJuego::mostrarVictoriaJugador(){
    animador.mostrarVictoria();
}
bool ControladorJuego::consumirSonidoCaja(){
    return sistemaBombas.consumirSonidoCaja();
}