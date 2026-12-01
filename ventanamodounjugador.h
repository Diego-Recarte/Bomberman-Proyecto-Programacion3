#ifndef VENTANAMODOUNJUGADOR_H
#define  VENTANAMODOUNJUGADOR_H

#include <QWidget>

class VentanaModoUnJugador : public QWidget {
    Q_OBJECT
public:
    explicit VentanaModoUnJugador(QWidget* padre = nullptr);

signals:
    void unJugadorSolicitado();
    void dosJugadoresSolicitado();
    void volverSolicitado();

private:
    class QPushButton* btnUnJugador;
    class QPushButton* btnDosJugadores;
    class QPushButton* btnVolver;
};

#endif // VENTANAMODOUNJUGADOR_H
