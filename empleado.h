#ifndef EMPLEADO_H
#define EMPLEADO_H

#include <QWidget>

namespace Ui {
class empleado;
}

class empleado : public QWidget
{
    Q_OBJECT

public:
    explicit empleado(QWidget *parent = nullptr);
    ~empleado();

private slots:
    void on_btnProductos_clicked();
    void on_btnVentas_clicked();
    void on_btnCerrarSesion_clicked();

private:
    Ui::empleado *ui;
};

#endif // EMPLEADO_H
