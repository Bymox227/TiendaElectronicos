#ifndef PRODUCTO_H
#define PRODUCTO_H

#include <QString>

class Producto
{
public:
    Producto();

    Producto(QString codigo,
             QString nombre,
             QString marca,
             double precio,
             int stock);

    QString getCodigo() const;
    QString getNombre() const;
    QString getMarca() const;
    double getPrecio() const;
    int getStock() const;

    void setCodigo(QString codigo);
    void setNombre(QString nombre);
    void setMarca(QString marca);
    void setPrecio(double precio);
    void setStock(int stock);

private:
    QString codigo;
    QString nombre;
    QString marca;
    double precio;
    int stock;
};

#endif
