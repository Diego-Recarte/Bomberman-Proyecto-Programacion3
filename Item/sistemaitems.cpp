#include "sistemaitems.h"
#include "Jugador/jugador.h"
#include "MapaYCasillas/celda.h"
#include "MapaYCasillas/mapa.h"
#include <QGraphicsRectItem>

void SistemaItems::configurar(Mapa* mapa, Jugador* jugador, int tamanoJugador){
    this->mapa = mapa;
    this->jugador = jugador;
    this->tamanoJugador = tamanoJugador;
}
void SistemaItems::actualizar()
{
    if (jugador == nullptr || mapa == nullptr) {
        return;
    }

    int fila = 0;
    int columna = 0;

    if (!jugador->calcularCasillaInteraccion(fila, columna)) {
        return;
    }

    Celda* celda = mapa->obtenerCelda(fila, columna);

    if (celda == nullptr || !celda->isItemDisponible()) {
        jugadorSobrePortal = false;
        return;
    }

    const TipoItem item = celda->obtenerItem();

    if (item == TipoItem::Portal) {
        if (!jugadorSobrePortal) {
            sonidoPortalPendiente = true;
            jugadorSobrePortal = true;
        }
        return;
    }

    jugadorSobrePortal = false;
    if (item == TipoItem::Tesoro) {
        tesoroEnMano = true;
        jugador->recogerItem(TipoItem::Tesoro);
        celda->consumirItem();
        return;
    }
    if (item == TipoItem::Estrella) {
        jugador->recogerEstrella();
        celda->consumirItem();
        sonidoEstrellaPendiente = true;
        return;
    }

    jugador->recogerItem(item);
    celda->consumirItem();

    switch (item) {
    case TipoItem::Alcance:

        break;
    case TipoItem::BombaExtra:
        sonidoBombaPendiente = true;
        break;
    case TipoItem::Velocidad:
        sonidoVelocidadPendiente = true;
        break;
    case TipoItem::cura:
        sonidoCuraPendiente = true;
        break;
    case TipoItem::masVida:
        sonidoMasVidaPendiente = true;
        break;

    default:
        break;
    }


}

bool SistemaItems::consumirSonidoItemBomba(){
    const bool resultado = sonidoBombaPendiente;
    sonidoBombaPendiente = false;
    return resultado;
}

bool SistemaItems::consumirSonidoItemVelocidad(){
    const bool resultado = sonidoVelocidadPendiente;
    sonidoVelocidadPendiente = false;
    return resultado;
}

bool SistemaItems::consumirSonidoItemCura(){
    const bool resultado = sonidoCuraPendiente;
    sonidoCuraPendiente = false;
    return resultado;
}

bool SistemaItems::consumirSonidoItemMasVida(){
    const bool resultado = sonidoMasVidaPendiente;
    sonidoMasVidaPendiente = false;
    return resultado;
}

bool SistemaItems::consumirSonidoPortal(){
    const bool resultado = sonidoPortalPendiente;
    sonidoPortalPendiente = false;
    return resultado;
}


bool SistemaItems::esjugadorEnPortal() const {
    return jugadorSobrePortal;
}

bool SistemaItems::tesoroObtenido() const {
    return tesoroEnMano;
}

bool SistemaItems::consumirSonidoItemEstrella(){
    const bool resultado = sonidoEstrellaPendiente;
    sonidoEstrellaPendiente = false;
    return resultado;
}