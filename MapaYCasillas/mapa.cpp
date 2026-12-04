#include "mapa.h"
#include <algorithm>


Mapa::Mapa(int filas, int columnas, int tamanoCelda){
    this->filas = filas;
    this->columnas = columnas;
    this->tamanoCelda = tamanoCelda;
}

Mapa::~Mapa()
{
    if (mapa != nullptr){
        for (int fila = 0; fila < filas; fila++){
            delete[] mapa[fila];
        }

        delete[] mapa;
    }
}

QPoint Mapa::puntoSpawn(int indice) const {
    if (indice >= 0 && indice < puntosSpawns.size()) return puntosSpawns.at(indice);
    const QPoint puntos[5] = {
        QPoint(1, 1),
        QPoint(columnas - 2, 1),
        QPoint(1, filas - 2),
        QPoint(columnas - 2, filas - 2),
        QPoint(columnas / 2, filas / 2 - 1)
    };
    return puntos[std::clamp(indice, 0, 4)];
}

QPoint Mapa::obtenerPuntoSpawn(int indice) const {
    return puntoSpawn(indice);
}

bool Mapa::zonaSpawn(int fila, int columna) const {
    for (int indice = 0; indice < cantidadSpawns; ++indice) {
        const QPoint centro = puntoSpawn(indice);
        if (qAbs(fila - centro.y()) <= 2 && qAbs(columna - centro.x()) <= 2) return true;
    }
    return false;
}

void Mapa::crearMapa(int porcentajeCajas, int porcentajeFuertes, int cantidadSpawns){
    if (mapa != nullptr || filas <= 0 || columnas <= 0) return;
    this->cantidadSpawns = std::clamp(cantidadSpawns, 1, 5);
    generarPuntosSpawn();

    mapa = new Celda*[filas]{};

    for (int fila = 0; fila < filas; fila++){
        mapa[fila] = new Celda[columnas]{};

        for (int columna = 0; columna < columnas; columna++){
            bool contorno = fila == 0 || fila == filas - 1 || columna == 0 || columna == columnas - 1;
            bool pilar = fila % 2 == 0 && columna % 2 == 0;
            bool zonaInicio = this->cantidadSpawns == 1
                ? fila <= 2 && columna <= 2
                : zonaSpawn(fila, columna);

            const bool limpiarSpawn = this->cantidadSpawns > 1 && zonaInicio;
            if (contorno || (pilar && !limpiarSpawn)) {
                mapa[fila][columna] = Celda(Tipo::pared);
            } else if (!zonaInicio && rand() % 100 < porcentajeCajas) {
                bool fuerte = rand() % 100 < porcentajeFuertes;
                mapa[fila][columna] = Celda(fuerte ? Tipo::cajaFuerte : Tipo::caja);
            }

            if (mapa[fila][columna].esDestructible()) {
                switch (rand() % 10 + 1) {

                case 1:{
                    mapa[fila][columna].asignarItem(TipoItem::Alcance);
                    break;
                }
                case 2:{
                    mapa[fila][columna].asignarItem(TipoItem::masVida);
                    break;
                }
                case 3:{
                        mapa[fila][columna].asignarItem(TipoItem::Velocidad);
                    break;
                }
                case 4:{
                        mapa[fila][columna].asignarItem(TipoItem::BombaExtra);
                    break;
                }
                case 5:{
                        mapa[fila][columna].asignarItem(TipoItem::cura);
                    break;
                }
                default: break;
                }
            }
        }
    }

    int totalCajas = 0;
    for (int f = 0; f < filas; f++)
        for (int c = 0; c < columnas; c++)
            if (mapa[f][c].esDestructible()) ++totalCajas;

    if (totalCajas > 0) {
        int elegida = rand() % totalCajas;
        for (int f = 0; f < filas; f++)
            for (int c = 0; c < columnas; c++)
                if (mapa[f][c].esDestructible()) {
                    if (elegida == 0) { mapa[f][c].asignarItem(TipoItem::Portal); return; }
                    --elegida;
                }
    }
}

