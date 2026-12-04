#ifndef LISTASALA_H
#define LISTASALA_H

#include <QString>

class NodoNombre {
public:
    explicit NodoNombre(const QString& valor) : nombre(valor) {}
    QString nombre;
    NodoNombre* siguiente = nullptr;
};

class ListaNombres {
public:
    ListaNombres() = default;
    ~ListaNombres() { vaciar(); }
    ListaNombres(const ListaNombres&) = delete;
    ListaNombres& operator=(const ListaNombres&) = delete;

    void agregar(const QString& nombre);
    bool contiene(const QString& nombre) const;
    QString unirCon(const QString& separador) const;
    int obtenerCantidad() const { return cantidad; }
    void vaciar();

private:
    NodoNombre* primero = nullptr;
    NodoNombre* ultimo = nullptr;
    int cantidad = 0;
};

class NodoSala {
public:
    QString id, nombre, admin;
    int jugadores = 0;
    int maxJugadores = 0;
    bool inicioAutomatico = false;
    NodoSala* siguiente = nullptr;
};

class ListaSalas {
public:
    ListaSalas() = default;
    ~ListaSalas() { vaciar(); }
    ListaSalas(const ListaSalas&) = delete;
    ListaSalas& operator=(const ListaSalas&) = delete;

    void agregar(const QString& id, const QString& nombre, const QString& admin,
                 int jugadores, int maxJugadores, bool inicioAutomatico);
    NodoSala* obtenerPrimero() const { return primero; }
    int obtenerCantidad() const { return cantidad; }
    void vaciar();

private:
    NodoSala* primero = nullptr;
    NodoSala* ultimo = nullptr;
    int cantidad = 0;
};

#endif // LISTASALA_H