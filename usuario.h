#ifndef USUARIO_H
#define USUARIO_H

#include <QString>
#include <QVector>

class Usuario
{
private:
    QString usuario;
    QString contrasena;
    QString rol;

public:
    Usuario();

    Usuario(QString usuario,
            QString contrasena,
            QString rol);

    QString getUsuario() const;
    QString getContrasena() const;
    QString getRol() const;

    void setUsuario(QString usuario);
    void setContrasena(QString contrasena);
    void setRol(QString rol);
};

#endif // USUARIO_H
