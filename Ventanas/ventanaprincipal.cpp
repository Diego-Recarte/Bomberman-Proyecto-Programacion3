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
#include "Sockets/clientesockets.h"
#include "listausuarios.h"
#include "NodoUsuario.h"
#include "ventanaajustes.h"
#include <QMessageBox>
#include <QStringList>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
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

    sockets = new ClienteSockets(this);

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
    connect(menu, &VentanaMenu::sesionCerrada, this, [this]() {
        sockets->cerrarSesion();
        mostrarBienvenida();
    });
    connect(menu, &VentanaMenu::salirSolicitado, this, &QWidget::close);
    connect(menu, &VentanaMenu::cuentaBorrada, this, [this]() {
        sockets->eliminarCuentaActiva();
        mostrarBienvenida();
    });
    connect(menu, &VentanaMenu::jugarSolicitado, this, &VentanaPrincipal::mostrarModo);
    connect(menu, &VentanaMenu::rankingSolicitado, this, &VentanaPrincipal::mostrarRanking);
    connect(menu, &VentanaMenu::ajustesSolicitados, this, &VentanaPrincipal::mostrarAjustes);
    connect (menu, &VentanaMenu ::instruccionesSolicitadas, this, &VentanaPrincipal ::mostrarInstrucciones );
    connect(inicioSesion, &VentanaInicioSesion::accesoExitoso, this, &VentanaPrincipal::solicitarSesionCompartida);
    connect(registro, &VentanaRegistro::registroExitoso, this, &VentanaPrincipal::solicitarSesionCompartida);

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
    ventanaCooperativo = new VentanaCooperativo();

    pantallas->addWidget(ventanaVictoria);
    pantallas->addWidget(ventanaDerrota);
    pantallas->addWidget(ventanaModo);
    pantallas->addWidget(ventanaTipoJuego);
    pantallas->addWidget(ventanaCazaFortunas);
    pantallas->addWidget(ventanaCooperativo);

    connect(ventanaVictoria, &VentanaVictoria::siguienteNivelSolicitado, this, &VentanaPrincipal::alSiguienteNivel);
    connect(ventanaVictoria, &VentanaVictoria::volverMenuSolicitado, this, &VentanaPrincipal::mostrarMenu);

    connect(ventanaDerrota, &VentanaDerrota::reintentarSolicitado, this, &VentanaPrincipal::alReintentar);
    connect(ventanaDerrota, &VentanaDerrota::salirSolicitado, this, &VentanaPrincipal::mostrarMenu);

    connect(ventanaModo, &VentanaModoUnJugador::unJugadorSolicitado, this, &VentanaPrincipal::mostrarTipoJuego);
    connect(ventanaModo, &VentanaModoUnJugador::dosJugadoresSolicitado, this, [this, &sistema]() {
        Usuario* usuario = sistema.obtenerUsuarioActivo();
        ventanaCooperativo->establecerUsuario(usuario != nullptr ? QString::fromStdString(usuario->obtenerNombre()) : QString());
        sockets->listarSalas();
        pantallas->setCurrentWidget(ventanaCooperativo);
    });
    connect(ventanaModo, &VentanaModoUnJugador::volverSolicitado, this, &VentanaPrincipal::mostrarMenu);

    connect(ventanaTipoJuego, &VentanaTipoJuego::historiaSolicitada, this, &VentanaPrincipal::mostrarSeleccionNivel);
    connect(ventanaTipoJuego, &VentanaTipoJuego::cazaFortunasSolicitado, this, &VentanaPrincipal::mostrarCazaFortunas);
    connect(ventanaTipoJuego, &VentanaTipoJuego::volverSolicitado, this, &VentanaPrincipal::mostrarModo);

    connect(ventanaCazaFortunas, &VentanaCazaFortuna::jugarSolicitado, this, &VentanaPrincipal::iniciarModoLibre);
    connect(ventanaCazaFortunas, &VentanaCazaFortuna::salirSolicitado, this, &VentanaPrincipal::mostrarTipoJuego);


    connect (ventanaInstrucciones, &VentanaInstrucciones::salirSolicitado, this, &VentanaPrincipal::mostrarMenu);
    connect(ventanaCooperativo, &VentanaCooperativo::listarSalasSolicitado, sockets, &ClienteSockets::listarSalas);
    connect(ventanaCooperativo, &VentanaCooperativo::crearSalaSolicitado, sockets, &ClienteSockets::crearSala);
    connect(ventanaCooperativo, &VentanaCooperativo::unirseSalaSolicitado, sockets, &ClienteSockets::unirseASala);
    connect(ventanaCooperativo, &VentanaCooperativo::salirSalaSolicitado, sockets, &ClienteSockets::salirDeSala);
    connect(ventanaCooperativo, &VentanaCooperativo::iniciarSalaSolicitado, sockets, &ClienteSockets::iniciarSala);
    connect(ventanaCooperativo, &VentanaCooperativo::volverSolicitado, this, [this]() {
        sockets->salirDeSala();
        mostrarModo();
    });
    connect(sockets, &ClienteSockets::eventoSalaRecibido, ventanaCooperativo, &VentanaCooperativo::procesarEventoSala);
    connect(sockets, &ClienteSockets::eventoCooperativoRecibido, this, [this](const QString& evento) {
        if (juego != nullptr && partidaCooperativa) juego->procesarEventoCooperativo(evento);
    });
    connect(ventanaCooperativo, &VentanaCooperativo::partidaSolicitada, this, [this, &sistema](const QJsonObject& sala) {
        const QJsonArray jugadoresJson = sala.value(QStringLiteral("jugadores")).toArray();
        QStringList jugadores;
        for (const QJsonValue& jugador : jugadoresJson) jugadores.append(jugador.toString());
        Usuario* usuario = sistema.obtenerUsuarioActivo();
        const QString usuarioLocal = usuario != nullptr ? QString::fromStdString(usuario->obtenerNombre()) : QString();
        const auto semilla = static_cast<quint32>(sala.value(QStringLiteral("semilla")).toVariant().toULongLong());
        NivelConfiguracion cfg = Nivel::crearCooperativo(jugadores.size(), semilla);
        if (usuario != nullptr) cfg.trofeosJugador = usuario->obtenerTrofeos();
        if (juego != nullptr) {
            pantallas->removeWidget(juego);
            juego->deleteLater();
            juego = nullptr;
        }
        nivelActual = -1;
        partidaCooperativa = true;
        juego = new VentanaJuego(cfg);
        juego->configurarCooperativo(jugadores, usuarioLocal);
        pantallas->addWidget(juego);
        cambiarMusica(cfg.musica);
        connect(juego, &VentanaJuego::ajustesSolicitados, this, &VentanaPrincipal::mostrarAjustesDesdeJuego);
        connect(juego, &VentanaJuego::solicitudEfecto, this, &VentanaPrincipal::reproducirEfecto);
        connect(juego, &VentanaJuego::partidaFinalizada, this, &VentanaPrincipal::alTerminarPartida);
        connect(juego, &VentanaJuego::volverMenuSolicitado, this, &VentanaPrincipal::volverMenuDesdeJuego);
        connect(juego, &VentanaJuego::eventoCooperativoSolicitado, sockets, &ClienteSockets::publicarEventoCooperativo);
        pantallas->setCurrentWidget(juego);
    });
    connect(sockets, &ClienteSockets::inicioSesionRespondido, this, &VentanaPrincipal::procesarRespuestaSesion);
    connect(sockets, &ClienteSockets::rankingRecibido, ranking, &VentanaRanking::actualizarRankingRemoto);
    connect(sockets, &ClienteSockets::conexionCambiada, this, [this, &sistema](bool conectado, const QString&) {
        if (conectado) {
            publicarRankingLocal();
            sockets->solicitarRanking();
        } else if (sistema.obtenerUsuarioActivo() != nullptr) {
            if (juego != nullptr) {
                juego->detenerTodo();
                pantallas->removeWidget(juego);
                juego->deleteLater();
                juego = nullptr;
            }
            sistema.cerrarSesion();
            QMessageBox::warning(this, "Conexión perdida", "Se cerró la sesión porque el servidor de sesiones dejó de estar disponible.");
            mostrarBienvenida();
        }
    });
    sockets->iniciar();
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
    if (partidaCooperativa) {
        sockets->salirDeSala();
        partidaCooperativa = false;
    }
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
    if (partidaCooperativa) {
        sockets->salirDeSala();
        partidaCooperativa = false;
    }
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

