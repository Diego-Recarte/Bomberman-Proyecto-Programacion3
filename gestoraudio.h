
#ifndef GESTORAUDIO_H
#define GESTORAUDIO_H

#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QSoundEffect>

class GestorAudio : public QObject{
    Q_OBJECT

public:
    explicit GestorAudio(QObject* padre = nullptr);
    ~GestorAudio() override;

public slots:
    void reproducirMusica(const QString& ruta);
    void pausarMusica();
    void reanudarMusica();
    void detenerMusica();

    void cambiarVolumenMusica(float volumen);
    void cambiarVolumenEfectos(float volumen);

    void reproducirEfecto(const QString& nombre);

    void inicializar();

signals:
    void audioListo();

private:
    QMediaPlayer* reproductorMusica = nullptr;
    QAudioOutput* salidaMusica = nullptr;

    QSoundEffect* efectoExplosion = nullptr;
    QSoundEffect* efectoBoton = nullptr;

    float volumenMusica = 0.7;
    float volumenEfectos = 0.9;
};

#endif