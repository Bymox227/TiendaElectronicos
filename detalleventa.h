#ifndef DETALLEVENTA_H
#define DETALLEVENTA_H
#include <QString>

class detalleventa
{
public:
    detalleventa();

    detalleventa(QString codigo,
                 QString nombre,
                 double precio,
                 int cantidad);

    QString getCodigo() const;
    QString getNombre() const;
    double getPrecio() const;
    int getCantidad() const;
    double getSubtotal() const;

    void setCodigo(QString codigo);
    void setNombre(QString nombre);
    void setPrecio(double precio);
    void setCantidad(int cantidad);

private:
    QString codigo;
    QString nombre;
    double precio;
    int cantidad;

};

#endif // DETALLEVENTA_H
