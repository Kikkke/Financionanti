#pragma once
#include "ServicioClientes.h"
#include <QWidget>
class QLineEdit;
class QLabel;
class QPushButton;
class QGridLayout;
class FiltrosClientes;
class GestionClientes : public QWidget {
    Q_OBJECT
public:
    explicit GestionClientes(const Sesion &s,QWidget *parent=nullptr);
    void recargar();
protected:
    void resizeEvent(QResizeEvent *evento) override;
private:
    void mostrar();
    void filtrar();
    void abrirFicha(int id);
    Sesion sesion;
    QString errorConsulta;
    QVector<ClienteAdministrado> registros;
    QList<QWidget*> tarjetas;
    QLineEdit *buscar;
    FiltrosClientes *filtros;
    QLabel *estado,*contador;
    QPushButton *actualizar;
    QGridLayout *rejilla;
};
