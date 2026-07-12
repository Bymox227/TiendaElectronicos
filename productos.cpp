#include "productos.h"
#include "ui_productos.h"
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>

Productos::Productos(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Productos)
{
    ui->setupUi(this);

    cargarProductos();
}

Productos::~Productos()
{
    delete ui;
}

void Productos::guardarProductos()
{
    QFile archivo("productos.txt");

    if(!archivo.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream salida(&archivo);

    for(const Producto &p : listaProductos)
    {
        salida << p.getCodigo() << ";"
               << p.getNombre() << ";"
               << p.getMarca() << ";"
               << p.getPrecio() << ";"
               << p.getStock() << "\n";
    }

    archivo.close();
}

void Productos::on_btnAgregar_clicked()
{
    QString codigo = ui->txtCodigo->text();
    QString nombre = ui->txtNombre->text();
    QString marca = ui->txtMarca->text();

    double precio = ui->txtPrecio->text().toDouble();
    int stock = ui->txtStock->text().toInt();

    if(codigo.isEmpty() || nombre.isEmpty() || marca.isEmpty())
    {
        QMessageBox::warning(this,
                             "Error",
                             "Complete todos los campos.");

        return;
    }

    Producto nuevo(codigo,
                   nombre,
                   marca,
                   precio,
                   stock);

    listaProductos.append(nuevo);

    guardarProductos();

    int fila = ui->tableWidget->rowCount();

    ui->tableWidget->insertRow(fila);

    ui->tableWidget->setItem(fila,0,new QTableWidgetItem(codigo));
    ui->tableWidget->setItem(fila,1,new QTableWidgetItem(nombre));
    ui->tableWidget->setItem(fila,2,new QTableWidgetItem(marca));
    ui->tableWidget->setItem(fila,3,new QTableWidgetItem(QString::number(precio)));
    ui->tableWidget->setItem(fila,4,new QTableWidgetItem(QString::number(stock)));

    ui->txtCodigo->clear();
    ui->txtNombre->clear();
    ui->txtMarca->clear();
    ui->txtPrecio->clear();
    ui->txtStock->clear();

    ui->txtCodigo->setFocus();
}

void Productos::cargarProductos()
{
    QFile archivo("productos.txt");

    if(!archivo.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream entrada(&archivo);

    while(!entrada.atEnd())
    {
        QString linea = entrada.readLine();

        QStringList datos = linea.split(";");

        if(datos.size() != 5)
            continue;

        Producto producto(
            datos[0],
            datos[1],
            datos[2],
            datos[3].toDouble(),
            datos[4].toInt()
            );

        listaProductos.append(producto);

        int fila = ui->tableWidget->rowCount();

        ui->tableWidget->insertRow(fila);

        ui->tableWidget->setItem(fila,0,new QTableWidgetItem(datos[0]));
        ui->tableWidget->setItem(fila,1,new QTableWidgetItem(datos[1]));
        ui->tableWidget->setItem(fila,2,new QTableWidgetItem(datos[2]));
        ui->tableWidget->setItem(fila,3,new QTableWidgetItem(datos[3]));
        ui->tableWidget->setItem(fila,4,new QTableWidgetItem(datos[4]));
    }

    archivo.close();
}
