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
    void on_txtCodigo_textChanged(const QString &codigo);
    void on_btnQuitarProducto_clicked();
    void on_btnRegistrarVenta_clicked();

    void on_btnCancelar_clicked();

private:
    Ui::Ventas *ui;
    QVector<Venta> listaVentas;
    QVector<Producto> listaProductos;
    Producto* buscarProducto(const QString &codigo);

    void cargarProductos();
    void guardarProductos();
    void guardarVenta(const Venta &venta);
    void actualizarTotal();

};


#endif // VENTAS_H
