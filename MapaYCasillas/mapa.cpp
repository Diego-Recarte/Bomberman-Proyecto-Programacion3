#include "mapa.h"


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

void Mapa::crearMapa(int porcentajeCajas, int porcentajeFuertes){
    if (mapa != nullptr || filas <= 0 || columnas <= 0) return;

    mapa = new Celda*[filas]{};

    for (int fila = 0; fila < filas; fila++){
        mapa[fila] = new Celda[columnas]{};

        for (int columna = 0; columna < columnas; columna++){
            bool contorno = fila == 0 || fila == filas - 1 || columna == 0 || columna == columnas - 1;
            bool pilar = fila % 2 == 0 && columna % 2 == 0;
            bool zonaInicio = fila <= 2 && columna <= 2;

            if (contorno || pilar) {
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