#include "login.h"
#include "ui_login.h"
#include "administrador.h"
#include <QMessageBox>

login::login(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::login)
{
    ui->setupUi(this);
}

login::~login()
{
    delete ui;
}

void login::on_btnIngresar_clicked()
{
    QString usuario = ui->txtUsuario->text();
    QString password = ui->txtPassword->text();

    if(usuario == "admin" && password == "1234")
    {
        Administrador *ventana = new Administrador();

        ventana->show();

        this->close();
    }
    else
    {
        QMessageBox::warning(
            this,
            "Error",
            "Usuario o contraseña incorrectos."

            );
    }
}
