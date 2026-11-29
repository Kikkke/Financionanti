#pragma once
#include "ServicioComparador.h"
#include "ServicioHistorial.h"
#include <QWidget>
class QComboBox;
class QLabel;
class QTableWidget;
class QPushButton;
class QBoxLayout;
class QGridLayout;

class ComparadorSimulaciones : public QWidget {
    Q_OBJECT
public:
    explicit ComparadorSimulaciones(QWidget *parent=nullptr);
    void iniciar(const Sesion &identidad);
    void recargar(const Sesion &identidad);
protected:
    void resizeEvent(QResizeEvent *evento) override;
private:
    void procesar();
    void seleccionCambiada();
    int seleccionado(int opcion) const;
    void poblar(const QVector<RegistroHistorial> &registros);
    void limpiar(const QString &mensaje);
    void mostrar(const ResultadoComparacion &resultado);
    Sesion sesion;
    quint64 revision=0;
    bool ocupado=false,listarPendiente=false;
    QComboBox *selectores[2];
    QLabel *cuotas[2],*detalles[2],*ganadores[4],*diferencias[4],*estado;
    QTableWidget *tabla;
    QPushButton *actualizar;
    QBoxLayout *opciones;
    QGridLayout *resumen;
    QWidget *tarjetasResumen[4];
};
