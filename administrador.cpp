#include "administrador.h"
#include "ui_administrador.h"
#include "usuarios.h"
#include "productos.h"
#include "login.h"
#include "ventas.h"

#include <QMessageBox>
#include <QPushButton>

Administrador::Administrador(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Administrador)
{
    ui->setupUi(this);

    ventanaProductos = new Productos();

    connect(ventanaProductos,
            &Productos::ventanaCerrada,
            this,
            &Administrador::show);

    ventanaUsuarios = new Usuarios();

    connect(ventanaUsuarios,
            &Usuarios::ventanaCerrada,
            this,
            &Administrador::show);
}

Administrador::~Administrador()
{
    delete ui;
}

void Administrador::on_btnProductos_clicked()
{
    this->hide();
    ventanaProductos->show();
}

void Administrador::on_btnClientes_clicked()
{
    this->hide();
    ventanaUsuarios->show();
}

void Administrador::on_btnCerrarSesion_clicked()
{
    QMessageBox mensaje(this);

    mensaje.setWindowTitle("Cerrar Sesión");
    mensaje.setText("¿Desea cerrar la sesión actual?");
    mensaje.setIcon(QMessageBox::Question);

    QPushButton *btnSi = mensaje.addButton("Sí", QMessageBox::YesRole);
    mensaje.addButton("No", QMessageBox::NoRole);

    mensaje.exec();

    if (mensaje.clickedButton() == btnSi)
    {
        login *Login = new login();
        Login->show();
        this->close();
    }
}

void Administrador::on_btnVentas_clicked()
{
    Ventas *ventana = new Ventas();

    ventana->show();
}