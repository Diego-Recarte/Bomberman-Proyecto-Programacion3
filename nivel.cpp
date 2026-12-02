#include "nivel.h"


#include <cstdlib>

NivelConfiguracion Nivel::crear(int numero){

    NivelConfiguracion configuracion;
    configuracion.numero = numero;
    if (numero == 1) {
        configuracion.nombre = "fortaleza";
        configuracion.filas = 11;
        configuracion.columnas = 13;
        configuracion.porcentajeCajas = 30;
        configuracion.enemigosBasicos = 3;
        configuracion.tiempoSegundos = 180;
        configuracion.musica= "qrc:/musicanivel1";
        configuracion.fondo=":/fondonivel1";
    } else if (numero == 2) {
        configuracion.nombre = "Laberinto Subterráneo";
        configuracion.filas = 13;
        configuracion.columnas = 15;
        configuracion.porcentajeCajas = 55;
        configuracion.porcentajeFuertes = 20;
        configuracion.enemigosBasicos = 0;
        configuracion.enemigosPersecucion = 5;
        configuracion.tiempoSegundos = 150;
        configuracion.enemigosSueltanItems = true;
        configuracion.musica= "qrc:/musicanivel2";
        configuracion.fondo=":/fondonivel2";
    } else {
        configuracion.nombre = "Ciudadela Infernal";
        configuracion.filas = 15;
        configuracion.columnas = 19;
        configuracion.porcentajeCajas = 55;
        configuracion.porcentajeFuertes = 25;
        configuracion.enemigosBasicos = 2;
        configuracion.enemigosPersecucion = 2;
        configuracion.enemigosEspectrales = 3;
        configuracion.tiempoSegundos = 120;
        configuracion.velocidadJugador = 6;
        configuracion.elitesAlAcabarTiempo = true;
        configuracion.musica= "qrc:/musicanivel3";
        configuracion.fondo=":/fondonivel3";
    }
    return configuracion;
}

NivelConfiguracion  Nivel::crearAleatorio(){
    NivelConfiguracion configuracion;
    configuracion.numero = 0;
    configuracion.nombre = "Modo libre";
    configuracion.filas = 11 + 2 * (rand() % 3);
    configuracion.columnas = 13 + 2 * (rand() % 4);
    configuracion.porcentajeCajas = 30 + rand() % 31;
    configuracion.porcentajeFuertes = rand() % 30;
    configuracion.tiempoSegundos = 120 + rand() % 61;
    configuracion.enemigosSueltanItems = (rand() % 2 == 0);

    int total = 3 + rand() % 5;
    configuracion.enemigosEspectrales = rand() % (total / 2 + 1);
    configuracion.enemigosPersecucion = rand() % (total - configuracion.enemigosEspectrales + 1);
    configuracion.enemigosBasicos = total - configuracion.enemigosEspectrales - configuracion.enemigosPersecucion;

    total = rand() % 3+1;
    switch (total){
    case 1:{
        configuracion.musica= "qrc:/musicanivel1";
        configuracion.fondo=":/fondonivel1";
        break;
    }
    case 2:{
        configuracion.musica= "qrc:/musicanivel2";
        configuracion.fondo=":/fondonivel2";
        break;
    }
    case 3:{
        configuracion.musica= "qrc:/musicanivel3";
        configuracion.fondo=":/fondonivel3";
        break;
    }
    default:{
        break;
    }
    }

    return configuracion;
}