#ifndef VENTANATIPOJUEGO_H
#define VENTANATIPOJUEGO_H

#include <QWidget>

class QPushButton;

class VentanaTipoJuego : public QWidget {
    Q_OBJECT
public:
    explicit VentanaTipoJuego(QWidget* padre = nullptr);

signals:
    void historiaSolicitada();
    void cazaFortunasSolicitado();
    void volverSolicitado();

private:
    QPushButton* btnHistoria;
    QPushButton* btnCazaFortunas;
    QPushButton* btnVolver;
};

#endif // VENTANATIPOJUEGO_H
