#include "empleado.h"
#include "ui_empleado.h"
#include "productos.h"
#include "login.h"
#include "ventas.h"

#include <QMessageBox>
#include <QPushButton>

empleado::empleado(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::empleado)
{
    ui->setupUi(this);
}

empleado::~empleado()
{
    delete ui;
}

void empleado::on_btnProductos_clicked()
{
    Productos *ventana = new Productos();

    ventana->show();
}

void empleado::on_btnCerrarSesion_clicked()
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
        login *ventana = new login();

        ventana->show();

        this->close();
    }
}

void empleado::on_btnVentas_clicked()
{
    Ventas *ventana = new Ventas();

    ventana->show();
}