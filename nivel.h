#ifndef NIVEL_H
#define NIVEL_H
#include <string>
#include <QString>

struct NivelConfiguracion{
    int numero = 1;
    std::string nombre;
    int filas = 11;
    int columnas = 13;
    int porcentajeCajas = 30;
    int porcentajeFuertes = 0;
    int enemigosBasicos = 3;
    int enemigosPersecucion = 0;
    int enemigosEspectrales = 0;
    int tiempoSegundos = 180;
    int velocidadJugador = 5;
    bool elitesAlAcabarTiempo = false;
    bool enemigosSueltanItems = false;
    int trofeosJugador = 0;
    QString musica = ":/musicanivel1";
    QString fondo ="";






};


class Nivel{

public :
        static NivelConfiguracion crear(int numero);
        static NivelConfiguracion crearAleatorio();

};



#endif // NIVEL_H
