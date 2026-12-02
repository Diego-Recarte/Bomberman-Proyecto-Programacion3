#include "ventanaprincipal.h"

#include <QStackedWidget>
#include <QVBoxLayout>
#include "gestoraudio.h"
#include "ventanamenu.h"
#include "ventanabienvenida.h"
#include "ventanajuego.h"
#include "ventanainiciosesion.h"
#include "ventanaregistro.h"
#include "ventanaranking.h"
#include "ventanaajustes.h"
#include <QMessageBox>
#include "ventanaseleccionnivel.h"
#include "nivel.h"
#include <QTimer>
#include <iostream>



VentanaPrincipal::VentanaPrincipal(SistemaUsuarios& sistema, QWidget* padre): QWidget(padre), sistema(sistema){

    setWindowTitle("Bomberman");

    pantallas = new QStackedWidget(this);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(pantallas);

    hiloAudio = new QThread(this);

    gestorAudio = new GestorAudio();
    gestorAudio->moveToThread(hiloAudio);

    connect(hiloAudio, &QThread::started, gestorAudio, &GestorAudio::inicializar);
    connect(hiloAudio, &QThread::finished, gestorAudio, &QObject::deleteLater);

    hiloAudio->start();

    bienvenida = new VentanaBienvenida();
    pantallas->addWidget(bienvenida);
    connect(bienvenida, &VentanaBienvenida::salirSolicitado, this, &QWidget::close);

    inicioSesion = new VentanaInicioSesion(sistema);
    pantallas->addWidget(inicioSesion);
    connect(bienvenida, &VentanaBienvenida::inicioSesionSolicitado, this, &VentanaPrincipal::mostrarInicioSesion);
    connect(inicioSesion, &VentanaInicioSesion::volverSolicitado, this, &VentanaPrincipal::mostrarBienvenida);

    registro = new VentanaRegistro(sistema);
    pantallas->addWidget(registro);
    connect(bienvenida, &VentanaBienvenida::registroSolicitado, this, &VentanaPrincipal::mostrarRegistro);
    connect(registro, &VentanaRegistro::volverSolicitado, this, &VentanaPrincipal::mostrarBienvenida);

    menu = new VentanaMenu(sistema);
    pantallas->addWidget(menu);
    ventanaInstrucciones = new VentanaInstrucciones();
    pantallas->addWidget(ventanaInstrucciones);
    connect(menu, &VentanaMenu::sesionCerrada, this, &VentanaPrincipal::mostrarBienvenida);
    connect(menu, &VentanaMenu::salirSolicitado, this, &QWidget::close);
    connect(menu, &VentanaMenu::cuentaBorrada, this, &VentanaPrincipal::mostrarBienvenida);
    connect(menu, &VentanaMenu::jugarSolicitado, this, &VentanaPrincipal::mostrarModo);
    connect(menu, &VentanaMenu::rankingSolicitado, this, &VentanaPrincipal::mostrarRanking);
    connect(menu, &VentanaMenu::ajustesSolicitados, this, &VentanaPrincipal::mostrarAjustes);
    connect (menu, &VentanaMenu ::instruccionesSolicitadas, this, &VentanaPrincipal ::mostrarInstrucciones );
    connect(inicioSesion, &VentanaInicioSesion::accesoExitoso, this, &VentanaPrincipal::mostrarMenu);
    connect(registro, &VentanaRegistro::registroExitoso, this, &VentanaPrincipal::mostrarMenu);

    seleccion = new VentanaSeleccionNivel();
    pantallas->addWidget(seleccion);
    connect(seleccion, &VentanaSeleccionNivel::nivelSolicitado, this, &VentanaPrincipal::iniciarNivel);
    connect(seleccion, &VentanaSeleccionNivel::volverSolicitado, this, &VentanaPrincipal::mostrarTipoJuego);

    ranking = new VentanaRanking(sistema);
    pantallas->addWidget(ranking);
    connect(ranking, &VentanaRanking::volverSolicitado, this, &VentanaPrincipal::mostrarMenu);

    ajustes = new VentanaAjustes(sistema);
    pantallas->addWidget(ajustes);
    connect(ajustes, &VentanaAjustes::volverSolicitado, this, &VentanaPrincipal::volverDeAjustes);

    connect(ajustes, &VentanaAjustes::volumenMusicaCambiado, gestorAudio, [gestor = gestorAudio](int volumen){
        gestor->cambiarVolumenMusica(volumen / 100.0);
    });
    connect(ajustes, &VentanaAjustes::volumenEfectosCambiado, gestorAudio, [gestor = gestorAudio](int volumen){
        gestor->cambiarVolumenEfectos(volumen / 100.0);
    });

    connect(menu, &VentanaMenu::jugarSolicitado, this, [this]() { reproducirEfecto("boton"); });
    connect(menu, &VentanaMenu::rankingSolicitado, this, [this]() { reproducirEfecto("boton"); });
    connect(menu, &VentanaMenu::ajustesSolicitados, this, [this]() { reproducirEfecto("boton"); });

    ventanaVictoria = new VentanaVictoria();
    ventanaDerrota = new VentanaDerrota();
    ventanaModo = new VentanaModoUnJugador();
    ventanaTipoJuego = new VentanaTipoJuego();
    ventanaCazaFortunas = new VentanaCazaFortuna();

    pantallas->addWidget(ventanaVictoria);
    pantallas->addWidget(ventanaDerrota);
    pantallas->addWidget(ventanaModo);
    pantallas->addWidget(ventanaTipoJuego);
    pantallas->addWidget(ventanaCazaFortunas);

    connect(ventanaVictoria, &VentanaVictoria::siguienteNivelSolicitado, this, &VentanaPrincipal::alSiguienteNivel);
    connect(ventanaVictoria, &VentanaVictoria::volverMenuSolicitado, this, &VentanaPrincipal::mostrarMenu);

    connect(ventanaDerrota, &VentanaDerrota::reintentarSolicitado, this, &VentanaPrincipal::alReintentar);
    connect(ventanaDerrota, &VentanaDerrota::salirSolicitado, this, &VentanaPrincipal::mostrarMenu);

    connect(ventanaModo, &VentanaModoUnJugador::unJugadorSolicitado, this, &VentanaPrincipal::mostrarTipoJuego);
    connect(ventanaModo, &VentanaModoUnJugador::dosJugadoresSolicitado, this, &VentanaPrincipal::mostrarMenu);
    connect(ventanaModo, &VentanaModoUnJugador::volverSolicitado, this, &VentanaPrincipal::mostrarMenu);

    connect(ventanaTipoJuego, &VentanaTipoJuego::historiaSolicitada, this, &VentanaPrincipal::mostrarSeleccionNivel);
    connect(ventanaTipoJuego, &VentanaTipoJuego::cazaFortunasSolicitado, this, &VentanaPrincipal::mostrarCazaFortunas);
    connect(ventanaTipoJuego, &VentanaTipoJuego::volverSolicitado, this, &VentanaPrincipal::mostrarModo);

    connect(ventanaCazaFortunas, &VentanaCazaFortuna::jugarSolicitado, this, &VentanaPrincipal::iniciarModoLibre);
    connect(ventanaCazaFortunas, &VentanaCazaFortuna::salirSolicitado, this, &VentanaPrincipal::mostrarTipoJuego);


    connect (ventanaInstrucciones, &VentanaInstrucciones::salirSolicitado, this, &VentanaPrincipal::mostrarMenu);
    mostrarBienvenida();
}
VentanaPrincipal::~VentanaPrincipal(){
    if (hiloAudio != nullptr) {
        sistema.guardarUsuariosEnArchivo();
        hiloAudio->quit();
        hiloAudio->wait();
    }

}
void VentanaPrincipal::mostrarMenu(){
    cambiarMusica("qrc:/musicamenu");

    ajustes->cargarValores();
    Usuario* usuario = sistema.obtenerUsuarioActivo();
    if (usuario ==nullptr){
        menu->actualizarTrofeos(0);

    }else{

    menu->actualizarTrofeos(usuario->obtenerTrofeos() );
    }

    pantallas->setCurrentWidget(menu);

}

