#ifndef PRODUCTOS_H
#define PRODUCTOS_H

#include <QWidget>

namespace Ui {
class Productos;
}

class Productos : public QWidget
{
    Q_OBJECT

public:
    explicit Productos(QWidget *parent = nullptr);
    ~Productos();

private:
    Ui::Productos *ui;
};

#endif // PRODUCTOS_H
