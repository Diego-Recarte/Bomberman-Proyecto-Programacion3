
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
class ClienteSockets;
class VentanaRanking;
class VentanaAjustes;
class VentanaSeleccionNivel;
#include "ventanavictoria.h"
#include "ventanaderrota.h"
#include "ventanamodounjugador.h"
#include "ventanacazafortuna.h"
#include "controladorjuego.h"
#include "ventanatipojuego.h"
#include "ventanainstrucciones.h"
#include "ventanacooperativo.h"





class VentanaPrincipal : public QWidget
{
public:
    explicit VentanaPrincipal(SistemaUsuarios& sistema,QWidget* padre = nullptr);
    ~VentanaPrincipal();
private:

    QThread* hiloAudio = nullptr;
    GestorAudio* gestorAudio = nullptr;
    ClienteSockets* sockets = nullptr;

    VentanaRanking* ranking = nullptr;
    QStackedWidget* pantallas = nullptr;

    VentanaMenu* menu = nullptr;



    VentanaJuego* juego = nullptr;
    VentanaBienvenida* bienvenida = nullptr;
    VentanaInicioSesion* inicioSesion = nullptr;
    VentanaSeleccionNivel* seleccion = nullptr;
    VentanaRegistro* registro = nullptr;
    VentanaAjustes* ajustes = nullptr;
    void finalizarPartida(bool victoria);
    void mostrarRegistro();

    void mostrarBienvenida();
    void solicitarSesionCompartida();
    void publicarRankingLocal();
    void procesarRespuestaSesion(bool aceptado, const QString& mensaje);
    void mostrarInicioSesion();
    void mostrarMenu();
    void mostrarInstruccions();

    void volverMenuDesdeJuego();
    void mostrarAjustes();
    SistemaUsuarios& sistema;


    bool ajustesDesdeJuego = false;
    bool partidaCooperativa = false;
    void mostrarAjustesDesdeJuego();
    void volverDeAjustes();
    int nivelActual = 0;
    QString musicaActual;
    void cambiarMusica(const QString& ruta);
    void reproducirEfecto(const QString& nombre);

    VentanaVictoria* ventanaVictoria = nullptr;
    VentanaDerrota* ventanaDerrota = nullptr;
    VentanaModoUnJugador* ventanaModo = nullptr;
    VentanaTipoJuego* ventanaTipoJuego = nullptr;
    VentanaCazaFortuna* ventanaCazaFortunas = nullptr;
    VentanaCooperativo* ventanaCooperativo = nullptr;

    VentanaInstrucciones* ventanaInstrucciones = nullptr;
private slots:
    void mostrarRanking();
    void mostrarSeleccionNivel();
    void iniciarNivel(int nivel);
    void alTerminarPartida(bool victoria);
    void mostrarModo();
    void mostrarCazaFortunas();
    void iniciarModoLibre();
    void alSiguienteNivel();
    void alReintentar();
    void mostrarTipoJuego();
    void mostrarInstrucciones();

};

#endif // VENTANAPRINCIPAL_H


