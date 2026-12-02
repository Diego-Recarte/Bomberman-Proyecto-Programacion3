
#ifndef VENTANASELECCIONNIVEL_H
#define VENTANASELECCIONNIVEL_H
#include <QWidget>
#include <QPushButton>
#include"boton.h"




class VentanaSeleccionNivel : public QWidget {
    Q_OBJECT
private:
    QPushButton* btnNivel1;
    QPushButton* btnNivel2;
    QPushButton* btnNivel3;
    Boton* btnVolver;

    inline static const QSize TAMANO_IMAGEN{300, 300};
    QPushButton* crearBotonNivel(const QString& recurso, const QString& tooltip);

public:
    explicit VentanaSeleccionNivel(QWidget* padre = nullptr);
    ~VentanaSeleccionNivel();
    void actualizarBloqueos(int nivelDesbloqueado);

signals:
    void nivelSolicitado(int nivel);
    void volverSolicitado();
};
#endif
