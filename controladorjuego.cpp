#include "controladorjuego.h"
#include "MapaYCasillas/celda.h"
#include <QGraphicsScene>
#include <QKeyEvent>
#include "mejoras.h"

ControladorJuego::ControladorJuego(QGraphicsScene* escena, const NivelConfiguracion& config): escena(escena), config(config){
    if (this->escena == nullptr) return;

    mapa = new Mapa(config.filas, config.columnas, 70);
    mapa->crearMapa(config.porcentajeCajas, config.porcentajeFuertes);


    bool tesoroEnCaja = (config.numero == 0 && rand() % 2 == 0);
    if (tesoroEnCaja) {
        mapa->colocarTesoroEnCaja();
    }
    mapa->dibujar(escena, tamanoJugador);

    jugador = new Jugador(100, 100, tamanoJugador, config.velocidadJugador, mapa);
    escena->addItem(jugador->obtenerFigura());
    animador.configurar(jugador->obtenerFigura(), ":/bomberman", tamanoJugador*3);
     aplicarMejoras();

    enemigos.establecerSoltarBonificaciones(config.enemigosSueltanItems);
    enemigos.crearEnemigos(mapa, escena, jugador->obtenerFilaActual(), jugador->obtenerColumnaActual(),config.enemigosBasicos, config.enemigosPersecucion, config.enemigosEspectrales, tamanoJugador, jugador);
    if (config.numero == 0 && !tesoroEnCaja) {
        enemigos.asignarTesoroAleatorio();
    }
    controladorJugador.configurar(jugador, mapa);
    sistemaItems.configurar(mapa, jugador, tamanoJugador);
    sistemaBombas.configurar(mapa, escena, jugador, &enemigos, tamanoJugador);
}

bool ControladorJuego::victoriaAlcanzada() const {
    if (config.numero == 0) {
        return sistemaItems.esjugadorEnPortal();
    }
    return enemigos.obtenerCantidadNormales() == 0 && sistemaItems.esjugadorEnPortal();
}

void ControladorJuego::invocarElites(int cantidad) {
    if (mapa == nullptr || jugador == nullptr) return;
    enemigos.agregarElites(mapa, escena, jugador->obtenerFilaActual(), jugador->obtenerColumnaActual(),cantidad, tamanoJugador, jugador);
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
    if (!entradaBloqueada) {
        controladorJugador.actualizarMovimiento();
    }


    sistemaItems.actualizar();
    sistemaBombas.actualizar(milisegundos);
    controladorJugador.actualizarTemporizadores(milisegundos);
    enemigos.actualizar(milisegundos, jugador, &jugador->obtenerBombas());


    if (!entradaBloqueada && jugador->obtenerVidaActual() < vidaAntes) {
        animador.mostrarDanio();
    }

    animador.actualizar(jugador->obtenerDireccion(), milisegundos);

}
bool ControladorJuego::procesarTeclaPresionada(QKeyEvent* evento){
    if (evento == nullptr || jugador == nullptr) {
        return false;
    }
    if (entradaBloqueada) {
        return true;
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
void ControladorJuego::bloquearEntrada(){
    entradaBloqueada = true;
}
bool ControladorJuego::tesoroRecogido() const {
    return sistemaItems.tesoroObtenido();
}

void ControladorJuego::aplicarMejoras(){
    if (jugador == nullptr) {
        return;
    }

    const int trofeos = config.trofeosJugador;

    if (Mejoras::desbloqueada(0, trofeos)) {
        jugador->aumentarBombasMaximas();
    }
    if (Mejoras::desbloqueada(1, trofeos)) {
        jugador->agregarVidaExtra();
    }
    if (Mejoras::desbloqueada(2, trofeos)) {
        jugador->aumentarInmunidad(1000);
    }
    if (Mejoras::desbloqueada(3, trofeos)) {
        jugador->aumentarAlcance();
    }
}


PilaItem& ControladorJuego::obtenerItems(){
    return jugador->obtenerItems();
}