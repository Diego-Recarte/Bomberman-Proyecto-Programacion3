#ifndef GESTORENEMIGOS_H
#define GESTORENEMIGOS_H

#include <QPoint>
#include <QList>

class ColaBomba;
class Enemigo;
class EnemigoPersecutor;
class fantasma;
class Jugador;
class Mapa;
class QGraphicsScene;
struct NodoEnemigo;

class GestorEnemigos {
public:
    ~GestorEnemigos();

    void crearEnemigos(Mapa* mapa, QGraphicsScene* escena, int filaJugador, int columnaJugador, int cantidad, int tamJugador);
    void crearEnemigos(Mapa* mapa, QGraphicsScene* escena,int filaJugador, int columnaJugador, int aleatorio,int inteligente,int tamJugador, Jugador* jugador);
    void crearEnemigos(Mapa* mapa, QGraphicsScene* escena,int filaJugador, int columnaJugador, int aleatorio,int inteligente, int fantasma, int tamJugador, Jugador* jugador);
    int agregarEnemigos(Mapa* mapa, QGraphicsScene* escena, int filaJugador,int columnaJugador, int cantidad, int tamJugador);
    int agregarEnemigos(Mapa* mapa, QGraphicsScene* escena, int filaJugador,int columnaJugador, int aleatorio, int inteligente,int tamJugador, Jugador* jugador);
    int agregarEnemigos(Mapa* mapa, QGraphicsScene* escena, int filaJugador,int columnaJugador, int aleatorio, int inteligente, int cantidadFantasmas, int tamJugador, Jugador* jugador);
    void actualizar(int milisegundos, Jugador* jugador, const ColaBomba* bombas);
    void recibirExplosionEnCasilla(int fila, int columna, int identificadorExplosion);
    void finalizarExplosion(int identificadorExplosion);
    int obtenerCantidad() const;
    int obtenerCantidadNormales() const;
    int agregarElites(Mapa* mapa, QGraphicsScene* escena, int filaJugador, int columnaJugador,int cantidad, int tamJugador, Jugador* jugador);
    void establecerSoltarBonificaciones(bool valor);
    bool asignarTesoroAleatorio();
    int agregarOleadaCooperativa(Mapa* mapa, QGraphicsScene* escena,
                                 const QList<QPoint>& posicionesJugadores,
                                 int cantidadJugadores, int numeroOleada,
                                 int tamJugador, Jugador* objetivoEnemigo);
private:
    NodoEnemigo* primerosEnemigos = nullptr;
    NodoEnemigo* ultimosEnemigos = nullptr;
    int cantidadEnemigos = 0;

    struct NodoImpactoExplosion {
        const Enemigo* enemigo;
        int identificadorExplosion;
        NodoImpactoExplosion* siguiente = nullptr;
    };
    NodoImpactoExplosion* primerosImpactos = nullptr;

    bool casillaDisponible(Mapa* mapa, int fila, int columna, int filaJugador, int columnaJugador) const;
    void insertarEnemigo(Enemigo* enemigo);
    void eliminarEnemigo(NodoEnemigo* anterior, NodoEnemigo* enemigo);
    bool yaRecibioExplosion(const Enemigo* enemigo, int identificadorExplosion) const;
    void registrarImpacto(const Enemigo* enemigo, int identificadorExplosion);
    void eliminarImpactosDelEnemigo(const Enemigo* enemigo);
    const Enemigo* enemigoTesoro = nullptr;
    int cantidadElites = 0;
    bool soltarBonificaciones = false;
    void soltarBonificacion(const Enemigo* e);
};

#endif // GESTORENEMIGOS_H

