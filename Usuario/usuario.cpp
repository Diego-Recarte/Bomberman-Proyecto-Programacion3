#include "usuario.h"

Usuario::Usuario(std::string nombreN,std::string PINN,int nivelN,int trofeosN): nombre(nombreN), PIN(PINN), nivel(nivelN), trofeos(trofeosN),volumenMusica(50), volumenEfectos(50){
}


std::string Usuario::obtenerNombre(){
    return nombre;
}
std::string Usuario::obtenerContrasena(){
    return PIN;
}
int Usuario::obtenerNivel(){
    return nivel;
}
int Usuario::obtenerTrofeos(){
    return trofeos;
}
int Usuario::obtenerPuntaje(){
    return (trofeos * nivel) +estrellas;
}


int Usuario::obtenerVolumenMusica(){
    return volumenMusica;
}
int Usuario::obtenerVolumenEfectos(){
    return volumenEfectos;
}

void Usuario::establecerVolumenMusica(int volumen){
    if (volumen < 0 ||volumen > 100){
        return;
    }
    volumenMusica = volumen;
}
void Usuario::establecerVolumenEfectos(int volumen){
    if (volumen < 0 || volumen > 100){
        return;
    }
    volumenEfectos = volumen;
}
void Usuario::sumarNivel(int nivelPasado){
    if (nivelPasado == nivel){
       nivel++;
    }

}

bool Usuario::sumarTrofeo(){
    if (trofeos >= 16) {
        return false;
    }
    ++trofeos;
    return true;
}


int Usuario::obtenerEstrellas(){
    return estrellas;
}

void Usuario::sumarEstrellas(int cantidad){
    if (cantidad > 0) {
        estrellas += cantidad;
    }
}

void Usuario::establecerEstrellas(int cantidad){
    estrellas = cantidad < 0 ? 0 : cantidad;
}

