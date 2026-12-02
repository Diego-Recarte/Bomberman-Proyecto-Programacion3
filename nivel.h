#ifndef NIVEL_H
#define NIVEL_H
#include <string>
#include <QString>
#include <QtGlobal>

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

    bool cooperativo = false;
    int cantidadJugadores = 1;
    quint32 semilla = 0;

    QString fondo ="";







};


class Nivel{

public :
        static NivelConfiguracion crear(int numero);
        static NivelConfiguracion crearAleatorio();
        static NivelConfiguracion crearCooperativo(int cantidadJugadores, quint32 semilla);

};



#endif // NIVEL_H
