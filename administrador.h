#ifndef ADMINISTRADOR_H
#define ADMINISTRADOR_H

#include <QWidget>

namespace Ui {
class Administrador;
}

class Administrador : public QWidget
{
    Q_OBJECT

public:
    explicit Administrador(QWidget *parent = nullptr);
    ~Administrador();

private:
    Ui::Administrador *ui;
};

#endif // ADMINISTRADOR_H
