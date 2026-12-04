#ifndef SISTEMAITEMS_H
#define SISTEMAITEMS_H

class Jugador;
class Mapa;

class SistemaItems{
public:
    void configurar(Mapa* mapa, Jugador* jugador, int tamanoJugador);
    void actualizar();
    bool consumirSonidoItemBomba();
    bool consumirSonidoItemVelocidad();
    bool consumirSonidoItemCura();
    bool consumirSonidoItemMasVida();
    bool consumirSonidoPortal();
    bool esjugadorEnPortal() const;
    bool tesoroObtenido() const;
    bool consumirSonidoItemEstrella();

private:
    Mapa* mapa = nullptr;
    Jugador* jugador = nullptr;
    int tamanoJugador = 0;
    bool sonidoAlcancePendiente = false;
    bool sonidoBombaPendiente = false;
    bool sonidoVelocidadPendiente = false;
    bool sonidoCuraPendiente = false;
    bool sonidoMasVidaPendiente = false;
    bool sonidoPortalPendiente = false;
    bool jugadorSobrePortal = false;
    bool tesoroEnMano = false;
    bool sonidoEstrellaPendiente = false;

};

#endif // SISTEMAITEMS_H
