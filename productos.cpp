#include "productos.h"
#include "ui_productos.h"
#include <QTableWidgetItem>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QPushButton>
#include <QHeaderView>
#include <QIntValidator>
#include <QDoubleValidator>
#include <QDir>
#include <QLocale>


Productos::Productos(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Productos)
{
    ui->setupUi(this);
    QDoubleValidator * validador = new QDoubleValidator(0, 999999.99, 2, this);
    validador->setNotation(QDoubleValidator::StandardNotation);
    validador->setLocale(QLocale::c());

    ui->txtPrecio->setValidator(validador);
    ui->txtStock->setValidator(new QIntValidator(0, 999999, this));
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->btnEditar->setEnabled(false);
    ui->btnEliminar->setEnabled(false);
    cargarProductos();
}

Productos::~Productos()
{
    delete ui;
}

void Productos::guardarProductos()
{
    QDir().mkpath("data");
    QFile archivo("data/productos.txt");

    if(!archivo.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream salida(&archivo);

    for(int i=0; i<listaProductos.size(); i++)
    {
    const Producto &p = listaProductos[i];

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
    QString codigo = ui->txtCodigo->text().trimmed();
    QString nombre = ui->txtNombre->text().trimmed();
    QString marca = ui->txtMarca->text().trimmed();

    bool okPrecio;
    bool okStock;

    double precio = ui->txtPrecio->text().toDouble(&okPrecio);
    int stock = ui->txtStock->text().toInt(&okStock);

    if (!okPrecio || !okStock)
    {
        QMessageBox::warning(this,
                             "Error",
                             "Ingrese un precio y un stock válidos.");
        return;
    }

    if (precio < 0 || stock < 0)
    {
        QMessageBox::warning(this,
                             "Error",
                             "El precio y el stock deben ser mayores o iguales a 0.");
        return;
    }

    if(codigo.isEmpty() || nombre.isEmpty() || marca.isEmpty())
    {
        QMessageBox::warning(this,
                             "Error",
                             "Complete todos los campos.");

        return;
    }

    for (int i = 0; i < listaProductos.size(); i++)
    {
        if (listaProductos[i].getCodigo() == codigo)
        {
            QMessageBox::warning(this,
                                 "Error",
                                 "Ya existe un producto con ese código.");
            return;

        }
    }

    Producto nuevo(codigo,
                   nombre,
                   marca,
                   precio,
                   stock);

    listaProductos.append(nuevo);

    int fila = ui->tableWidget->rowCount();

    ui->tableWidget->insertRow(fila);

    ui->tableWidget->setItem(fila,0,new QTableWidgetItem(codigo));
    ui->tableWidget->setItem(fila,1,new QTableWidgetItem(nombre));
    ui->tableWidget->setItem(fila,2,new QTableWidgetItem(marca));
    ui->tableWidget->setItem(fila,3,new QTableWidgetItem(QString::number(precio)));
    ui->tableWidget->setItem(fila,4,new QTableWidgetItem(QString::number(stock)));

    guardarProductos();
    ui->tableWidget->sortItems(0, Qt::AscendingOrder);

    ui->txtCodigo->clear();
    ui->txtNombre->clear();
    ui->txtMarca->clear();
    ui->txtPrecio->clear();
    ui->txtStock->clear();

    ui->txtCodigo->setFocus();
}

void Productos::cargarProductos()
{
    listaProductos.clear();
    ui->tableWidget->setRowCount(0);

    QFile archivo("data/productos.txt");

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
    ui->tableWidget->sortItems(0, Qt::AscendingOrder);
    archivo.close();
}

void Productos::on_tableWidget_cellClicked(int row, int column)
{
    Q_UNUSED(column);

    ui->txtCodigo->setText(
        ui->tableWidget->item(row, 0)->text());
    ui->txtNombre->setText(
        ui->tableWidget->item(row, 1)->text());
    ui->txtMarca->setText(
        ui->tableWidget->item(row, 2)->text());
    ui->txtPrecio->setText(
        ui->tableWidget->item(row, 3)->text());
    ui->txtStock->setText(
        ui->tableWidget->item(row, 4)->text());
    ui->btnEditar->setEnabled(true);
    ui->btnEliminar->setEnabled(true);
}

void Productos::on_btnEditar_clicked()
{
    int fila = ui->tableWidget->currentRow();

    if (fila < 0)
    {
        QMessageBox::warning(this,
                             "Editar",
                             "Seleccione un producto.");
        return;
    }

    QString codigoNuevo = ui->txtCodigo->text().trimmed();

    for (int i = 0; i < listaProductos.size(); i++)
    {
        if (i != fila && listaProductos[i].getCodigo() == codigoNuevo)
        {
            QMessageBox::warning(this,
                                 "Error",
                                 "Ya existe un producto con ese código.");
            return;
        }
    }

    bool okPrecio;
    bool okStock;

    double precio = ui->txtPrecio->text().toDouble(&okPrecio);
    int stock = ui->txtStock->text().toInt(&okStock);

    if (!okPrecio || !okStock)
    {
        QMessageBox::warning(this,
                             "Error",
                             "Ingrese un precio y un stock válidos.");
        return;
    }

    if (precio < 0 || stock < 0)
    {
        QMessageBox::warning(this,
                             "Error",
                             "El precio y el stock deben ser mayores o iguales a 0.");
        return;
    }


    listaProductos[fila].setCodigo(ui->txtCodigo->text().trimmed());
    listaProductos[fila].setNombre(ui->txtNombre->text().trimmed());
    listaProductos[fila].setMarca(ui->txtMarca->text().trimmed());
    listaProductos[fila].setPrecio(precio);
    listaProductos[fila].setStock(stock);

    ui->tableWidget->item(fila,0)->setText(ui->txtCodigo->text().trimmed());
    ui->tableWidget->item(fila,1)->setText(ui->txtNombre->text().trimmed());
    ui->tableWidget->item(fila,2)->setText(ui->txtMarca->text().trimmed());
    ui->tableWidget->item(fila,3)->setText(ui->txtPrecio->text());
    ui->tableWidget->item(fila,4)->setText(ui->txtStock->text());

    guardarProductos();
    ui->tableWidget->sortItems(0, Qt::AscendingOrder);

    QMessageBox::information(this,
                             "Éxito",
                             "Los cambios se guardaron correctamente.");

    ui->txtCodigo->clear();
    ui->txtNombre->clear();
    ui->txtMarca->clear();
    ui->txtPrecio->clear();
    ui->txtStock->clear();

    ui->tableWidget->clearSelection();

    ui->txtCodigo->setFocus();

    ui->btnEditar->setEnabled(false);
    ui->btnEliminar->setEnabled(false);

}

void Productos::on_btnEliminar_clicked()
{
    int fila = ui->tableWidget->currentRow();

    if (fila < 0)
    {
        QMessageBox::warning(this,
                             "Eliminar",
                             "Seleccione un producto.");
        return;
    }

    QMessageBox mensaje(this);

    mensaje.setWindowTitle("Eliminar producto");
    mensaje.setText("¿Desea eliminar este producto?");
    mensaje.setIcon(QMessageBox::Question);

    QPushButton *btnSi = mensaje.addButton("Sí", QMessageBox::YesRole);
    mensaje.addButton("No", QMessageBox::NoRole);
    mensaje.exec();

    if (mensaje.clickedButton() == btnSi)
    {
        listaProductos.remove(fila);

        ui->tableWidget->removeRow(fila);

        guardarProductos();

        QMessageBox::information(this,
                                 "Eliminar",
                                 "Producto eliminado correctamente.");

        ui->txtCodigo->clear();
        ui->txtNombre->clear();
        ui->txtMarca->clear();
        ui->txtPrecio->clear();
        ui->txtStock->clear();

        ui->tableWidget->clearSelection();

        ui->btnEditar->setEnabled(false);
        ui->btnEliminar->setEnabled(false);

        ui->txtCodigo->setFocus();
    }

}

void Productos::on_btnLimpiar_clicked()
{
    ui->txtCodigo->clear();
    ui->txtNombre->clear();
    ui->txtMarca->clear();
    ui->txtPrecio->clear();
    ui->txtStock->clear();

    ui->txtCodigo->setFocus();

    ui->tableWidget->clearSelection();

    ui->btnEditar->setEnabled(false);
    ui->btnEliminar->setEnabled(false);

    ui->txtCodigo->setFocus();
}

void Productos::closeEvent(QCloseEvent *event)
{
    emit ventanaCerrada();

    QWidget::closeEvent(event);
}


void Productos::on_pushButton_clicked()
{
    this->close();
}

