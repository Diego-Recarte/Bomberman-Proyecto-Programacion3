#include "gestoraudio.h"

GestorAudio::GestorAudio(QObject* padre): QObject(padre){
    reproductorMusica = new QMediaPlayer(this);
    salidaMusica = new QAudioOutput(this);

    reproductorMusica->setAudioOutput(salidaMusica);

    salidaMusica->setVolume(volumenMusica);

    efectoExplosion = new QSoundEffect(this);
    efectoExplosion->setSource(QUrl("qrc:/explosion.wav"));
    efectoExplosion->setVolume(volumenEfectos);

    efectoBoton = new QSoundEffect(this);
    efectoBoton->setSource(QUrl("qrc:/boton.wav"));
    efectoBoton->setVolume(volumenEfectos);

    emit audioListo();
}

GestorAudio::~GestorAudio(){
    detenerMusica();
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
    reproductorMusica->pause();
}

void GestorAudio::reanudarMusica(){
    reproductorMusica->play();
}

void GestorAudio::detenerMusica(){
    reproductorMusica->stop();
}

void GestorAudio::cambiarVolumenMusica(float volumen){
    if (reproductorMusica == nullptr) {
        return;
    }
    volumenMusica = volumen;

    if (salidaMusica != nullptr) {
        salidaMusica->setVolume(volumenMusica);
    }
}

void GestorAudio::cambiarVolumenEfectos(float volumen){
    if (reproductorMusica == nullptr) {
        return;
    }
    volumenEfectos = volumen;

    if (efectoExplosion != nullptr) {
        efectoExplosion->setVolume(volumenEfectos);
    }

    if (efectoBoton != nullptr) {
        efectoBoton->setVolume(volumenEfectos);
    }
}

void GestorAudio::reproducirEfecto(const QString& nombre){
    if (nombre == "explosion") {
        efectoExplosion->play();
    } else if (nombre == "boton") {
        efectoBoton->play();
    }
}

void GestorAudio::inicializar(){
    reproductorMusica = new QMediaPlayer(this);
    salidaMusica = new QAudioOutput(this);

    reproductorMusica->setAudioOutput(salidaMusica);
    salidaMusica->setVolume(volumenMusica);

    efectoExplosion = new QSoundEffect(this);
    efectoExplosion->setSource(QUrl("qrc:/explosion.wav"));
    efectoExplosion->setVolume(volumenEfectos);

    efectoBoton = new QSoundEffect(this);
    efectoBoton->setSource(QUrl("qrc:/boton.wav"));
    efectoBoton->setVolume(volumenEfectos);

    emit audioListo();
}