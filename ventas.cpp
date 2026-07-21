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
#include <QRegularExpressionValidator>

Ventas::Ventas(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Ventas)
{
    ui->setupUi(this);

    ui->tableWidget->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch);

    ui->spnCantidad->setMinimum(1);
    ui->spnCantidad->setValue(1);
    QRegularExpression soloNumeros("[0-9]{0,10}");

    ui->txtCedula->setValidator(
        new QRegularExpressionValidator(soloNumeros, this));

    ui->txtCelular->setValidator(
        new QRegularExpressionValidator(soloNumeros, this));

    ui->lblSubtotal->setText("$0.00");
    ui->lblIVA->setText("$0.00");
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
    QDir().mkpath("data");

    QFile archivo("data/productos.txt");

    if (!archivo.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream salida(&archivo);

    for (const Producto &p : std::as_const(listaProductos))
    {
        salida << p.getCodigo() << ";"
               << p.getNombre() << ";"
               << p.getMarca() << ";"
               << p.getPrecio() << ";"
               << p.getStock() << "\n";
    }

    archivo.close();
}

void Ventas::guardarVenta(const Venta &venta)
{
    QDir().mkpath("data");

    QFile archivo("data/ventas.txt");

    if (!archivo.open(QIODevice::Append | QIODevice::Text))
        return;

    QTextStream salida(&archivo);

    salida << "=====================================\n";
    salida << "Fecha: " << venta.getFecha() << "\n";
    salida << "Cliente: " << venta.getNombreCliente() << "\n";
    salida << "Cédula: " << venta.getCedulaCliente() << "\n";
    salida << "Celular: " << venta.getCelularCliente() << "\n";
    salida << "Dirección: " << venta.getDireccionCliente() << "\n";
    salida << "Correo: " << venta.getCorreoCliente() << "\n";
    salida << "=====================================\n";

    for (const detalleventa &d : venta.getDetalles())
    {
        salida << d.getCodigo() << ";"
               << d.getNombre() << ";"
               << d.getCantidad() << ";"
               << QString::number(d.getPrecio(),'f',2) << ";"
               << QString::number(d.getSubtotal(), 'f', 2) << "\n";
    }

    salida << "--------------------------------------\n";
    salida << "SUBTOTAL: $" << QString::number(venta.calcularSubtotal(), 'f', 2) << "\n";
    salida << "IVA (15%): $" << QString::number(venta.calcularIVA(), 'f', 2) << "\n";
    salida << "TOTAL: $"<< QString::number(venta.calcularTotal(), 'f', 2) << "\n\n";

    archivo.close();
}

void Ventas::actualizarTotal()
{
    double subtotal = 0;

    for (int i = 0; i < ui->tableWidget->rowCount(); i++)
    {
        subtotal += ui->tableWidget->item(i,4)->text().toDouble();
    }

    double iva = subtotal * 0.15;
    double total = subtotal + iva;

    ui->lblSubtotal->setText("$ " + QString::number(subtotal,'f',2));
    ui->lblIVA->setText("$ " + QString::number(iva,'f',2));
    ui->lblTotal->setText("$ " + QString::number(total,'f',2));
}

void Ventas::on_btnAgregarProducto_clicked()
{
    QString codigo = ui->txtCodigo->text().trimmed();

    Producto *producto = buscarProducto(codigo);

    if (producto == nullptr)
    {
        QMessageBox::warning(this,
                             "Error",
                             "El código ingresado no existe.");
        return;
    }

    int cantidad = ui->spnCantidad->value();

    if (cantidad > producto->getStock())
    {
        QMessageBox::warning(this,
                             "Stock insuficiente",
                             "No existe suficiente stock disponible.");
        return;
    }

bool existe = false;

for (int fila = 0; fila < ui->tableWidget->rowCount(); fila++)
{
    if (ui->tableWidget->item(fila,0)->text() == producto->getCodigo())
    {
        int cantidadActual =
            ui->tableWidget->item(fila,3)->text().toInt();

        int nuevaCantidad = cantidadActual + cantidad;

        if (nuevaCantidad > producto->getStock())
        {
            QMessageBox::warning(this,
                                 "Stock insuficiente",
                                 "La cantidad total supera el stock disponible.");
            return;
        }

        ui->tableWidget->item(fila,3)->setText(
            QString::number(nuevaCantidad));

        double subtotal = nuevaCantidad * producto->getPrecio();

        ui->tableWidget->item(fila,4)->setText(
            QString::number(subtotal,'f',2));

        existe = true;
        break;
    }
}

if (!existe)
{
    int fila = ui->tableWidget->rowCount();

    ui->tableWidget->insertRow(fila);

    ui->tableWidget->setItem(fila,0,
        new QTableWidgetItem(producto->getCodigo()));

    ui->tableWidget->setItem(fila,1,
        new QTableWidgetItem(producto->getNombre()));

    ui->tableWidget->setItem(fila,2,
        new QTableWidgetItem(QString::number(producto->getPrecio(),'f',2)));

    ui->tableWidget->setItem(fila,3,
        new QTableWidgetItem(QString::number(cantidad)));

    double subtotal = cantidad * producto->getPrecio();

    ui->tableWidget->setItem(fila,4,
        new QTableWidgetItem(QString::number(subtotal,'f',2)));
}

    actualizarTotal();

    ui->txtCodigo->clear();
    ui->spnCantidad->setValue(1);

    ui->txtCodigo->setFocus();
}

