#pragma once
#include "ServicioHistorial.h"
#include <QFrame>

class QLineEdit;
class QTableWidget;
class QLabel;
class QPushButton;
class MensajeVacio;

class HistorialSimulaciones : public QFrame {
    Q_OBJECT
public:
    explicit HistorialSimulaciones(QWidget *parent=nullptr);
    void recargar(const Sesion &sesion);
    // Entrega B: resalta esa simulación la próxima vez que el historial esté a la vista.
    void resaltarAlMostrar(int id);
signals:
    // Se emite solo después de que MySQL confirma la eliminación lógica.
    void simulacionEliminada(int id);
    // Acción del estado vacío: llevar al cliente a Inicio para calcular su primera simulación.
    void crearSimulacion();
protected:
    void showEvent(QShowEvent *e) override;
    void resizeEvent(QResizeEvent *e) override;
private:
    void aplicarResalte();
    int porResaltar=0;
    void ejecutar(int eliminarId=0);
    void mostrar(const QVector<RegistroHistorial> &registros);
    void filtrar();
    void confirmarEliminacion(int id);
    void abrirAmortizacion(int id);
    void limpiar();
    Sesion sesion;
    quint64 revision=0;
    bool ocupado=false, confirmando=false, cargado=false;
    QLineEdit *buscar;
    QTableWidget *tabla;
    QLabel *contador,*estado;
    MensajeVacio *vacio;
    QPushButton *actualizar;
};
