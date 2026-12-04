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
    void inicializar();
    void prepararEfectos();

    void sonarCaja();
    void sonarPonerBomba();
    void sonarExplosion();
    void sonarDano();
    void sonarCurar();
    void sonarEliminar();
    void sonarPortal();
    void sonarVelocidad();
    void sonarMasVida();
    void sonarMasBombas();
    void sonarEstrella();

    void reproducirEfecto(const QString& nombre);

    void reproducirMusica(const QString& ruta);
    void pausarMusica();
    void reanudarMusica();
    void detenerMusica();

    void cambiarVolumenMusica(float volumen);
    void cambiarVolumenEfectos(float volumen);

signals:
    void audioListo();

private:


    QMediaPlayer* reproductorMusica = nullptr;
    QAudioOutput* salidaMusica = nullptr;

    QSoundEffect* grupoPonerBomba[4] = {nullptr, nullptr, nullptr, nullptr};
    QSoundEffect* grupoExplosion[4] = {nullptr, nullptr, nullptr, nullptr};
    QSoundEffect* grupoDano[4] = {nullptr, nullptr, nullptr, nullptr};
    QSoundEffect* grupoEliminar[4] = {nullptr, nullptr, nullptr, nullptr};
    int indicePonerBomba = 0;
    int indiceExplosion = 0;
    int indiceDano = 0;
    int indiceEliminar = 0;

    QSoundEffect* efectoBoton = nullptr;
    QSoundEffect* efectoCura = nullptr;
    QSoundEffect* efectoPortal = nullptr;
    QSoundEffect* efectoCaja = nullptr;
    QSoundEffect* efectoMasVida = nullptr;
    QSoundEffect* efectoMasBombas = nullptr;
    QSoundEffect* efectoVelocidad = nullptr;
     QSoundEffect* efectoEstrella = nullptr;

    float volumenMusica = 0.7f;
    float volumenEfectos = 0.9f;

    QSoundEffect* crearEfecto(const QString& ruta);
    void crearGrupo(QSoundEffect** grupo, const QString& ruta);
    void reproducirGrupo(QSoundEffect** grupo, int& indice);
    void aplicarVolumenEfectos();
};

#endif