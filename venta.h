#ifndef VENTA_H
#define VENTA_H

#include <QString>
#include <QVector>
#include "detalleventa.h"

class Venta
{
public:
    Venta();

    Venta(int id,
          QString fecha,
          QString empleado,
          QString cedulaCliente,
          QString nombreCliente,
          QString celularCliente,
          QString direccionCliente,
          QString correoCliente);

    int getId() const;
    QString getFecha() const;
    QString getEmpleado() const;
    QString getCedulaCliente() const;
    QString getNombreCliente() const;
    QString getCelularCliente() const;
    QString getDireccionCliente() const;
    QString getCorreoCliente() const;

    void setId(int id);
    void setFecha(QString fecha);
    void setEmpleado(QString empleado);
    void setCedulaCliente(QString cedulaCliente);
    void setNombreCliente(QString nombreCliente);
    void setCelularCliente(QString celular);
    void setDireccionCliente(QString direccion);
    void setCorreoCliente(QString correo);

    QVector<detalleventa> &getDetalles();
    const QVector<detalleventa> &getDetalles() const;

    double calcularSubtotal() const;
    double calcularIVA() const;
    double calcularTotal() const;

private:
    int id;
    QString fecha;
    QString empleado;
    QString cedulaCliente;
    QString nombreCliente;
    QString celularCliente;
    QString direccionCliente;
    QString correoCliente;
    QVector<detalleventa> detalles;
};

#endif // VENTA_H