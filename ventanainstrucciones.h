#ifndef VENTANAINSTRUCCIONES_H
#define VENTANAINSTRUCCIONES_H
#include <QWidget>

class VentanaInstrucciones: public QWidget{
    Q_OBJECT
public:
explicit VentanaInstrucciones(QWidget* padre = nullptr);

signals:
void InstruccionesSolicitado();
void salirSolicitado();

private:
class QPushButton* btnSalir;
};

#endif // VENTANAINSTRUCCIONES_H




