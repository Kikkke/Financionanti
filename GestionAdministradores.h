#pragma once
#include "ServicioAdministradores.h"
#include <QWidget>
class QLineEdit;
class QPushButton;
class QLabel;
class QGridLayout;
class GestionAdministradores:public QWidget {
    Q_OBJECT
public:
    explicit GestionAdministradores(const Sesion &,QWidget *parent=nullptr);
    void recargar();
signals:
    void perfilSesionActualizado(const Sesion &sesion);
protected:
    void resizeEvent(QResizeEvent *) override;
private:
    void mostrar();
    void filtrar();
    void ficha(int id);
    void alta();
    void eliminar(int id,const QString &nombre);
    void revelar();
    void actualizarSesion(const AdministradorGestion &);
    Sesion sesion;
    QString errorConsulta;
    QVector<AdministradorGestion> registros;
    QList<QWidget*> tarjetas;
    QLineEdit *buscar;
    QPushButton *actualizar,*agregar;
    QLabel *estado,*contador;
    QGridLayout *rejilla;
};
