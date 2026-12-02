#ifndef PANELCUENTA_H
#define PANELCUENTA_H

#include <QWidget>

class QFrame;
class QPushButton;
class QPropertyAnimation;

class PanelCuenta : public QWidget{
    Q_OBJECT
public:
    explicit PanelCuenta(QWidget* padre = nullptr);
    void ajustarGeometria(int anchoPadre, int altoPadre);

signals:
    void cerrarSesionSolicitado();
    void borrarCuentaSolicitado();

private slots:
    void alternar();

private:
    static const int ANCHO_CONTENIDO = 280;
    static const int ANCHO_PESTANA = 50;

    QFrame* contenido = nullptr;
    QPushButton* pestana = nullptr;
    QPushButton* btnCerrarSesion = nullptr;
    QPushButton* btnBorrarCuenta = nullptr;
    QPropertyAnimation* animacion = nullptr;
    bool abierto = false;
    int anchoPadre = 0;
};

#endif// PANELCUENTA_H
