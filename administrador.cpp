#include "administrador.h"
#include "ui_administrador.h"
#include "productos.h"
#include <QMessageBox>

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



void Administrador::on_btnCerrarSesion_clicked()
{
    QMessageBox::StandardButton respuesta;

    respuesta = QMessageBox::question(
        this,
        "Cerrar sesión",
        "¿Desea cerrar la sesión actual?",
        QMessageBox::Yes | QMessageBox::No);

    if (respuesta == QMessageBox::Yes)
    {
        this->close();
    }
}