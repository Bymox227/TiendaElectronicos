#include "venta.h"

Venta::Venta()
{
}

Venta::Venta(int id,
             QString fecha,
             QString empleado,
             QString cedulaCliente,
             QString nombreCliente)
{
    this->id = id;
    this->fecha = fecha;
    this->empleado = empleado;
    this->cedulaCliente = cedulaCliente;
    this->nombreCliente = nombreCliente;
}

int Venta::getId() const
{
    return id;
}

QString Venta::getFecha() const
{
    return fecha;
}

QString Venta::getEmpleado() const
{
    return empleado;
}

QString Venta::getCedulaCliente() const
{
    return cedulaCliente;
}

QString Venta::getNombreCliente() const
{
    return nombreCliente;
}

void Venta::setId(int id)
{
    this->id = id;
}

void Venta::setFecha(QString fecha)
{
    this->fecha = fecha;
}

void Venta::setEmpleado(QString empleado)
{
    this->empleado = empleado;
}

void Venta::setCedulaCliente(QString cedulaCliente)
{
    this->cedulaCliente = cedulaCliente;
}

void Venta::setNombreCliente(QString nombreCliente)
{
    this->nombreCliente = nombreCliente;
}

QVector<detalleventa> &Venta::getDetalles()
{
    return detalles;
}

double Venta::calcularTotal() const
{
    double total = 0;

    for (const detalleventa &detalle : detalles)
    {
        total += detalle.getSubtotal();
    }

    return total;
}