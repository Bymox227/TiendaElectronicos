#ifndef VENTAS_H
#define VENTAS_H

#include "venta.h"
#include "producto.h"
#include <QVector>
#include <QWidget>

namespace Ui {
class Ventas;
}

class Ventas : public QWidget
{
    Q_OBJECT

public:
    explicit Ventas(QWidget *parent = nullptr);
    ~Ventas();

private slots:
    void on_btnAgregarProducto_clicked();

private:
    Ui::Ventas *ui;
    QVector<Venta> listaVentas;
    QVector<Producto> listaProductos;

    void cargarProductos();
    void guardarProductos();
    void guardarVenta(const Venta &venta);
    void actualizarTotal();

};


#endif // VENTAS_H
