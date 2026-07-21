#include "usuarios.h"
#include "ui_usuarios.h"
#include "usuario.h"

#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QPushButton>
#include <QHeaderView>
#include <QDir>
#include <QtGlobal>
#include <algorithm>

Usuarios::Usuarios(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Usuarios)
{
    ui->setupUi(this);

    ui->tableWidget->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch);

    ui->btnEditar->setEnabled(false);
    ui->btnEliminar->setEnabled(false);

    cargarUsuarios();
}

Usuarios::~Usuarios()
{
    delete ui;
}

void Usuarios::guardarUsuarios()
{
    std::sort(listaUsuarios.begin(),
              listaUsuarios.end(),
              [](const Usuario &a, const Usuario &b)
              {
                  return a.getUsuario().toLower() < b.getUsuario().toLower();
              });

    QDir().mkpath("data");

    QFile archivo("data/usuarios.txt");

    if (!archivo.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream salida(&archivo);

    for (const Usuario &u : std::as_const(listaUsuarios))
    {
        salida << u.getUsuario() << ";"
               << u.getContrasena() << ";"
               << u.getRol() << "\n";
    }

    archivo.close();

    actualizarTabla();
}

void Usuarios::cargarUsuarios()
{
    QFile archivo("data/usuarios.txt");

    if(!archivo.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream entrada(&archivo);

    while (!entrada.atEnd())
    {
        QString linea = entrada.readLine();

        QStringList datos = linea.split(";");

        if (datos.size() != 3)
            continue;

        Usuario usuario(
            datos[0],
            datos[1],
            datos[2]);

        listaUsuarios.append(usuario);
    }

    archivo.close();

    guardarUsuarios();
}

void Usuarios::actualizarTabla()
{
    ui->tableWidget->setRowCount(0);

    for (const Usuario &u : std::as_const(listaUsuarios))
    {
        int fila = ui->tableWidget->rowCount();

        ui->tableWidget->insertRow(fila);

        ui->tableWidget->setItem(
            fila,0,
            new QTableWidgetItem(u.getUsuario()));

        ui->tableWidget->setItem(
            fila,1,
            new QTableWidgetItem(u.getContrasena()));

        ui->tableWidget->setItem(
            fila,2,
            new QTableWidgetItem(u.getRol()));
    }
}

void Usuarios::on_btnAgregar_clicked()
{
    QString usuario = ui->txtUsuario->text().trimmed();
    QString contrasena = ui->txtContrasena->text().trimmed();
    QString rol = ui->cmbRol->currentText();

    if (usuario.isEmpty() || contrasena.isEmpty())
    {
        QMessageBox::warning(this,
                             "Error",
                             "Complete todos los campos.");
        return;
    }

    for (const auto &u : std::as_const(listaUsuarios))
    {
        if (u.getUsuario() == usuario)
        {
            QMessageBox::warning(this,
                                 "Error",
                                 "Ya existe un usuario con ese nombre.");
            return;
        }
    }

    Usuario nuevo(usuario, contrasena, rol);

    listaUsuarios.append(nuevo);

    guardarUsuarios();

    QMessageBox::information(this,
                             "Éxito",
                             "Usuario agregado correctamente.");


    ui->txtUsuario->clear();
    ui->txtContrasena->clear();
    ui->cmbRol->setCurrentIndex(0);

    ui->tableWidget->clearSelection();

    ui->btnEditar->setEnabled(false);
    ui->btnEliminar->setEnabled(false);

    ui->txtUsuario->setFocus();
}

void Usuarios::on_tableWidget_cellClicked(int row, int column)
{
    Q_UNUSED(column);

    ui->txtUsuario->setText(
        ui->tableWidget->item(row,0)->text());

    ui->txtContrasena->setText(
        ui->tableWidget->item(row,1)->text());

    ui->cmbRol->setCurrentText(
        ui->tableWidget->item(row,2)->text());

    ui->btnEditar->setEnabled(true);
    ui->btnEliminar->setEnabled(true);
}

void Usuarios::on_btnEditar_clicked()
{
    int fila = ui->tableWidget->currentRow();
    if (fila < 0)
    {
        QMessageBox::warning(this,
                             "Editar",
                             "Seleccione un usuario.");
        return;
    }

    QString usuarioNuevo = ui->txtUsuario->text().trimmed();
    QString contrasena = ui->txtContrasena->text().trimmed();
    QString rol = ui->cmbRol->currentText();

    if (usuarioNuevo.isEmpty() || contrasena.isEmpty())
    {
        QMessageBox::warning(this,
                             "Error",
                             "Complete todos los campos.");
        return;
    }

    for (int i = 0; i < listaUsuarios.size(); i++)
    {
        if (i != fila && listaUsuarios[i].getUsuario() == usuarioNuevo)
        {
            QMessageBox::warning(this,
                                 "Error",
                                 "Ya existe un usuario con ese nombre.");
            return;
        }
    }

    listaUsuarios[fila].setUsuario(usuarioNuevo);
    listaUsuarios[fila].setContrasena(contrasena);
    listaUsuarios[fila].setRol(rol);

    guardarUsuarios();

    QMessageBox::information(this,
                             "Éxito",
                             "Usuario actualizado correctamente.");

    ui->txtUsuario->clear();
    ui->txtContrasena->clear();
    ui->cmbRol->setCurrentIndex(0);

    ui->tableWidget->clearSelection();

    ui->btnEditar->setEnabled(false);
    ui->btnEliminar->setEnabled(false);

    ui->txtUsuario->setFocus();
}

void Usuarios::on_btnEliminar_clicked()
{
    int fila = ui->tableWidget->currentRow();

    if (fila < 0)
    {
        QMessageBox::warning(this,
                             "Eliminar",
                             "Seleccione un usuario.");
        return;
    }

    if (listaUsuarios[fila].getRol() == "Administrador")
    {
        int cantidadAdministradores = 0;

        for (const Usuario &u : std::as_const(listaUsuarios))
        {
            if (u.getRol() == "Administrador")
            {
                cantidadAdministradores++;
            }
        }

        if (cantidadAdministradores == 1)
        {
            QMessageBox::warning(
                this,
                "Error",
                "Debe existir al menos un administrador.");

            return;
        }
    }

    QMessageBox mensaje(this);

    mensaje.setWindowTitle("Eliminar usuario");
    mensaje.setText("¿Desea eliminar este usuario?");
    mensaje.setIcon(QMessageBox::Question);

    QPushButton *btnSi = mensaje.addButton("Sí", QMessageBox::YesRole);
    QPushButton *btnNo = mensaje.addButton("No", QMessageBox::NoRole);

    mensaje.exec();

    if (mensaje.clickedButton() == btnSi)
    {

        listaUsuarios.remove(fila);

        guardarUsuarios();

        QMessageBox::information(this,
                                 "Eliminar",
                                 "Usuario eliminado correctamente.");

        ui->txtUsuario->clear();
        ui->txtContrasena->clear();
        ui->cmbRol->setCurrentIndex(0);

        ui->tableWidget->clearSelection();

        ui->btnEditar->setEnabled(false);
        ui->btnEliminar->setEnabled(false);

        ui->txtUsuario->setFocus();
    }

    Q_UNUSED(btnNo);
}

void Usuarios::on_btnLimpiar_clicked()
{
    ui->txtUsuario->clear();
    ui->txtContrasena->clear();
    ui->cmbRol->setCurrentIndex(0);

    ui->tableWidget->clearSelection();

    ui->btnEditar->setEnabled(false);
    ui->btnEliminar->setEnabled(false);

    ui->txtUsuario->setFocus();
}

void Usuarios::closeEvent(QCloseEvent *event)
{
    emit ventanaCerrada();
    QWidget::closeEvent(event);
}
void Usuarios::on_pushButton_clicked()
{
    this->close();
}

