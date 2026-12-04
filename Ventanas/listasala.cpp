#include "listasala.h"

void ListaNombres::agregar(const QString& nombre) {
    NodoNombre* nuevo = new NodoNombre(nombre);
    if (primero == nullptr) primero = nuevo;
    else ultimo->siguiente = nuevo;
    ultimo = nuevo;
    ++cantidad;
}

bool ListaNombres::contiene(const QString& nombre) const {
    for (NodoNombre* actual = primero; actual != nullptr; actual = actual->siguiente) {
        if (actual->nombre == nombre) return true;
    }
    return false;
}

QString ListaNombres::unirCon(const QString& separador) const {
    QString resultado;
    for (NodoNombre* actual = primero; actual != nullptr; actual = actual->siguiente) {
        if (actual != primero) resultado += separador;
        resultado += actual->nombre;
    }
    return resultado;
}

void ListaNombres::vaciar() {
    while (primero != nullptr) {
        NodoNombre* siguiente = primero->siguiente;
        delete primero;
        primero = siguiente;
    }
    ultimo = nullptr;
    cantidad = 0;
}

void ListaSalas::agregar(const QString& id, const QString& nombre, const QString& admin,
                         int jugadores, int maxJugadores, bool inicioAutomatico) {
    NodoSala* nuevo = new NodoSala;
    nuevo->id = id;
    nuevo->nombre = nombre;
    nuevo->admin = admin;
    nuevo->jugadores = jugadores;
    nuevo->maxJugadores = maxJugadores;
    nuevo->inicioAutomatico = inicioAutomatico;
    if (primero == nullptr) primero = nuevo;
    else ultimo->siguiente = nuevo;
    ultimo = nuevo;
    ++cantidad;
}

void ListaSalas::vaciar() {
    while (primero != nullptr) {
        NodoSala* siguiente = primero->siguiente;
        delete primero;
        primero = siguiente;
    }
    ultimo = nullptr;
    cantidad = 0;
}