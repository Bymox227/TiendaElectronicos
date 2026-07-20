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
          QString nombreCliente);

    int getId() const;
    QString getFecha() const;
    QString getEmpleado() const;
    QString getCedulaCliente() const;
    QString getNombreCliente() const;

    void setId(int id);
    void setFecha(QString fecha);
    void setEmpleado(QString empleado);
    void setCedulaCliente(QString cedulaCliente);
    void setNombreCliente(QString nombreCliente);

    QVector<detalleventa> &getDetalles();

    double calcularTotal() const;

private:
    int id;
    QString fecha;
    QString empleado;
    QString cedulaCliente;
    QString nombreCliente;

    QVector<detalleventa> detalles;
};

#endif // VENTA_H