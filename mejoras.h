#ifndef MEJORAS_H
#define MEJORAS_H

#include <QString>

class Mejoras {
public:

    static int trofeosRequeridos(int indice);
    static bool desbloqueada(int indice, int trofeos);
    static QString nombre(int indice);
    static QString descripcion(int indice);
};

#endif // MEJORAS_H
