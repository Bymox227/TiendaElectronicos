#include "usuario.h"

Usuario::Usuario()
{

}

Usuario::Usuario(QString usuario,
                 QString contrasena,
                 QString rol)
{
    this->usuario = usuario;
    this->contrasena = contrasena;
    this->rol = rol;
}

QString Usuario::getUsuario() const
{
    return usuario;
}

QString Usuario::getContrasena() const
{
    return contrasena;
}

QString Usuario::getRol() const
{
    return rol;
}

void Usuario::setUsuario(QString usuario)
{
    this->usuario = usuario;
}

void Usuario::setContrasena(QString contrasena)
{
    this->contrasena = contrasena;
}

void Usuario::setRol(QString rol)
{
    this->rol = rol;
}


