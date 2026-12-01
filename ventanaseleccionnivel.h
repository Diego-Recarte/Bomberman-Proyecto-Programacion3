
#ifndef VENTANASELECCIONNIVEL_H
#define VENTANASELECCIONNIVEL_H
#include <QWidget>


class Boton;

class VentanaSeleccionNivel : public QWidget {
    Q_OBJECT
public:
    explicit VentanaSeleccionNivel(QWidget* padre = nullptr);
    ~VentanaSeleccionNivel() override;
    void actualizarBloqueos(int nivelDesbloqueado);
signals:
    void nivelSolicitado(int nivel);
    void volverSolicitado();
private:
    Boton* btnNivel1;
    Boton* btnNivel2;
    Boton* btnNivel3;
    Boton* btnVolver;
};
#endif