void VentanaPrincipal::volverMenuDesdeJuego()
{
    if (juego != nullptr) {
        VentanaJuego* partidaTerminada = juego;
        juego = nullptr;
        pantallas->removeWidget(partidaTerminada);
        partidaTerminada->deleteLater();
    }
    mostrarMenu();
}

void VentanaPrincipal::mostrarBienvenida(){
    cambiarMusica("qrc:/musicainicial");

    pantallas->setCurrentWidget(bienvenida);
}
void VentanaPrincipal::mostrarInicioSesion(){
    std::cout<<"mostrar"<<std::endl;
    pantallas->setCurrentWidget(inicioSesion);
    inicioSesion->limpiarCampos();
}
void VentanaPrincipal::mostrarRegistro()
{
    pantallas->setCurrentWidget(registro);
    registro->limpiarCampos();
}

void VentanaPrincipal::mostrarRanking(){
    ranking->actualizarRanking();
    pantallas->setCurrentWidget(ranking);
}

void VentanaPrincipal::mostrarAjustes(){
    ajustesDesdeJuego = false;
    ajustes->cargarValores();
    pantallas->setCurrentWidget(ajustes);
}


void VentanaPrincipal::mostrarAjustesDesdeJuego(){
    ajustesDesdeJuego = true;

    if (juego != nullptr) {
        juego->pausar();
    }

    ajustes->cargarValores();
    pantallas->setCurrentWidget(ajustes);
}