Producto* Ventas::buscarProducto(const QString &codigo)
{
    for (Producto &p : listaProductos)
    {
        if (p.getCodigo() == codigo)
        {
            return &p;
        }
    }

    return nullptr;
}

void Ventas::on_txtCodigo_textChanged(const QString &codigo)
{
    QString codigoMayus = codigo.toUpper();

    if (codigo != codigoMayus)
    {
        ui->txtCodigo->setText(codigoMayus);
        return;
    }

    Producto *producto = buscarProducto(codigoMayus.trimmed());

    if (producto == nullptr)
    {
        ui->lblProducto->setText("-");
        ui->lblPrecio->setText("$0.00");
        ui->lblStock->setText("0");
        return;
    }

    ui->lblProducto->setText(producto->getNombre());

    ui->lblPrecio->setText(
        "$" + QString::number(producto->getPrecio(),'f',2));

    ui->lblStock->setText(
        QString::number(producto->getStock()));
}

void Ventas::on_btnQuitarProducto_clicked()
{
    int fila = ui->tableWidget->currentRow();

    if (fila < 0)
    {
        QMessageBox::warning(this,
                             "Quitar producto",
                             "Seleccione un producto de la tabla.");
        return;
    }

    ui->tableWidget->removeRow(fila);

    actualizarTotal();
}

void Ventas::on_btnRegistrarVenta_clicked()
{
    if (ui->txtCedula->text().trimmed().isEmpty() ||
        ui->txtNombre->text().trimmed().isEmpty() ||
        ui->txtCelular->text().trimmed().isEmpty() ||
        ui->txtDireccion->text().trimmed().isEmpty() ||
        ui->txtCorreo->text().trimmed().isEmpty())
    {
        QMessageBox::warning(this,
                             "Datos incompletos",
                             "Debe ingresar todos los datos del cliente.");
        return;
    }

    if (ui->txtCedula->text().length() != 10)
    {
        QMessageBox::warning(this,
                             "Cédula",
                             "La cédula debe tener 10 dígitos.");
        ui->txtCedula->setFocus();
        return;
    }

    if (ui->txtCelular->text().length() != 10)
    {
        QMessageBox::warning(this,
                             "Celular",
                             "El celular debe tener 10 dígitos.");
        ui->txtCelular->setFocus();
        return;
    }

    if (ui->tableWidget->rowCount() == 0)
    {
        QMessageBox::warning(this,
                             "Venta",
                             "Debe agregar al menos un producto.");
        return;
    }

    QString correo = ui->txtCorreo->text();

    if (!correo.contains("@") || !correo.contains("."))
    {
        QMessageBox::warning(this,
                             "Correo",
                             "Ingrese un correo electrónico válido.");
        ui->txtCorreo->setFocus();
        return;
    }

    Venta venta;

    venta.setId(listaVentas.size() + 1);
    venta.setFecha(QDateTime::currentDateTime().toString("dd/MM/yyyy hh:mm:ss"));
    venta.setEmpleado("Administrador");

    venta.setCedulaCliente(ui->txtCedula->text());
    venta.setNombreCliente(ui->txtNombre->text());
    venta.setCelularCliente(ui->txtCelular->text());
    venta.setDireccionCliente(ui->txtDireccion->text());
    venta.setCorreoCliente(ui->txtCorreo->text());

    for (int i = 0; i < ui->tableWidget->rowCount(); i++)
    {
        detalleventa detalle(
            ui->tableWidget->item(i,0)->text(),
            ui->tableWidget->item(i,1)->text(),
            ui->tableWidget->item(i,2)->text().toDouble(),
            ui->tableWidget->item(i,3)->text().toInt()
            );

        venta.getDetalles().append(detalle);

        Producto *producto = buscarProducto(detalle.getCodigo());

        if (producto != nullptr)
        {
            producto->setStock(producto->getStock() - detalle.getCantidad());
        }
    }

    QMessageBox::StandardButton respuesta;

    respuesta = QMessageBox::question(
        this,
        "Confirmar venta",
        "¿Desea registrar esta venta?",
        QMessageBox::Yes | QMessageBox::No);

    if (respuesta == QMessageBox::No)
    {
        return;
    }

    guardarVenta(venta);
    guardarProductos();

    cargarProductos();

    listaVentas.append(venta);

    QMessageBox::information(this,
                             "Venta registrada",
                             "La venta se registró correctamente.");

    ui->tableWidget->setRowCount(0);

    ui->txtCodigo->clear();
    ui->txtCedula->clear();
    ui->txtNombre->clear();
    ui->txtCelular->clear();
    ui->txtDireccion->clear();
    ui->txtCorreo->clear();

    ui->lblProducto->setText("-------------");
    ui->lblPrecio->setText("$0.00");
    ui->lblStock->setText("0");

    ui->spnCantidad->setValue(1);

    actualizarTotal();

    on_txtCodigo_textChanged(ui->txtCodigo->text());
    ui->txtCodigo->setFocus();
}

void Ventas::on_btnCancelar_clicked()
{
    this->close();

}

