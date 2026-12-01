#include "mejoras.h"

int Mejoras::trofeosRequeridos(int indice){
    return (indice + 1) * 4;
}

bool Mejoras::desbloqueada(int indice, int trofeos){
    return trofeos >= trofeosRequeridos(indice);
}

QString Mejoras::nombre(int indice){
    switch (indice) {
    case 0: return QString::fromUtf8("+1 Bomba");
    case 1: return QString::fromUtf8("+1 Vida");
    case 2: return QString::fromUtf8("Más inmunidad");
    case 3: return QString::fromUtf8("+1 Alcance");
    default: return QString();
    }
}

QString Mejoras::descripcion(int indice){
    switch (indice) {
    case 0: return QString::fromUtf8("Puedes colocar una bomba más a la vez.");
    case 1: return QString::fromUtf8("Empiezas cada partida con una vida más.");
    case 2: return QString::fromUtf8("Tras recibir un golpe, eres inmune más tiempo.");
    case 3: return QString::fromUtf8("Tus bombas llegan una casilla más lejos.");
    default: return QString();
    }
}