#ifndef VENTANACAZAFORTUNA_H
#define VENTANACAZAFORTUNA_H

#include <QWidget>

class VentanaCazaFortuna : public QWidget {
    Q_OBJECT
public:
    explicit VentanaCazaFortuna(QWidget* padre = nullptr);

signals:
    void jugarSolicitado();
    void salirSolicitado();

private:
    class QPushButton* btnJugar;
    class QPushButton* btnSalir;
};

#endif// VENTANACAZAFORTUNA_H
