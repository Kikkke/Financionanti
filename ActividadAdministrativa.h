#pragma once
#include "ServicioActividad.h"
#include <QWidget>
#include <QTableWidget>
class QLineEdit;class QComboBox;class QDateEdit;class QLabel;class QPushButton;class QGridLayout;class QBoxLayout;class QTimer;
class ActividadAdministrativa:public QWidget {
    Q_OBJECT
public:
    explicit ActividadAdministrativa(const Sesion &,QWidget *parent=nullptr);
    QSize minimumSizeHint() const override {return QSize(300,400);}
protected:
    void resizeEvent(QResizeEvent *) override;
private:
    Sesion sesion;
    QVector<EventoAdministrativo> eventos;
    int pagina=0,columnasFiltro=0;
    quint64 version=0;
    bool ocupado=false;
    QTimer *espera;
    QLineEdit *buscar;QComboBox *admin,*tipo;QDateEdit *desde,*hasta;
    QTableWidget *tabla;QLabel *contador,*total,*participantes,*resueltas;QPushButton *anterior,*siguiente;
    QGridLayout *filtros;QBoxLayout *metricas,*pie;QList<QWidget*> camposFiltro;
    void adaptar(int ancho);
    void actualizar(bool reiniciar=true);
    void consultar();
    void detalle(int fila);
};