void Mapa::generarPuntosSpawn() {
    puntosSpawns.clear();
    if (cantidadSpawns <= 1) {
        puntosSpawns.append(QPoint(1, 1));
        return;
    }

    const int margen = 3;
    const int anchoDisponible = columnas - 2 * margen;
    const int altoDisponible = filas - 2 * margen;
    if (anchoDisponible <= 0 || altoDisponible <= 0) return;

    const int intentosMaximos = 2000;
    for (int intento = 0; intento < intentosMaximos && puntosSpawns.size() < cantidadSpawns; ++intento) {
        const int columna = margen + rand() % anchoDisponible;
        const int fila = margen + rand() % altoDisponible;
        const QPoint candidata(columna, fila);
        bool suficientementeSeparada = true;
        for (const QPoint& existente : puntosSpawns) {
            if (qAbs(candidata.x() - existente.x()) + qAbs(candidata.y() - existente.y()) < 8) {
                suficientementeSeparada = false;
                break;
            }
        }
        if (suficientementeSeparada) puntosSpawns.append(candidata);
    }

    const QPoint respaldo[5] = {
        QPoint(3, 3), QPoint(columnas - 4, 3), QPoint(3, filas - 4),
        QPoint(columnas - 4, filas - 4), QPoint(columnas / 2, filas / 2)
    };
    for (int i = 0; puntosSpawns.size() < cantidadSpawns && i < 5; ++i) {
        if (!puntosSpawns.contains(respaldo[i])) puntosSpawns.append(respaldo[i]);
    }
}

bool Mapa::esObstaculo(int fila, int columna) const
{
    if (mapa == nullptr || fila < 0 || fila >= filas ||
        columna < 0 || columna >= columnas){
        return true;
    }

    if (mapa[fila] == nullptr) {
        return true;
    }

    return mapa[fila][columna].esObstaculo();
}
bool Mapa::esPared(int fila, int columna) const{
    if (mapa == nullptr || fila < 0 || fila >= filas ||
        columna < 0 || columna >= columnas){
        return true;
    }

    if (mapa[fila] == nullptr) {
        return true;
    }
    return mapa[fila][columna].obtenerTipo() == Tipo::pared;
}

Celda* Mapa::obtenerCelda(int fila, int columna)
{
    if (mapa == nullptr || fila < 0 || fila >= filas ||
        columna < 0 || columna >= columnas) {
        return nullptr;
    }

    if (mapa[fila] == nullptr) {
        return nullptr;
    }

    return &mapa[fila][columna];
}

int Mapa::obtenerFilas() const{
    return filas;
}

int Mapa::obtenerColumnas() const
{
    return columnas;
}

int Mapa::obtenerTamanoCelda() const
{
    return tamanoCelda;
}

void Mapa::dibujar(QGraphicsScene* escena, int tamanoJugador)
{
    if (mapa == nullptr || escena == nullptr || tamanoCelda <= 0 || tamanoJugador <= 0) {
        return;
    }

    for (int fila = 0; fila < filas; ++fila) {
        for (int columna = 0; columna < columnas; ++columna) {
            mapa[fila][columna].dibujar(escena, columna * tamanoCelda,fila * tamanoCelda, tamanoCelda, tamanoJugador);
        }
    }
}


bool Mapa::colocarTesoroEnCaja(){
    if (mapa == nullptr) return false;

    int total = 0;
    for (int f = 0; f < filas; f++)
        for (int c = 0; c < columnas; c++)
            if (mapa[f][c].esDestructible() && mapa[f][c].obtenerItem() != TipoItem::Portal) ++total;

    if (total == 0) return false;

    int elegida = rand() % total;
    for (int f = 0; f < filas; f++)
        for (int c = 0; c < columnas; c++)
            if (mapa[f][c].esDestructible() && mapa[f][c].obtenerItem() != TipoItem::Portal) {
                if (elegida == 0) {
                    mapa[f][c].asignarItem(TipoItem::Tesoro);
                    return true;
                }
                --elegida;
            }
    return false;
}

bool Mapa::colocarEstrellas(int cantidad){
    if (mapa == nullptr || cantidad <= 0) return false;

    int colocadas = 0;

    for (int intento = 0; intento < 500 && colocadas < 2; ++intento) {
        const int fila = 1 + rand() % (filas - 2);
        const int columna = 1 + rand() % (columnas - 2);

        Celda* celda = obtenerCelda(fila, columna);
        if (celda == nullptr) continue;
        if (celda->obtenerTipo() != Tipo::vacio) continue;
        if (celda->obtenerItem() != TipoItem::Ninguno) continue;

        celda->colocarItem(TipoItem::Estrella);
        ++colocadas;
    }

    for (int intento = 0; intento < 500 && colocadas < 4; ++intento) {
        const int fila = 1 + rand() % (filas - 2);
        const int columna = 1 + rand() % (columnas - 2);
        Celda* celda = obtenerCelda(fila, columna);
        if (celda == nullptr) continue;
        if (!celda->esDestructible()) continue;
        if (celda->obtenerItem() != TipoItem::Ninguno) continue;
        celda->asignarItem(TipoItem::Estrella);
        ++colocadas;
    }

    return colocadas == cantidad;
}
