#include "ventanainiciosesion.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QMessageBox>
#include "sistemausuarios.h"

VentanaInicioSesion::VentanaInicioSesion(SistemaUsuarios& sistema,QWidget* padre): QWidget(padre), sistemaUsuarios(sistema){
    setObjectName("pantallaInicioSesion");

    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet("QWidget#pantallaInicioSesion { border-image: url(:/fondoinicial) 0 0 0 0 stretch stretch; }");


    QVBoxLayout* principal = new QVBoxLayout(this);

    QWidget* panel = new QWidget(this);
    panel->setObjectName("panelAcceso");
    panel->setFixedWidth(380);

    QVBoxLayout* formulario = new QVBoxLayout(panel);
    formulario->setContentsMargins(25, 25, 25, 25);
    formulario->setSpacing(30);

   /* QLabel* titulo = new QLabel("Iniciar sesión", panel);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet("color: black; font-size: 24px;");
*/
    campoNombre = new QLineEdit(panel);
    campoNombre->setPlaceholderText("Nombre de usuario");

    campoContrasena = new QLineEdit(panel);
    campoContrasena->setPlaceholderText("Contraseña");
    campoContrasena->setEchoMode(QLineEdit::Password);

    QPushButton* btnEntrar = new QPushButton("Entrar", panel);
    QPushButton* btnVolver = new QPushButton("Volver", panel);

   // formulario->addWidget(titulo);
    formulario->addWidget(campoNombre);
    formulario->addWidget(campoContrasena);
    formulario->addWidget(btnEntrar);
    formulario->addWidget(btnVolver);

    principal->addStretch();
    principal->addWidget(panel, 0, Qt::AlignHCenter);
    principal->addStretch();

    connect( btnEntrar,&QPushButton::clicked,this,&VentanaInicioSesion::solicitarAcceso);

    connect( btnVolver,&QPushButton::clicked,this,[this]() { limpiarCampos();emit volverSolicitado();});
}

void VentanaInicioSesion::solicitarAcceso()
{
    const QString nombre = campoNombre->text().trimmed();
    const QString contrasena = campoContrasena->text();

    if (nombre.isEmpty() || contrasena.isEmpty()) {
        QMessageBox::warning(this,"Datos incompletos","Escribe tu nombre y tu contraseña.");
        return;
    }

    std::string error;

    const bool valido = sistemaUsuarios.iniciarSesion(nombre.toStdString(),contrasena.toStdString(),error);

    if (!valido) {
        QMessageBox::warning(this,"Inicio de sesión",QString::fromStdString(error));
        return;
    }

    limpiarCampos();
    emit accesoExitoso();
}

void VentanaInicioSesion::limpiarCampos()
{
    campoNombre->clear();
    campoContrasena->clear();
    campoNombre->setFocus();
}