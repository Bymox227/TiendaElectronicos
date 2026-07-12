#include "producto.h"


Producto::Producto()
{
}

Producto::Producto(QString codigo,
                   QString nombre,
                   QString marca,
                   double precio,
                   int stock)
{
    this->codigo = codigo;
    this->nombre = nombre;
    this->marca = marca;
    this->precio = precio;
    this->stock = stock;
}

QString Producto::getCodigo() const
{
    return codigo;
}

QString Producto::getNombre() const
{
    return nombre;
}

QString Producto::getMarca() const
{
    return marca;
}

double Producto::getPrecio() const
{
    return precio;
}

int Producto::getStock() const
{
    return stock;
}

void Producto::setCodigo(QString codigo)
{
    this->codigo = codigo;
}

void Producto::setNombre(QString nombre)
{
    this->nombre = nombre;
}

void Producto::setMarca(QString marca)
{
    this->marca = marca;
}

void Producto::setPrecio(double precio)
{
    this->precio = precio;
}

void Producto::setStock(int stock)
{
    this->stock = stock;
}



