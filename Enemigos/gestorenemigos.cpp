#include "gestorenemigos.h"
#include "nodoenemigo.h"

#include "enemigoAleatorio.h"
#include "../MapaYCasillas/mapa.h"
#include "enemigoPersecutor.h"
#include "fantasma.h"
#include "jugador.h"
#include "../Bombas/colabomba.h"
#include <QGraphicsScene>
#include "enemigoelite.h"
#include "../MapaYCasillas/celda.h"
#include "../Item/tipoitem.h"
#include <cstdlib>
#include <algorithm>
#include <vector>
GestorEnemigos::~GestorEnemigos()
{
    while (primerosEnemigos != nullptr) {
        NodoEnemigo* eliminado = primerosEnemigos;
        primerosEnemigos = primerosEnemigos->siguiente;
        delete eliminado->enemigo;
        delete eliminado;
    }
    ultimosEnemigos = nullptr;

    while (primerosImpactos != nullptr) {
        NodoImpactoExplosion* eliminado = primerosImpactos;
        primerosImpactos = primerosImpactos->siguiente;
        delete eliminado;
    }
}

void GestorEnemigos::crearEnemigos(Mapa* mapa, QGraphicsScene* escena,int filaJugador, int columnaJugador,int cantidad,  int tamJugador){
    agregarEnemigos(mapa, escena, filaJugador, columnaJugador, cantidad, tamJugador);
}
void GestorEnemigos::crearEnemigos(Mapa* mapa, QGraphicsScene* escena,int filaJugador, int columnaJugador,int aleatorio,int inteligente, int tamJugador, Jugador* jugador){
    agregarEnemigos(mapa, escena, filaJugador, columnaJugador, aleatorio,inteligente, tamJugador, jugador);
}
void GestorEnemigos::crearEnemigos(Mapa* mapa, QGraphicsScene* escena,int filaJugador, int columnaJugador,int aleatorio,int inteligente,int fantasma, int tamJugador, Jugador* jugador){
    agregarEnemigos(mapa, escena, filaJugador, columnaJugador, aleatorio,inteligente, fantasma, tamJugador, jugador);
}

int GestorEnemigos::agregarEnemigos(Mapa* mapa, QGraphicsScene* escena,int filaJugador, int columnaJugador,int cantidad, int tamJugador)
{
    if (mapa == nullptr || escena == nullptr || cantidad <= 0) {
        return 0;
    }

    int agregados = 0;
    for (int fila = mapa->obtenerFilas() - 2;
         fila >= 1 && agregados < cantidad; --fila) {
        for (int columna = mapa->obtenerColumnas() - 2;
             columna >= 1 && agregados < cantidad; --columna) {
            if (!casillaDisponible(mapa, fila, columna, filaJugador, columnaJugador)) {
                continue;
            }
            insertarEnemigo(new Enemigo(mapa, escena, fila, columna, tamJugador));
            ++agregados;
        }
    }
    return agregados;
}

int GestorEnemigos::agregarEnemigos(Mapa* mapa, QGraphicsScene* escena, int filaJugador, int columnaJugador,int aleatorio, int inteligente, int tamJugador, Jugador* jugador)
{
    if (mapa == nullptr || escena == nullptr || jugador == nullptr ||
        aleatorio < 0 || inteligente < 0 || aleatorio + inteligente <= 0) {
        return 0;
    }

    int agregados = 0;
    for (int fila = mapa->obtenerFilas() - 2;
         fila >= 1 && agregados < aleatorio + inteligente; --fila) {
        for (int columna = mapa->obtenerColumnas() - 2;
             columna >= 1 && agregados < aleatorio + inteligente; --columna) {
            if (!casillaDisponible(mapa, fila, columna, filaJugador, columnaJugador)) {
                continue;
            }
            Enemigo* enemigo = agregados < aleatorio
                ? static_cast<Enemigo*>(new Enemigo(mapa, escena, fila, columna, tamJugador))
                : static_cast<Enemigo*>(new EnemigoPersecutor(
                      mapa, escena, fila, columna, tamJugador, jugador));
            insertarEnemigo(enemigo);
            ++agregados;
        }
    }
    return agregados;
}

