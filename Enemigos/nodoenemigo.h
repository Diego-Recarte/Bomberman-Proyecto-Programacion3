#ifndef NODOENEMIGO_H
#define NODOENEMIGO_H

class Enemigo;

struct NodoEnemigo
{
    explicit NodoEnemigo(Enemigo* enemigo) : enemigo(enemigo) {}

    Enemigo* enemigo = nullptr;
    NodoEnemigo* siguiente = nullptr;
};

#endif // NODOENEMIGO_H
