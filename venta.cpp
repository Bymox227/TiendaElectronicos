#include "venta.h"

Venta::Venta()
{
}

Venta::Venta(int id,
             QString fecha,
             QString empleado,
             QString cedulaCliente,
             QString nombreCliente,
             QString celularCliente,
             QString direccionCliente,
             QString correoCliente)
{
    this->id = id;
    this->fecha = fecha;
    this->empleado = empleado;
    this->cedulaCliente = cedulaCliente;
    this->nombreCliente = nombreCliente;
    this->celularCliente = celularCliente;
    this->direccionCliente = direccionCliente;
    this->correoCliente = correoCliente;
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

QString Venta::getCelularCliente() const
{
    return celularCliente;
}

void Venta::setCelularCliente(QString celular)
{
    celularCliente = celular;
}

QString Venta::getDireccionCliente() const
{
    return direccionCliente;
}

void Venta::setDireccionCliente(QString direccion)
{
    direccionCliente = direccion;
}

QString Venta::getCorreoCliente() const
{
    return correoCliente;
}

void Venta::setCorreoCliente(QString correo)
{
    correoCliente = correo;
}

QVector<detalleventa> &Venta::getDetalles()
{
    return detalles;
}
const QVector<detalleventa> &Venta::getDetalles() const
{
    return detalles;
}

double Venta::calcularSubtotal() const
{
    double subtotal = 0;

    for (const detalleventa &detalle : detalles)
    {
        subtotal += detalle.getSubtotal();
    }

    return subtotal;
}

double Venta::calcularIVA() const
{
    return calcularSubtotal() * 0.15;
}

double Venta::calcularTotal() const
{
    return calcularSubtotal() + calcularIVA();
}