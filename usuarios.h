#ifndef USUARIOS_H
#define USUARIOS_H

#include <QWidget>
#include "usuario.h"
#include <QVector>
#include <QCloseEvent>

namespace Ui {
class Usuarios;
}

class Usuarios : public QWidget
{
    Q_OBJECT

public:
    explicit Usuarios(QWidget *parent = nullptr);
    ~Usuarios();

signals:
    void ventanaCerrada();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void on_btnAgregar_clicked();
    void on_tableWidget_cellClicked(int row, int column);
    void on_btnEditar_clicked();
    void on_btnEliminar_clicked();
    void on_btnLimpiar_clicked();

    void on_pushButton_clicked();

private:
    Ui::Usuarios *ui;
    QVector<Usuario> listaUsuarios;

    void actualizarTabla();
    void guardarUsuarios();
    void cargarUsuarios();
};

#endif // USUARIOS_H
