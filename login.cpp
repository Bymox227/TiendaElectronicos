#include "login.h"
#include "ui_login.h"
#include "administrador.h"
#include "empleado.h"

#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QLineEdit>
#include <QPushButton>

login::login(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::login)
{
    ui->setupUi(this);

    ui->txtPassword->setEchoMode(QLineEdit::Password);

    connect(ui->txtPassword,
            &QLineEdit::returnPressed,
            ui->btnIngresar,
            &QPushButton::click);
}

login::~login()
{
    delete ui;
}

void login::on_btnIngresar_clicked()
{
    QString usuario = ui->txtUsuario->text().trimmed();
    QString password = ui->txtPassword->text().trimmed();

    QFile archivo("data/usuarios.txt");

    if (!archivo.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QMessageBox::warning(
            this,
            "Error",
            "No se pudo abrir el archivo de usuarios.");

        return;
    }

    QTextStream entrada(&archivo);

    bool encontrado = false;
    QString rol;

    while (!entrada.atEnd())
    {
        QString linea = entrada.readLine();

        QStringList datos = linea.split(";");

        if (datos.size() != 3)
            continue;

        if (datos[0] == usuario &&
            datos[1] == password)
        {
            encontrado = true;
            rol = datos[2];
            break;
        }
    }

    archivo.close();

    if (encontrado)
    {
        if (rol == "Administrador")
        {
            Administrador *ventana = new Administrador();

            ventana->show();
        }
        else if (rol == "Empleado")
        {
            empleado *ventana = new empleado();

            ventana->show();
        }
        this->hide();
    }
    else
    {
        ui->txtPassword->clear();
        ui->txtPassword->setFocus();

        QMessageBox::warning(
            this,
            "Error",
            "Usuario o contraseña incorrectos.");
    }
}
