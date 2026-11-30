#include "sistemaexplosion.h"
#include "colabomba.h"
#include "../Jugador/jugador.h"
#include "../Enemigos/gestorenemigos.h"
#include "../MapaYCasillas/mapa.h"
#include "../MapaYCasillas/celda.h"
#include "../Item/tipoitem.h"
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QBrush>
#include <QPen>


SistemaExplosion::NodoCasillaEnLlamas::NodoCasillaEnLlamas( int fila, int columna, int inicioMs, int finMs,NodoCasillaEnLlamas* siguiente): fila(fila), columna(columna), inicioMs(inicioMs), finMs(finMs),siguiente(siguiente){
}

SistemaExplosion::~SistemaExplosion(){
    while (primeraReaccion != nullptr) {
        ReaccionPendiente* eliminada = primeraReaccion;
        primeraReaccion = primeraReaccion->siguiente;
        delete eliminada;
    }

    while (primeraExplosion != nullptr) {
        ExplosionActiva* eliminada = primeraExplosion;
        primeraExplosion = primeraExplosion->siguiente;
        eliminarExplosion(eliminada);
    }
    ultimaExplosion = nullptr;
}

QPixmap SistemaExplosion::recortarContenido(const QPixmap& origen){
    if (origen.isNull()) {
        return origen;
    }

    QImage imagen = origen.toImage().convertToFormat(QImage::Format_ARGB32);
    int minX = imagen.width();
    int minY = imagen.height();
    int maxX = -1;
    int maxY = -1;

    for (int y = 0; y < imagen.height(); ++y) {
        const QRgb* linea = reinterpret_cast<const QRgb*>(imagen.constScanLine(y));
        for (int x = 0; x < imagen.width(); ++x) {
            if (qAlpha(linea[x]) > 0) {
                if (x < minX) {
                    minX = x;
                }
                if (x > maxX) {
                    maxX = x;
                }
                if (y < minY) {
                    minY = y;
                }
                if (y > maxY) {
                    maxY = y;
                }
            }
        }
    }

    if (maxX < minX || maxY < minY) {
        return origen;
    }
    return origen.copy(minX, minY, maxX - minX + 1, maxY - minY + 1);
}

