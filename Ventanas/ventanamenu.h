#ifndef VENTANAMENU_H
#define VENTANAMENU_H

#include <QWidget>
#include <QResizeEvent>
#include "paneltrofeos.h"

class Boton;
class SistemaUsuarios;
class QPushButton;

class VentanaMenu : public QWidget{
    Q_OBJECT

public:
    explicit VentanaMenu(SistemaUsuarios& sistema, QWidget* padre = nullptr );
    ~VentanaMenu() override;
    void actualizarTrofeos(int obtenidos);

signals:
    void jugarSolicitado();
    void instruccionesSolicitadas();
    void rankingSolicitado();
    void salirSolicitado();
    void sesionCerrada();
    void cuentaBorrada();
    void ajustesSolicitados();
protected:
    void resizeEvent(QResizeEvent* evento) override;

private:
    Boton* btnJugar = nullptr;
    Boton* btnInstrucciones = nullptr;
    Boton* btnRanking = nullptr;
    Boton* btnSalir = nullptr;
    QPushButton* btnAjustes = nullptr;

    SistemaUsuarios& sistemaUsuarios;

    Boton* btnCerrarSesion = nullptr;
    Boton* btnBorrarCuenta = nullptr;
    PanelTrofeos* panelTrofeos = nullptr;

    void borrarCuenta();

    void cerrarSesion();

};

#endif // VENTANAMENU_H

