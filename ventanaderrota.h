#ifndef VENTANADERROTA_H
#define VENTANADERROTA_H

#include <QWidget>

class VentanaDerrota : public QWidget {
    Q_OBJECT
public:
    explicit VentanaDerrota(QWidget* padre = nullptr);

signals:
    void reintentarSolicitado();
    void salirSolicitado();

private:
    class QPushButton* btnReintentar;
    class QPushButton* btnSalir;
};

#endif// VENTANADERROTA_H
