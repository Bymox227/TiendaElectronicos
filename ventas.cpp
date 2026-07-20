#include "ventas.h"
#include "ui_ventas.h"

#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QDateTime>
#include <QDir>
#include <QHeaderView>

Ventas::Ventas(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Ventas)
{
    ui->setupUi(this);

    ui->tableWidget->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch);

    ui->spnCantidad->setMinimum(1);
    ui->spnCantidad->setValue(1);

    ui->lblTotal->setText("$0.00");

    cargarProductos();
}

Ventas::~Ventas()
{
    delete ui;
}

void Ventas::cargarProductos()
{
    listaProductos.clear();

    QFile archivo("data/productos.txt");

    if (!archivo.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream entrada(&archivo);

    while (!entrada.atEnd())
    {
        QString linea = entrada.readLine();

        QStringList datos = linea.split(";");

        if (datos.size() != 5)
            continue;

        Producto producto(
            datos[0],
            datos[1],
            datos[2],
            datos[3].toDouble(),
            datos[4].toInt());

        listaProductos.append(producto);
    }

    archivo.close();
}

void Ventas::guardarProductos()
{

}

void Ventas::guardarVenta(const Venta &venta)
{
    Q_UNUSED(venta);
}

void Ventas::actualizarTotal()
{
    double total = 0;

    for (int i = 0; i < ui->tableWidget->rowCount(); i++)
    {
        total += ui->tableWidget->item(i,4)->text().toDouble();
    }

    ui->lblTotal->setText(
        "$ " + QString::number(total,'f',2));
}

void Ventas::on_btnAgregarProducto_clicked()
{
    QString codigo = ui->txtCodigo->text().trimmed();
    int cantidad = ui->spnCantidad->value();

    if (codigo.isEmpty())
    {
        QMessageBox::warning(this,
                             "Error",
                             "Ingrese el código del producto.");
        return;
    }

    bool encontrado = false;

    for (const Producto &p : std::as_const(listaProductos))
    {
        if (p.getCodigo() == codigo)
        {
            encontrado = true;

            if (cantidad > p.getStock())
            {
                QMessageBox::warning(this,
                                     "Error",
                                     "No hay suficiente stock.");
                return;
            }

            int fila = ui->tableWidget->rowCount();

            ui->tableWidget->insertRow(fila);

            ui->tableWidget->setItem(fila,0,
                                     new QTableWidgetItem(p.getCodigo()));

            ui->tableWidget->setItem(fila,1,
                                     new QTableWidgetItem(p.getNombre()));

            ui->tableWidget->setItem(fila,2,
                                     new QTableWidgetItem(QString::number(p.getPrecio(),'f',2)));

            ui->tableWidget->setItem(fila,3,
                                     new QTableWidgetItem(QString::number(cantidad)));

            double subtotal = p.getPrecio() * cantidad;

            ui->tableWidget->setItem(fila,4,
                                     new QTableWidgetItem(QString::number(subtotal,'f',2)));

            actualizarTotal();

            ui->txtCodigo->clear();
            ui->spnCantidad->setValue(1);
            ui->txtCodigo->setFocus();

            break;
        }
    }

    if (!encontrado)
    {
        QMessageBox::warning(this,
                             "Error",
                             "Producto no encontrado.");
    }
}