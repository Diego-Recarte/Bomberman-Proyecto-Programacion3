#include "gestoraudio.h"
#include <QUrl>
#include <QMetaObject>



GestorAudio::GestorAudio(QObject* padre): QObject(padre){
}

GestorAudio::~GestorAudio(){
    if (reproductorMusica != nullptr) {
        reproductorMusica->stop();
    }
}

void GestorAudio::inicializar(){
    reproductorMusica = new QMediaPlayer(this);
    salidaMusica = new QAudioOutput(this);
    reproductorMusica->setAudioOutput(salidaMusica);
    salidaMusica->setVolume(volumenMusica);

    prepararEfectos();
    emit audioListo();
}

QSoundEffect* GestorAudio::crearEfecto(const QString& ruta){
    QSoundEffect* efecto = new QSoundEffect(this);
    efecto->setSource(QUrl(ruta));
    efecto->setVolume(volumenEfectos);

    return efecto;
}

void GestorAudio::crearGrupo(QSoundEffect** grupo, const QString& ruta){
    for (int i = 0; i < 4; ++i) {
        grupo[i] = crearEfecto(ruta);
    }
}

void GestorAudio::reproducirGrupo(QSoundEffect** grupo, int& indice){
    if (grupo[indice] == nullptr) {
        return;
    }
    grupo[indice]->play();
    indice = (indice + 1) % 4;
}

void GestorAudio::prepararEfectos(){
    crearGrupo(grupoPonerBomba, "qrc:/sonidobomba");
    crearGrupo(grupoExplosion, "qrc:/sonidoexplosion");
    crearGrupo(grupoDano, "qrc:/sonidodano");
    crearGrupo(grupoEliminar, "qrc:/sonidoeliminar");


    efectoCura = crearEfecto("qrc:/sonidocura");
    efectoPortal = crearEfecto("qrc:/sonidoportal");
    efectoCaja = crearEfecto("qrc:/sonidocaja");

    efectoMasVida = crearEfecto("qrc:/sonidomasvidas");
     efectoMasBombas =  crearEfecto("qrc:/sonidomasbombas");
     efectoVelocidad = crearEfecto("qrc:/sonidomasvelocidad");
     efectoEstrella= crearEfecto("qrc:/musicaestrella");

}

void GestorAudio::sonarPonerBomba(){
    reproducirGrupo(grupoPonerBomba, indicePonerBomba);
}

void GestorAudio::sonarExplosion(){
    reproducirGrupo(grupoExplosion, indiceExplosion);
}

void GestorAudio::sonarDano(){

    reproducirGrupo(grupoDano, indiceDano);
}

void GestorAudio::sonarEliminar(){
    reproducirGrupo(grupoEliminar, indiceEliminar);
}

void GestorAudio::sonarCurar(){
    if (efectoCura != nullptr) {
        efectoCura->play();
    }
}

void GestorAudio::sonarPortal(){
    if (efectoPortal != nullptr) {
        efectoPortal->play();
    }
}


void GestorAudio::sonarEstrella(){
    if (efectoEstrella != nullptr) {
        efectoEstrella->play();
    }
}

void GestorAudio::sonarCaja(){
    if (efectoCaja != nullptr) {
        efectoCaja->play();
    }
}

void GestorAudio::sonarVelocidad(){
    if (efectoVelocidad != nullptr) {
        efectoVelocidad->play();
    }
}
void GestorAudio::sonarMasVida(){
    if (efectoMasVida != nullptr) {
        efectoMasVida->play();
    }
}
void GestorAudio::sonarMasBombas(){
    if (efectoMasBombas != nullptr) {
        efectoMasBombas->play();
    }
}


void GestorAudio::reproducirEfecto(const QString& nombre){
    QMetaObject::invokeMethod(this, nombre.toUtf8().constData());
}

void GestorAudio::reproducirMusica(const QString& ruta){
    if (reproductorMusica == nullptr) {
        return;
    }
    reproductorMusica->setSource(QUrl(ruta));
    reproductorMusica->setLoops(QMediaPlayer::Infinite);
    reproductorMusica->play();
}

void GestorAudio::pausarMusica(){
    if (reproductorMusica != nullptr) {
        reproductorMusica->pause();
    }
}

void GestorAudio::reanudarMusica(){
    if (reproductorMusica != nullptr) {
        reproductorMusica->play();
    }
}

void GestorAudio::detenerMusica(){
    if (reproductorMusica != nullptr) {
        reproductorMusica->stop();
    }
}

void GestorAudio::cambiarVolumenMusica(float volumen){
    volumenMusica = volumen;
    if (salidaMusica != nullptr) {
        salidaMusica->setVolume(volumenMusica);
    }
}

void GestorAudio::aplicarVolumenEfectos(){
    for (int i = 0; i < 4; ++i) {
        if (grupoPonerBomba[i] != nullptr){
            grupoPonerBomba[i]->setVolume(volumenEfectos);
        }
        if (grupoExplosion[i] != nullptr){
            grupoExplosion[i]->setVolume(volumenEfectos);
        }
        if (grupoDano[i] != nullptr){
                grupoDano[i]->setVolume(volumenEfectos);
        }
        if (grupoEliminar[i] != nullptr){
            grupoEliminar[i]->setVolume(volumenEfectos);
        }
    }

<<<<<<< HEAD
    QSoundEffect* simples[6] = {efectoCura,efectoPortal,efectoCaja,efectoMasVida,efectoMasBombas,efectoVelocidad};

    for (int i = 0; i < 6; ++i) {
=======
    QSoundEffect* simples[8] = {efectoBoton,efectoCura,efectoPortal,efectoCaja,efectoMasVida,efectoMasBombas,efectoVelocidad, efectoEstrella};

    for (int i = 0; i < 8; ++i) {
>>>>>>> 1355c984716e3cbcb9a36611bbf8c0ab05be7790
        if (simples[i] != nullptr) {
            simples[i]->setVolume(volumenEfectos);
        }
    }
}

void GestorAudio::cambiarVolumenEfectos(float volumen){
    volumenEfectos = volumen;
    aplicarVolumenEfectos();
}