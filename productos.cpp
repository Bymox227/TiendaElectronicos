#include "productos.h"
#include "ui_productos.h"

Productos::Productos(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Productos)
{
    ui->setupUi(this);
}

Productos::~Productos()
{
    delete ui;
}
