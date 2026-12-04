#ifndef USUARIO_H
#define USUARIO_H

#include <string>



class Usuario{

private:
    std::string nombre;
    std::string PIN;
    int nivel;
    int trofeos;
    int volumenMusica;
    int estrellas;
    int volumenEfectos;

public:
    Usuario(std::string nombreN,std::string PINN,int nivelN,int trofeosN);
    std::string obtenerNombre();
    std::string obtenerContrasena();
    int obtenerNivel();
    int obtenerTrofeos();
    int obtenerPuntaje();
    void sumarNivel(int nivelPasado);
    bool sumarTrofeo();
    int obtenerVolumenMusica();
    int obtenerVolumenEfectos();
    void establecerVolumenMusica(int volumen);
    void establecerVolumenEfectos(int volumen);

    int obtenerEstrellas();
    void sumarEstrellas(int cantidad);
    void establecerEstrellas(int cantidad);

};



#endif // USUARIO_H