void SistemaExplosion::configurar(Mapa* mapa, QGraphicsScene* escena,ColaBomba* bombas, int tamanoJugador,GestorEnemigos* enemigos, Jugador* jugador){
    this->mapa = mapa;
    this->escena = escena;
    this->bombas = bombas;
    this->tamanoJugador = tamanoJugador;
    this->enemigos = enemigos;
    this->jugador = jugador;


    int celda = 0;
    if (mapa != nullptr) {
        celda = mapa->obtenerTamanoCelda();
    }
    if (celda <= 0) {
        return;
    }


    QPixmap hoja = QPixmap(":/onda");
    if (!hoja.isNull()) {
        int ancho = hoja.width() / 2;
        for (int i = 0; i < 2; ++i) {
            QPixmap cuadro = recortarContenido(hoja.copy(i * ancho, 0, ancho, hoja.height()));
            cuadrosFlama[i] = cuadro.scaled(celda, celda, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        }
    }

    QPixmap centro = recortarContenido(QPixmap(":/explosion"));
    if (!centro.isNull()) {
        imagenCentro = centro.scaled(celda * 5, celda * 5, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }
}

void SistemaExplosion::crearExplosion(int x, int y, int tamanoCelda, int alcance){
    if (mapa == nullptr || escena == nullptr || tamanoCelda <= 0 ||alcance <= 0 || tamanoJugador <= 0) {
        return;
    }

    x += tamanoJugador / 4;
    y += tamanoJugador / 4;
    int duracion = 350;
    int centroX = x + tamanoJugador / 4;
    int centroY = y + tamanoJugador / 4;
    int filaBomba = centroY / tamanoCelda;
    int columnaBomba = centroX / tamanoCelda;
    if (mapa->obtenerCelda(filaBomba, columnaBomba) == nullptr) {
        return;
    }

    ExplosionActiva* explosion = new ExplosionActiva;
    explosion->identificador = siguienteIdentificadorExplosion++;
    agregarCasilla(explosion, filaBomba, columnaBomba, 0, duracion, x, y);
    explosion->duracionMs = duracion;
    if (!imagenCentro.isNull()) {
        explosion->centro = new QGraphicsPixmapItem(imagenCentro);
        escena->addItem(explosion->centro);
        int centroCeldaX = columnaBomba * tamanoCelda + tamanoCelda / 2;
        int centroCeldaY = filaBomba * tamanoCelda + tamanoCelda / 2;
        explosion->centro->setPos(centroCeldaX - imagenCentro.width() / 2, centroCeldaY - imagenCentro.height() / 2);
        explosion->centro->setZValue(2);
    }

    int cambioFila[4] = {-1, 1, 0, 0};
    int cambioColumna[4] = {0, 0, -1, 1};
    int retrasoPorAnillo = 100;

    for (int direccion = 0; direccion < 4; ++direccion) {
        int alcanceDireccion = alcance;
        for (int distancia = 1; distancia <= alcanceDireccion; ++distancia) {
            const int filaFlama = filaBomba + cambioFila[direccion] * distancia;
            const int columnaFlama = columnaBomba + cambioColumna[direccion] * distancia;
            Celda* celda = mapa->obtenerCelda(filaFlama, columnaFlama);

            if (celda == nullptr) {
                break;
            }

            const int xFlama = x + cambioColumna[direccion] * tamanoCelda * distancia;
            const int yFlama = y + cambioFila[direccion] * tamanoCelda * distancia;
            bool continuar = true;
            bool mostrarFlama = true;

            if (celda->esObstaculo()) {
                celda->recibirExplosion();



                const bool destruida = celda->estaDestruida();
                const TipoItem item = celda->obtenerItem();
                if (!destruida) {
                    sonidoCajaPendiente = true;
                    continuar = false;
                    mostrarFlama = false;
                } else {
                    if (item == TipoItem::Alcance) {
                        alcanceDireccion += tamanoItemAlcance;
                        sonidoAlcancePendiente = true;
                    } else if (item != TipoItem::Ninguno) {
                        celda->setItemDisponible();
                    }
                    if (item != TipoItem::Alcance) {
                        continuar = false;
                    }
                }
            } else {
                if (reaccionEnCadena(filaFlama, columnaFlama, retrasoPorAnillo * distancia)) {
                    continuar = false;
                }
            }



            if (mostrarFlama) {
                 int inicioMs = retrasoPorAnillo * (distancia - 1);
                 int finMs = inicioMs + duracion;
                agregarCasilla(explosion, filaFlama, columnaFlama, inicioMs, finMs, xFlama, yFlama);
                if (finMs > explosion->duracionMs) {
                    explosion->duracionMs = finMs;
                }
            }



            if (!continuar) {
                break;
            }
        }
    }

    if (ultimaExplosion == nullptr) {
        primeraExplosion = explosion;
    } else {
        ultimaExplosion->siguiente = explosion;
    }
    ultimaExplosion = explosion;
}
void SistemaExplosion::actualizar(int milisegundos){
    if (milisegundos <= 0) {
        return;
    }

    procesarReaccionesPendientes(milisegundos);

    ExplosionActiva* anterior = nullptr;
    ExplosionActiva* explosion = primeraExplosion;
    while (explosion != nullptr) {
        explosion->tiempoMs += milisegundos;
        if (explosion->centro != nullptr && explosion->tiempoMs >= duracionCentroMs) {
            delete explosion->centro;
            explosion->centro = nullptr;
        }

        NodoCasillaEnLlamas* casilla = explosion->primeraCasilla;
        while (casilla != nullptr) {
             bool activa = explosion->tiempoMs >= casilla->inicioMs && explosion->tiempoMs < casilla->finMs;

            if (casilla->flama != nullptr) {
                if (explosion->tiempoMs >= casilla->finMs) {
                    delete casilla->flama;
                    casilla->flama = nullptr;
                } else {
                casilla->flama->setVisible(activa);
                if (activa) {
                    int cuadro = ((explosion->tiempoMs - casilla->inicioMs) / msPorCuadroFlama) % 2;
                    casilla->flama->setPixmap(cuadrosFlama[cuadro]);
                }
            }
            }

            if (!activa) {
                casilla = casilla->siguiente;
                continue;
            }

            if (!explosion->jugadorDanado && jugadorEnCasilla(casilla->fila, casilla->columna)) {
                jugador->recibirDanioPorExplosion(1);
                qDebug() << "1: explosion dano al jugador";
                explosion->jugadorDanado = true;
                sonidoDanoPendiente = true;
            }

            if (enemigos != nullptr) {
                enemigos->recibirExplosionEnCasilla(casilla->fila, casilla->columna, explosion->identificador);
            }
            casilla = casilla->siguiente;
        }

        if (explosion->tiempoMs >= explosion->duracionMs) {
            ExplosionActiva* eliminada = explosion;
            explosion = explosion->siguiente;
            if (anterior == nullptr) {
                primeraExplosion = explosion;
            } else {
                anterior->siguiente = explosion;
            }
            if (ultimaExplosion == eliminada) {
                ultimaExplosion = anterior;
            }
            if (enemigos != nullptr) {
                enemigos->finalizarExplosion(eliminada->identificador);
            }
            eliminarExplosion(eliminada);
        } else {
            anterior = explosion;
            explosion = explosion->siguiente;
        }
    }
}


void SistemaExplosion::agregarCasilla(ExplosionActiva* explosion, int fila, int columna, int inicioMs, int finMs, int x, int y){
    if (explosion == nullptr) {
        return;
    }

    NodoCasillaEnLlamas* nueva = new NodoCasillaEnLlamas(fila, columna, inicioMs, finMs, explosion->primeraCasilla);



    if (escena != nullptr && mapa != nullptr) {
        int celda = mapa->obtenerTamanoCelda();
        nueva->flama = new QGraphicsPixmapItem(cuadrosFlama[0]);
        escena->addItem(nueva->flama);
        nueva->flama->setPos(columna * celda, fila * celda);
        nueva->flama->setZValue(0.5);
        nueva->flama->setVisible(false);
    }

    explosion->primeraCasilla = nueva;
}

void SistemaExplosion::eliminarExplosion(ExplosionActiva* explosion){
    if (explosion == nullptr) {
        return;
    }
    while (explosion->primeraCasilla != nullptr) {
        NodoCasillaEnLlamas* eliminada = explosion->primeraCasilla;
        explosion->primeraCasilla = eliminada->siguiente;
        delete eliminada->flama;
        delete eliminada;
    }
    delete explosion->centro;
    delete explosion;
}

bool SistemaExplosion::jugadorEnCasilla(int fila, int columna) const
{
    if (jugador == nullptr || mapa == nullptr || tamanoJugador <= 0 ||
        mapa->obtenerTamanoCelda() <= 0) {
        return false;
    }

    QGraphicsRectItem* figura = jugador->obtenerFigura();
    if (figura == nullptr) {
        return false;
    }

    const int tamanoCelda = mapa->obtenerTamanoCelda();
    const int centroX = static_cast<int>(figura->pos().x()) + tamanoJugador / 2;
    const int centroY = static_cast<int>(figura->pos().y()) + tamanoJugador / 2;
    return centroY / tamanoCelda == fila && centroX / tamanoCelda == columna;
}


bool SistemaExplosion::reaccionEnCadena(int filaFlama, int columnaFlama, int retraso){
    if (mapa == nullptr || bombas == nullptr || mapa->obtenerCelda(filaFlama, columnaFlama) == nullptr) {
        return false;
    }

    int xBomba = 0;
    int yBomba = 0;
    int alcanceBomba = 0;
    if (!bombas->localizarBomba(filaFlama, columnaFlama, xBomba, yBomba, alcanceBomba, mapa->obtenerTamanoCelda(), tamanoJugador)) {
        return false;
    }

    ReaccionPendiente* nueva = new ReaccionPendiente;
    nueva->fila = filaFlama;
    nueva->columna = columnaFlama;
    nueva->x = xBomba;
    nueva->y = yBomba;
    nueva->alcance = alcanceBomba;
    nueva->restanteMs = retraso;
    nueva->siguiente = primeraReaccion;
    primeraReaccion = nueva;
    return true;
}

void SistemaExplosion::procesarReaccionesPendientes(int milisegundos){
    for (ReaccionPendiente* r = primeraReaccion; r != nullptr; r = r->siguiente) {
        r->restanteMs -= milisegundos;
    }

    bool huboEjecucion = true;
    while (huboEjecucion) {
        huboEjecucion = false;

        ReaccionPendiente* anterior = nullptr;
        ReaccionPendiente* actual = primeraReaccion;
        while (actual != nullptr && actual->restanteMs > 0) {
            anterior = actual;
            actual = actual->siguiente;
        }

        if (actual == nullptr) {
            break;
        }

        int fila = actual->fila;
        int columna = actual->columna;
        int x = actual->x;
        int y = actual->y;
        int alcance = actual->alcance;

        if (anterior == nullptr) {
            primeraReaccion = actual->siguiente;
        } else {
            anterior->siguiente = actual->siguiente;
        }
        delete actual;

        ejecutarReaccion(fila, columna, x, y, alcance);
        huboEjecucion = true;
    }
}

void SistemaExplosion::ejecutarReaccion(int fila, int columna, int x, int y, int alcance){
    if (mapa == nullptr || bombas == nullptr) {
        return;
    }

    const int tamanoCelda = mapa->obtenerTamanoCelda();
    if (bombas->eliminarBombaEn(fila, columna, tamanoCelda, tamanoJugador)) {
        if (jugador != nullptr) {
            jugador->bombaExplotada();
        }
        crearExplosion(x, y, tamanoCelda, alcance);
    }
}
bool SistemaExplosion::consumirSonidoDano(){
    const bool resultado = sonidoDanoPendiente;
    sonidoDanoPendiente = false;
    return resultado;
}

bool SistemaExplosion::consumirSonidoItemAlcance(){
    const bool resultado = sonidoAlcancePendiente;
    sonidoAlcancePendiente = false;
    return resultado;
}


bool SistemaExplosion::consumirSonidoCaja(){
    const bool resultado = sonidoCajaPendiente;
    sonidoCajaPendiente = false;
    return resultado;
}