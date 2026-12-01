#include "ventanamenu.h"

#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>

#include "boton.h"
#include <QHBoxLayout>
#include "sistemausuarios.h"
#include <QMessageBox>



VentanaMenu::VentanaMenu(SistemaUsuarios& sistema,QWidget* padre): QWidget(padre),sistemaUsuarios(sistema){

    setObjectName("menuPrincipal");
    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet("QWidget#menuPrincipal { border-image: url(:/fondomenu) 0 0 0 0 stretch stretch; }");
    QVBoxLayout* principal = new QVBoxLayout(this);

    QLabel* placeholder = new QLabel(" ", this);
    placeholder->setAlignment(Qt::AlignCenter);
    QHBoxLayout* barraSuperior = new QHBoxLayout();
    barraSuperior->addStretch();

    btnAjustes = new QPushButton(this);
    btnAjustes->setIcon(QIcon(":/altavoz"));
    btnAjustes->setIconSize(QSize(60, 60));
    btnAjustes->setFixedSize(70, 70);
    btnAjustes->setCursor(Qt::PointingHandCursor);
    btnAjustes->setToolTip("Ajustes de audio");
    btnAjustes->setFlat(true);
    btnAjustes->setStyleSheet(
        "QPushButton {"
        "   background-color: transparent;"
        "   border: none;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(255, 255, 255, 40);"
        "   border-radius: 35px;"
        "}"
        "QPushButton:pressed {"
        "   background-color: rgba(255, 255, 255, 80);"
        "   border-radius: 35px;"
        "}"
    );


    barraSuperior->addWidget(btnAjustes);
    principal->addLayout(barraSuperior);

    QGridLayout* grid = new QGridLayout();

    btnJugar = new Boton( this, "Jugar", 250, 70, "#27ae60");

    btnInstrucciones = new Boton(this, "Instrucciones", 250, 70, "#2980b9");

    btnRanking = new Boton(this, "Ranking", 250, 70, "#8e44ad");

    btnSalir = new Boton(this, "Salir", 250, 70, "#c0392b");

    btnCerrarSesion = new Boton( this, "Cerrar sesión", 250, 70, "#e67e22");

    btnBorrarCuenta = new Boton(this,"Borrar cuenta",250,70,"#922b21");


    grid->addWidget(btnJugar->obtenerBoton(), 0, 0);
    grid->addWidget(btnInstrucciones->obtenerBoton(), 0, 1);
    grid->addWidget(btnRanking->obtenerBoton(), 1, 0);
    grid->addWidget(btnSalir->obtenerBoton(), 1, 1);
    grid->addWidget(btnCerrarSesion->obtenerBoton(), 2, 0);
    grid->addWidget(btnBorrarCuenta->obtenerBoton(), 2, 1);

    principal->addWidget(placeholder, 1);
    principal->addLayout(grid);

    connect(btnAjustes, &QPushButton::clicked, this, &VentanaMenu::ajustesSolicitados);

    connect(btnBorrarCuenta->obtenerBoton(),&QPushButton::clicked,this,&VentanaMenu::borrarCuenta);

    connect(btnJugar->obtenerBoton(),&QPushButton::clicked,this,&VentanaMenu::jugarSolicitado);

    connect(btnInstrucciones->obtenerBoton(),&QPushButton::clicked,this,&VentanaMenu::instruccionesSolicitadas);

    connect(btnRanking->obtenerBoton(),&QPushButton::clicked,this,&VentanaMenu::rankingSolicitado);

    connect(btnSalir->obtenerBoton(),&QPushButton::clicked,this,&VentanaMenu::salirSolicitado);
    connect(btnCerrarSesion->obtenerBoton(),&QPushButton::clicked,this,&VentanaMenu::cerrarSesion);
    panelTrofeos = new PanelTrofeos(this);
    panelTrofeos->ajustarAltura(height());
    panelTrofeos->raise();
}
void VentanaMenu::borrarCuenta(){
    const auto respuesta = QMessageBox::question(this,"Borrar cuenta","¿Quieres borrar tu cuenta?\n""Se eliminarán sus datos de la lista de usuarios.",QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

    if (respuesta != QMessageBox::Yes) {
        return;
    }

    if (!sistemaUsuarios.borrarCuentaActiva()) {
        QMessageBox::warning( this, "Borrar cuenta", "No se pudo borrar la cuenta activa." );
        return;
    }

    QMessageBox::information( this, "Cuenta borrada", "La cuenta se eliminó correctamente." );
    sistemaUsuarios.guardarUsuariosEnArchivo();

    emit cuentaBorrada();
}

VentanaMenu::~VentanaMenu(){
    delete btnJugar;
    delete btnInstrucciones;
    delete btnRanking;
    delete btnSalir;
    delete btnCerrarSesion;
    delete btnBorrarCuenta;

}
void VentanaMenu::cerrarSesion(){
    sistemaUsuarios.cerrarSesion();
    sistemaUsuarios.guardarUsuariosEnArchivo();

    emit sesionCerrada();
}


void VentanaMenu::resizeEvent(QResizeEvent* evento){
    QWidget::resizeEvent(evento);
    if (panelTrofeos != nullptr) {
        panelTrofeos->ajustarAltura(height());
    }
}

void VentanaMenu::actualizarTrofeos(int obtenidos){
    if (panelTrofeos != nullptr) {
        panelTrofeos->actualizar(obtenidos);
    }
}