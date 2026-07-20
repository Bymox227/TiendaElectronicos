#include "detalleventa.h"

detalleventa::detalleventa()
{
}

detalleventa::detalleventa(QString codigo,
                           QString nombre,
                           double precio,
                           int cantidad)
{
    this->codigo = codigo;
    this->nombre = nombre;
    this->precio = precio;
    this->cantidad = cantidad;
}

QString detalleventa::getCodigo() const
{
    return codigo;
}

QString detalleventa::getNombre() const
{
    return nombre;
}

double detalleventa::getPrecio() const
{
    return precio;
}

int detalleventa::getCantidad() const
{
    return cantidad;
}

double detalleventa::getSubtotal() const
{
    return precio * cantidad;
}

void detalleventa::setCodigo(QString codigo)
{
    this->codigo = codigo;
}

void detalleventa::setNombre(QString nombre)
{
    this->nombre = nombre;
}

void detalleventa::setPrecio(double precio)
{
    this->precio = precio;
}

void detalleventa::setCantidad(int cantidad)
{
    this->cantidad = cantidad;
}
