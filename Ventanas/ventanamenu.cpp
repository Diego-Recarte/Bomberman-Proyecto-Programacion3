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
    QVBoxLayout* grid = new QVBoxLayout();

    btnJugar = new Boton(this, "Jugar", 250, 70, "rgba(0, 0, 0, 130)");
    btnRanking = new Boton(this, "Ranking", 250, 70, "rgba(0, 0, 0, 130)");
    btnSalir = new Boton(this, "Salir", 250, 70, "rgba(0, 0, 0, 130)");

    btnInstrucciones = new QPushButton(this);
    btnInstrucciones->setIcon(QIcon(":/iconoinstrucciones"));
    btnInstrucciones->setIconSize(QSize(44, 44));
    btnInstrucciones->setFixedSize(60, 60);
    btnInstrucciones->setCursor(Qt::PointingHandCursor);
    btnInstrucciones->setToolTip("Instrucciones");
    btnInstrucciones->setStyleSheet(
        "QPushButton { background-color: #2980b9; border: 3px solid white; border-radius: 30px; }"
        "QPushButton:hover { background-color: #3498db; }"
        "QPushButton:pressed { background-color: #1f6391; }");

    QHBoxLayout* filaSalir = new QHBoxLayout();
    filaSalir->addStretch();
    filaSalir->addSpacing(70);
    filaSalir->addWidget(btnSalir->obtenerBoton());
    filaSalir->addSpacing(10);
    filaSalir->addWidget(btnInstrucciones);
    filaSalir->addStretch();

    grid->addStretch(2);
    grid->addWidget(btnJugar->obtenerBoton(), 0, Qt::AlignHCenter);
    grid->addWidget(btnRanking->obtenerBoton(), 0, Qt::AlignHCenter);
    grid->addLayout(filaSalir);
    grid->addStretch(4);

    principal->addWidget(placeholder, 1);
    principal->addLayout(grid);
    panelCuenta = new PanelCuenta(this);
    connect(panelCuenta, &PanelCuenta::cerrarSesionSolicitado, this, &VentanaMenu::cerrarSesion);
    connect(panelCuenta, &PanelCuenta::borrarCuentaSolicitado, this, &VentanaMenu::borrarCuenta);
    panelCuenta->ajustarGeometria(width(), height());




    connect(btnAjustes, &QPushButton::clicked, this, &VentanaMenu::ajustesSolicitados);

    connect(btnJugar->obtenerBoton(),&QPushButton::clicked,this,&VentanaMenu::jugarSolicitado);

    connect(btnInstrucciones,&QPushButton::clicked,this,&VentanaMenu::instruccionesSolicitadas);

    connect(btnRanking->obtenerBoton(),&QPushButton::clicked,this,&VentanaMenu::rankingSolicitado);

    connect(btnSalir->obtenerBoton(),&QPushButton::clicked,this,&VentanaMenu::salirSolicitado);
     panelTrofeos = new PanelTrofeos(this);
    panelTrofeos->ajustarAltura(height());
    panelTrofeos->raise();
    btnAjustes->raise();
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

    delete btnRanking;
    delete btnSalir;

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
    if (panelCuenta != nullptr) {
        panelCuenta->ajustarGeometria(width(), height());
    }
    if (btnAjustes != nullptr) {
        btnAjustes->raise();
    }
}

void VentanaMenu::actualizarTrofeos(int obtenidos){
    if (panelTrofeos != nullptr) {
        panelTrofeos->actualizar(obtenidos);
    }
}