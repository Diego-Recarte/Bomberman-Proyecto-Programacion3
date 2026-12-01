#include <QApplication>
#include <QWidget>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>

#include "Boton.h"
#include "Ventanas/ventanajuego.h"
#include <QApplication>

#include <cstdlib>
#include "Ventanas/ventanaprincipal.h"
#include "Ventanas/ventanaprincipal.h"
#include "sistemausuarios.h"

int main(int argc, char *argv[])
{

    QApplication app(argc, argv);

    srand(time(0));
    SistemaUsuarios sistemaUsuarios;
    sistemaUsuarios.cargarUsuariosDesdeArchivo();

    VentanaPrincipal ventana(sistemaUsuarios);
    ventana.showMaximized();

    sistemaUsuarios.guardarUsuariosEnArchivo();


    return app.exec();
}

