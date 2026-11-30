
#ifndef VENTANAPRINCIPAL_H
#define VENTANAPRINCIPAL_H

#include <QWidget>

#include "sistemausuarios.h"
#include <QThread>

class GestorAudio;
class QStackedWidget;
class VentanaMenu;
class VentanaJuego;
class VentanaBienvenida;
class VentanaInicioSesion;
class VentanaRegistro;
class SistemaUsuarios;
class VentanaRanking;
class VentanaAjustes;


class VentanaPrincipal : public QWidget
{
public:
    explicit VentanaPrincipal(SistemaUsuarios& sistema,QWidget* padre = nullptr);
    ~VentanaPrincipal();
private:

    QThread* hiloAudio = nullptr;
    GestorAudio* gestorAudio = nullptr;

    VentanaRanking* ranking = nullptr;
    QStackedWidget* pantallas = nullptr;

    VentanaMenu* menu = nullptr;
    VentanaJuego* juego = nullptr;



    VentanaBienvenida* bienvenida = nullptr;
    VentanaInicioSesion* inicioSesion = nullptr;

    VentanaRegistro* registro = nullptr;
    VentanaAjustes* ajustes = nullptr;

    void mostrarRegistro();

    void mostrarBienvenida();
    void mostrarInicioSesion();
    void mostrarMenu();
    void mostrarJuego();
    void volverMenuDesdeJuego();
    void mostrarAjustes();
    SistemaUsuarios& sistema;


    bool ajustesDesdeJuego = false;
    void mostrarAjustesDesdeJuego();
    void volverDeAjustes();

    QString musicaActual;
    void cambiarMusica(const QString& ruta);
    void reproducirEfecto(const QString& nombre);

private slots:
    void mostrarRanking();
};

#endif // VENTANAPRINCIPAL_H


