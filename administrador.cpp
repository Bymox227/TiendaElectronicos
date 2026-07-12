#include "administrador.h"
#include "ui_administrador.h"
#include "productos.h"

Administrador::Administrador(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Administrador)
{
    ui->setupUi(this);
}

Administrador::~Administrador()
{
    delete ui;
}

void Administrador::on_btnProductos_clicked()
{
    Productos *ventanaProductos = new Productos();

    ventanaProductos->show();

    this->close();
}
