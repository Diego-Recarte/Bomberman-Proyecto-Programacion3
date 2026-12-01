#ifndef PANELTROFEOS_H
#define PANELTROFEOS_H

#include <QWidget>

class QFrame;
class QLabel;
class QPushButton;
class QPropertyAnimation;

class PanelTrofeos : public QWidget {
    Q_OBJECT
public:
    explicit PanelTrofeos(QWidget* padre = nullptr);
    void actualizar(int trofeosObtenidos);
    void ajustarAltura(int alto);

private slots:
    void alternar();

private:
    static const int ANCHO_CONTENIDO = 440;
    static const int ANCHO_PESTANA = 50;

    QFrame* contenido = nullptr;
    QPushButton* pestana = nullptr;
    QLabel* titulo = nullptr;
    QLabel* casillas[16];
    QPropertyAnimation* animacion = nullptr;
    bool abierto = false;
    QLabel* tarjetas[4];
};

#endif// PANELTROFEOS_H