int GestorEnemigos::agregarEnemigos(Mapa* mapa, QGraphicsScene* escena,int filaJugador, int columnaJugador, int aleatorio, int inteligente,int cantidadFantasmas, int tamJugador,Jugador* jugador){
    if (mapa == nullptr || escena == nullptr || jugador == nullptr ||
        aleatorio < 0 || inteligente < 0 || cantidadFantasmas < 0 ||
        aleatorio + inteligente + cantidadFantasmas <= 0) {
        return 0;
    }

    int agregados = 0;
    int cantidadSolicitada = aleatorio + inteligente + cantidadFantasmas;
    for (int fila = mapa->obtenerFilas() - 2;
         fila >= 1 && agregados < cantidadSolicitada; --fila) {
        for (int columna = mapa->obtenerColumnas() - 2;
             columna >= 1 && agregados < cantidadSolicitada; --columna) {
            if (!casillaDisponible(mapa, fila, columna, filaJugador, columnaJugador)) {
                continue;
            }

            Enemigo* enemigo = nullptr;
            if (aleatorio > 0) {
                enemigo = new Enemigo(mapa, escena, fila, columna, tamJugador);
                --aleatorio;
            } else if (cantidadFantasmas > 0) {
                enemigo = new fantasma(mapa, escena, fila, columna, tamJugador);
                --cantidadFantasmas;
            } else {
                enemigo = new EnemigoPersecutor(mapa, escena, fila, columna,tamJugador, jugador);
                --inteligente;
            }
            insertarEnemigo(enemigo);
            ++agregados;
        }
    }
    return agregados;
}
void GestorEnemigos::actualizar(int milisegundos, Jugador* jugador,const ColaBomba* bombas)
{
    NodoEnemigo* anterior = nullptr;
    NodoEnemigo* actual = primerosEnemigos;
    while (actual != nullptr) {
        actual->enemigo->actualizar(milisegundos, jugador, bombas);
        if (!actual->enemigo->estaVivo()) {
            NodoEnemigo* siguiente = actual->siguiente;
            eliminarEnemigo(anterior, actual);
            actual = siguiente;
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
}

void GestorEnemigos::recibirExplosionEnCasilla(
    int fila, int columna, int identificadorExplosion)
{
    NodoEnemigo* anterior = nullptr;
    NodoEnemigo* actual = primerosEnemigos;
    while (actual != nullptr) {
        Enemigo* enemigo = actual->enemigo;
        if (enemigo->estaEnCasilla(fila, columna) &&
            !yaRecibioExplosion(enemigo, identificadorExplosion)) {
            registrarImpacto(enemigo, identificadorExplosion);
            enemigo->recibirDanio(1);
        }

        if (!enemigo->estaVivo()) {
            NodoEnemigo* siguiente = actual->siguiente;
            eliminarEnemigo(anterior, actual);
            actual = siguiente;
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
}

void GestorEnemigos::finalizarExplosion(int identificadorExplosion)
{
    NodoImpactoExplosion* anterior = nullptr;
    NodoImpactoExplosion* actual = primerosImpactos;
    while (actual != nullptr) {
        if (actual->identificadorExplosion == identificadorExplosion) {
            NodoImpactoExplosion* eliminado = actual;
            actual = actual->siguiente;
            if (anterior == nullptr) {
                primerosImpactos = actual;
            } else {
                anterior->siguiente = actual;
            }
            delete eliminado;
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
}

bool GestorEnemigos::yaRecibioExplosion(
    const Enemigo* enemigo, int identificadorExplosion) const
{
    NodoImpactoExplosion* actual = primerosImpactos;
    while (actual != nullptr) {
        if (actual->enemigo == enemigo &&
            actual->identificadorExplosion == identificadorExplosion) {
            return true;
        }
        actual = actual->siguiente;
    }
    return false;
}

void GestorEnemigos::registrarImpacto(
    const Enemigo* enemigo, int identificadorExplosion)
{
    primerosImpactos = new NodoImpactoExplosion{
        enemigo, identificadorExplosion, primerosImpactos};
}

void GestorEnemigos::eliminarImpactosDelEnemigo(const Enemigo* enemigo)
{
    NodoImpactoExplosion* anterior = nullptr;
    NodoImpactoExplosion* actual = primerosImpactos;
    while (actual != nullptr) {
        if (actual->enemigo == enemigo) {
            NodoImpactoExplosion* eliminado = actual;
            actual = actual->siguiente;
            if (anterior == nullptr) {
                primerosImpactos = actual;
            } else {
                anterior->siguiente = actual;
            }
            delete eliminado;
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
}

int GestorEnemigos::obtenerCantidad() const{
    return cantidadEnemigos;
}


void GestorEnemigos::insertarEnemigo(Enemigo* enemigo){
    if (enemigo == nullptr) {
        return;
    }
    NodoEnemigo* nuevo = new NodoEnemigo(enemigo);
    if (primerosEnemigos == nullptr) {
        primerosEnemigos = nuevo;
        ultimosEnemigos = nuevo;
    } else {
        ultimosEnemigos->siguiente = nuevo;
        ultimosEnemigos = nuevo;
    }
    ++cantidadEnemigos;
}

void GestorEnemigos::eliminarEnemigo(NodoEnemigo* anterior, NodoEnemigo* enemigo)
{
    if (enemigo == nullptr) {
        return;
    }
    if (anterior == nullptr) {
        primerosEnemigos = enemigo->siguiente;
    } else {
        anterior->siguiente = enemigo->siguiente;
    }
    if (ultimosEnemigos == enemigo) {
        ultimosEnemigos = anterior;
    }
    eliminarImpactosDelEnemigo(enemigo->enemigo);
    soltarBonificacion(enemigo->enemigo);
    delete enemigo->enemigo;
    delete enemigo;
    --cantidadEnemigos;
}

void GestorEnemigos::establecerSoltarBonificaciones(bool valor) {
    soltarBonificaciones = valor;
}


bool GestorEnemigos::casillaDisponible(Mapa* mapa, int fila, int columna,int filaJugador, int columnaJugador) const{
    int distancia = std::abs(fila - filaJugador) + std::abs(columna - columnaJugador);
    if (distancia < 6 || mapa->esObstaculo(fila, columna)) return false;

    for (NodoEnemigo* actual = primerosEnemigos; actual != nullptr; actual = actual->siguiente) {
        if (actual->enemigo->estaEnCasilla(fila, columna)) return false;
    }
    return true;
}

int GestorEnemigos::obtenerCantidadNormales() const {
    return cantidadEnemigos - cantidadElites;
}

int GestorEnemigos::agregarElites(Mapa* mapa, QGraphicsScene* escena, int filaJugador,int columnaJugador, int cantidad, int tamJugador, Jugador* jugador)
{
    if (mapa == nullptr || escena == nullptr || jugador == nullptr || cantidad <= 0) return 0;

    int agregados = 0;
    for (int fila = mapa->obtenerFilas() - 2; fila >= 1 && agregados < cantidad; --fila) {
        for (int columna = mapa->obtenerColumnas() - 2; columna >= 1 && agregados < cantidad; --columna) {
            if (!casillaDisponible(mapa, fila, columna, filaJugador, columnaJugador)) continue;
            Enemigo* elite = new EnemigoElite(mapa, escena, fila, columna, tamJugador, jugador);
            insertarEnemigo(elite);
            elite->establecerVelocidad(9.0);
            ++cantidadElites;
            ++agregados;
        }
    }
    return agregados;
}

void GestorEnemigos::soltarBonificacion(const Enemigo* e){
    if (e == enemigoTesoro) {
        enemigoTesoro = nullptr;

        const int f = e->obtenerFila();
        const int c = e->obtenerColumna();
        Celda* destino = e->mapa->obtenerCelda(f, c);

        if (destino == nullptr || destino->obtenerItem() == TipoItem::Portal) {
            const int df[4] = {-1, 1, 0, 0};
            const int dc[4] = {0, 0, -1, 1};
            destino = nullptr;
            for (int i = 0; i < 4 && destino == nullptr; ++i) {
                Celda* vecina = e->mapa->obtenerCelda(f + df[i], c + dc[i]);
                if (vecina != nullptr && vecina->obtenerTipo() == Tipo::vacio
                    && vecina->obtenerItem() == TipoItem::Ninguno) {
                    destino = vecina;
                }
            }
        }

        if (destino != nullptr) {
            destino->colocarItem(TipoItem::Tesoro);
        }
        return;
    }
}


bool GestorEnemigos::asignarTesoroAleatorio(){
    if (cantidadEnemigos <= 0) return false;

    int elegido = rand() % cantidadEnemigos;
    NodoEnemigo* actual = primerosEnemigos;
    while (actual != nullptr && elegido > 0) {
        actual = actual->siguiente;
        --elegido;
    }
    if (actual == nullptr) return false;

    enemigoTesoro = actual->enemigo;
    return true;
}

int GestorEnemigos::agregarOleadaCooperativa(
    Mapa* mapa, QGraphicsScene* escena, const QList<QPoint>& posicionesJugadores,
    int cantidadJugadores, int numeroOleada, int tamJugador, Jugador* objetivoEnemigo)
{
    if (mapa == nullptr || escena == nullptr || posicionesJugadores.isEmpty()
        || tamJugador <= 0 || numeroOleada <= 0) return 0;

    const int jugadores = std::clamp(cantidadJugadores, 1, 5);
    const int solicitados = jugadores * 2 + (numeroOleada - 1) * qMax(1, jugadores / 2);
    const int perseguidoresSolicitados = numeroOleada >= 2 ? qMax(1, numeroOleada - 1) : 0;
    const int fantasmasSolicitados = numeroOleada >= 3 ? qMax(1, jugadores / 2) : 0;
    std::vector<QPoint> candidatas;

    for (int fila = 1; fila < mapa->obtenerFilas() - 1; ++fila) {
        for (int columna = 1; columna < mapa->obtenerColumnas() - 1; ++columna) {
            if (mapa->esObstaculo(fila, columna)) continue;
            bool lejos = true;
            for (const QPoint& jugador : posicionesJugadores) {
                if (qAbs(fila - jugador.y()) + qAbs(columna - jugador.x()) <= 4) {
                    lejos = false;
                    break;
                }
            }
            if (!lejos) continue;
            bool ocupada = false;
            for (NodoEnemigo* actual = primerosEnemigos; actual != nullptr; actual = actual->siguiente) {
                if (actual->enemigo->estaEnCasilla(fila, columna)) { ocupada = true; break; }
            }
            if (!ocupada) candidatas.emplace_back(columna, fila);
        }
    }

    for (int i = static_cast<int>(candidatas.size()) - 1; i > 0; --i) {
        const int j = rand() % (i + 1);
        std::swap(candidatas[static_cast<size_t>(i)], candidatas[static_cast<size_t>(j)]);
    }

    const int total = qMin(solicitados, static_cast<int>(candidatas.size()));
    int agregados = 0;
    for (; agregados < total; ++agregados) {
        const QPoint casilla = candidatas[static_cast<size_t>(agregados)];
        Enemigo* nuevo = nullptr;
        if (agregados < fantasmasSolicitados) {
            nuevo = new fantasma(mapa, escena, casilla.y(), casilla.x(), tamJugador);
        } else if (agregados < fantasmasSolicitados + perseguidoresSolicitados && objetivoEnemigo != nullptr) {
            nuevo = new EnemigoPersecutor(mapa, escena, casilla.y(), casilla.x(), tamJugador, objetivoEnemigo);
        } else {
            nuevo = new Enemigo(mapa, escena, casilla.y(), casilla.x(), tamJugador);
        }
        insertarEnemigo(nuevo);
    }
    return agregados;
}