void VentanaPrincipal::volverDeAjustes(){
    if (ajustesDesdeJuego && juego != nullptr) {
        pantallas->setCurrentWidget(juego);
        juego->reanudar();
    }
    else {
        mostrarMenu();
    }

    ajustesDesdeJuego = false;
}


void VentanaPrincipal::cambiarMusica(const QString& ruta){
    if (ruta == musicaActual) {
        return;
    }

    musicaActual = ruta;

    QMetaObject::invokeMethod(gestorAudio, [gestor = gestorAudio, ruta]() {
        gestor->reproducirMusica(ruta);
    });
}

void VentanaPrincipal::reproducirEfecto(const QString& nombre){
    QMetaObject::invokeMethod(gestorAudio, [gestor = gestorAudio, nombre]() {
        gestor->reproducirEfecto(nombre);
    });
}



void VentanaPrincipal::iniciarNivel(int nivelSeleccionado){
    nivelActual = nivelSeleccionado;

    if (juego != nullptr) {
        pantallas->removeWidget(juego);
        juego->deleteLater();
        juego = nullptr;
    }


    NivelConfiguracion cfg = (nivelSeleccionado == 0) ? Nivel::crearAleatorio() : Nivel::crear(nivelSeleccionado);

    Usuario* u = sistema.obtenerUsuarioActivo();
    if (u != nullptr) {
        cfg.trofeosJugador = u->obtenerTrofeos();
    }


    juego = new VentanaJuego(cfg);
    pantallas->addWidget(juego);

    cambiarMusica(cfg.musica);

    connect(juego, &VentanaJuego::ajustesSolicitados, this, &VentanaPrincipal::mostrarAjustesDesdeJuego);
    connect(juego, &VentanaJuego::solicitudEfecto, this, &VentanaPrincipal::reproducirEfecto);
    connect(juego, &VentanaJuego::partidaFinalizada, this, &VentanaPrincipal::alTerminarPartida);
    connect(juego, &VentanaJuego::volverMenuSolicitado, this, &VentanaPrincipal::volverMenuDesdeJuego);

    pantallas->setCurrentWidget(juego);
}

void VentanaPrincipal::mostrarSeleccionNivel(){
    Usuario* u = sistema.obtenerUsuarioActivo();
    seleccion->actualizarBloqueos(u != nullptr ? u->obtenerNivel() : 1);

    pantallas->setCurrentWidget(seleccion);
}

void VentanaPrincipal::mostrarModo(){
    pantallas->setCurrentWidget(ventanaModo);
}

void VentanaPrincipal::mostrarCazaFortunas(){
    pantallas->setCurrentWidget(ventanaCazaFortunas);
}

void VentanaPrincipal::iniciarModoLibre(){
    iniciarNivel(0);
}


void VentanaPrincipal::alReintentar(){
    iniciarNivel(nivelActual);
}
void VentanaPrincipal::mostrarInstrucciones(){
    pantallas->setCurrentWidget(ventanaInstrucciones);
}


void VentanaPrincipal::alTerminarPartida(bool victoria){
    if (victoria) {
        int trofeoGanado = 0;

        Usuario* u = sistema.obtenerUsuarioActivo();
        if (u != nullptr) {
            if (nivelActual > 0) {
                u->sumarNivel(nivelActual);
            } else if (juego != nullptr && juego->tesoroRecogido() && u->sumarTrofeo()) {
                trofeoGanado = u->obtenerTrofeos();
            }
            sistema.guardarUsuariosEnArchivo();
        }


        ventanaVictoria->configurar(trofeoGanado, nivelActual == 0);
    }

    QTimer::singleShot(1500, this, [this, victoria]() {
        if (juego == nullptr || pantallas->currentWidget() != juego) {
            return;
        }
        juego->detenerTodo();
        if (victoria){
            cambiarMusica("qrc:/misioncompletada");
            pantallas->setCurrentWidget(ventanaVictoria );
        }else{
            cambiarMusica("qrc:/misionfallida");
            pantallas->setCurrentWidget( ventanaDerrota);
        }
          });
}

void VentanaPrincipal::alSiguienteNivel(){
    if (nivelActual == 0) {
        iniciarNivel(0);
    } else if (nivelActual < 3) {
        iniciarNivel(nivelActual + 1);
    } else {
        mostrarMenu();
    }
}
void VentanaPrincipal::mostrarTipoJuego(){
    pantallas->setCurrentWidget(ventanaTipoJuego);
}