void VentanaPrincipal::solicitarSesionCompartida()
{
    Usuario* usuario = sistema.obtenerUsuarioActivo();
    if (usuario == nullptr) {
        QMessageBox::warning(this, "Inicio de sesión", "No se encontró la cuenta activa.");
        return;
    }
    sockets->solicitarInicioSesion(QString::fromStdString(usuario->obtenerNombre()));
}

void VentanaPrincipal::procesarRespuestaSesion(bool aceptado, const QString& mensaje)
{
    if (!aceptado) {
        sistema.cerrarSesion();
        QMessageBox::warning(this, "Sesión no disponible", mensaje);
        return;
    }
    publicarRankingLocal();
    mostrarMenu();
}

void VentanaPrincipal::publicarRankingLocal()
{
    QJsonArray jugadores;
    ListaUsuarios& lista = sistema.obtenerLista();
    for (int indice = 0; indice < lista.obtenerCantidad(); ++indice) {
        NodoUsuario* nodo = lista.obtenerPorIndice(indice);
        if (nodo == nullptr) {
            continue;
        }
        jugadores.append(QJsonObject{
            {QStringLiteral("nombre"), QString::fromStdString(nodo->usuario.obtenerNombre())},
            {QStringLiteral("nivel"), nodo->usuario.obtenerNivel()},
            {QStringLiteral("trofeos"), nodo->usuario.obtenerTrofeos()}
        });
    }
    sockets->actualizarRanking(QString::fromUtf8(QJsonDocument(jugadores).toJson(QJsonDocument::Compact)));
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
    sockets->solicitarRanking();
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

            if (juego != nullptr) {
                u->sumarEstrellas(juego->obtenerEstrellas());
            }

            sistema.guardarUsuariosEnArchivo();
            publicarRankingLocal();
        }

        int estrellas = juego != nullptr ? juego->obtenerEstrellas() : 0;
        ventanaVictoria->configurar(trofeoGanado, nivelActual == 0, estrellas);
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
