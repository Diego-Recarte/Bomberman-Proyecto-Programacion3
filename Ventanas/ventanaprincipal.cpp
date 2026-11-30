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

#include <iostream>


VentanaPrincipal::VentanaPrincipal( SistemaUsuarios& sistema, QWidget* padre): QWidget(padre), sistema(sistema){

    setWindowTitle("Bomberman");

    pantallas = new QStackedWidget(this);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(pantallas);

    hiloAudio = new QThread(this);

    gestorAudio = new GestorAudio();
    gestorAudio->moveToThread(hiloAudio);

    connect(hiloAudio,&QThread::finished,gestorAudio,&QObject::deleteLater);

    connect(hiloAudio, &QThread::started, gestorAudio, &GestorAudio::inicializar);
    connect(hiloAudio, &QThread::finished, gestorAudio, &QObject::deleteLater);

    hiloAudio->start();



    bienvenida = new VentanaBienvenida();
    pantallas->addWidget(bienvenida);

    connect(bienvenida,&VentanaBienvenida::salirSolicitado,this,&QWidget::close);


    inicioSesion = new VentanaInicioSesion(sistema);
    pantallas->addWidget(inicioSesion);
    connect( bienvenida, &VentanaBienvenida::inicioSesionSolicitado, this, &VentanaPrincipal::mostrarInicioSesion );
    connect(inicioSesion,&VentanaInicioSesion::volverSolicitado,this,&VentanaPrincipal::mostrarBienvenida);

    registro = new VentanaRegistro(sistema);
    pantallas->addWidget(registro);

    connect(bienvenida,&VentanaBienvenida::registroSolicitado,this,&VentanaPrincipal::mostrarRegistro);

    connect(registro,&VentanaRegistro::volverSolicitado,this,&VentanaPrincipal::mostrarBienvenida);


    menu = new VentanaMenu(sistema);
    pantallas->addWidget(menu);

    connect( menu, &VentanaMenu::sesionCerrada, this, &VentanaPrincipal::mostrarBienvenida );
    connect(menu,&VentanaMenu::jugarSolicitado,this,&VentanaPrincipal::mostrarJuego);

    connect(menu,&VentanaMenu::salirSolicitado,this,&QWidget::close);

    connect(inicioSesion,&VentanaInicioSesion::accesoExitoso,this,&VentanaPrincipal::mostrarMenu);

    connect(registro,&VentanaRegistro::registroExitoso,this,&VentanaPrincipal::mostrarMenu);
    connect(menu,&VentanaMenu::cuentaBorrada,this,&VentanaPrincipal::mostrarBienvenida);


    ranking = new VentanaRanking(sistema);
    pantallas->addWidget(ranking);

    connect( menu, &VentanaMenu::rankingSolicitado, this, &VentanaPrincipal::mostrarRanking );

    connect( ranking, &VentanaRanking::volverSolicitado, this, &VentanaPrincipal::mostrarMenu );
    ajustes = new VentanaAjustes(sistema);
    pantallas->addWidget(ajustes);

    connect(menu,&VentanaMenu::ajustesSolicitados,this,&VentanaPrincipal::mostrarAjustes);



    connect(ajustes,&VentanaAjustes::volverSolicitado,this,&VentanaPrincipal::volverDeAjustes);


    connect(ajustes,&VentanaAjustes::volumenMusicaCambiado,gestorAudio,[gestor = gestorAudio](int volumen){
        gestor->cambiarVolumenMusica(volumen / 100.0);
    });

    connect(ajustes,&VentanaAjustes::volumenEfectosCambiado,gestorAudio,[gestor = gestorAudio](int volumen){
        gestor->cambiarVolumenEfectos(volumen / 100.0);
    });


    connect(menu, &VentanaMenu::jugarSolicitado, this, [this]() { reproducirEfecto("boton"); });
    connect(menu, &VentanaMenu::rankingSolicitado, this, [this]() { reproducirEfecto("boton"); });
    connect(menu, &VentanaMenu::ajustesSolicitados, this, [this]() { reproducirEfecto("boton"); });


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
    pantallas->setCurrentWidget(menu);

}

void VentanaPrincipal::mostrarJuego()
{
    cambiarMusica("qrc:/musicanivel1");


    if (juego == nullptr) {
        juego = new VentanaJuego();
        pantallas->addWidget(juego);

        connect(juego,&VentanaJuego::ajustesSolicitados,this,&VentanaPrincipal::mostrarAjustesDesdeJuego);
        connect(juego, &VentanaJuego::solicitudEfecto, this, &VentanaPrincipal::reproducirEfecto);
        connect(juego, &VentanaJuego::volverMenuSolicitado,
                this, &VentanaPrincipal::volverMenuDesdeJuego);

    }
    pantallas->setCurrentWidget(juego);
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
