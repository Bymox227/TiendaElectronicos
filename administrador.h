#ifndef ADMINISTRADOR_H
#define ADMINISTRADOR_H

#include <QWidget>
#include "productos.h"
#include "login.h"

namespace Ui {
class Administrador;
}

class Administrador : public QWidget
{
    Q_OBJECT

public:
    explicit Administrador(QWidget *parent = nullptr);
    ~Administrador();

private slots:
    void on_btnProductos_clicked();
    void on_btnCerrarSesion_clicked();


private:
    Ui::Administrador *ui;

    Productos *ventanaProductos;

    login *ventanaLogin;
};

#endif // ADMINISTRADOR_H
