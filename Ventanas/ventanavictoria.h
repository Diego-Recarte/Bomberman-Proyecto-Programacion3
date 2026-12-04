#ifndef VENTANAVICTORIA_H
#define VENTANAVICTORIA_H

#include <QWidget>

class QLabel;
class QPushButton;
#include "trofeos.h"
class VentanaVictoria : public QWidget {
    Q_OBJECT
public:
    explicit VentanaVictoria(QWidget* padre = nullptr);
    void configurar(int numeroTrofeo, bool modoLibre, int estrellasObtenidas = 0);

signals:
    void siguienteNivelSolicitado();
    void volverMenuSolicitado();

private:
     QPushButton* btnSiguiente;
     QPushButton* btnMenu;
     QLabel* imagenTrofeo;
     QLabel* textoTrofeo;
     QLabel* textoEstrellas = nullptr;
     QLabel* iconoEstrella =nullptr;
     int estrellasObtenidas = 0;
};

#endif// VENTANAVICTORIA_H
