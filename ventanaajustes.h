#ifndef VENTANAAJUSTES_H
#define VENTANAAJUSTES_H

#include <QWidget>
#include <QSoundEffect>

class Boton;
class QSlider;
class QLabel;
class SistemaUsuarios;

class VentanaAjustes : public QWidget{
    Q_OBJECT

public:
    explicit VentanaAjustes(SistemaUsuarios& sistema, QWidget* padre = nullptr);
    ~VentanaAjustes() override;

    void cargarValores();

signals:
    void volumenMusicaCambiado(int volumen);
    void volumenEfectosCambiado(int volumen);
    void volverSolicitado();




private:
    SistemaUsuarios& sistemaUsuarios;

    QSlider* sliderMusica = nullptr;
    QSlider* sliderEfectos = nullptr;
    QLabel* etiquetaMusica = nullptr;
    QLabel* etiquetaEfectos = nullptr;


    Boton* btnVolver = nullptr;

    void cambiarMusica(int volumen);
    void cambiarEfectos(int volumen);
    void volver();
};

#endif // VENTANAAJUSTES_H




