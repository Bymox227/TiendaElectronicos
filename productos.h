#ifndef PRODUCTOS_H
#define PRODUCTOS_H
#include "producto.h"
#include <QVector>
#include <QWidget>

namespace Ui {
class Productos;
}

class Productos : public QWidget
{
    Q_OBJECT

public:
    explicit Productos(QWidget *parent = nullptr);
    ~Productos();

private slots:
    void on_btnAgregar_clicked();
    void on_tableWidget_cellClicked(int row, int column);
    void on_btnEditar_clicked();
    void on_btnEliminar_clicked();
    void on_btnLimpiar_clicked();

private:
    Ui::Productos *ui;

    QVector<Producto> listaProductos;
    void guardarProductos();
    void cargarProductos();
};

#endif // PRODUCTOS_H
