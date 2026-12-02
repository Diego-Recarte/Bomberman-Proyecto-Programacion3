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
    void configurar(int numeroTrofeo, bool modoLibre);

signals:
    void siguienteNivelSolicitado();
    void volverMenuSolicitado();

private:
     QPushButton* btnSiguiente;
     QPushButton* btnMenu;
     QLabel* imagenTrofeo;
     QLabel* textoTrofeo;
};

#endif// VENTANAVICTORIA_H
