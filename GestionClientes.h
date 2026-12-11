#pragma once
#include "ServicioClientes.h"
#include "EstructuraPanel.h"
#include <QWidget>
class QLineEdit;
class QLabel;
class QPushButton;
class FiltrosClientes;
class MensajeVacio;
class GestionClientes : public QWidget {
    Q_OBJECT
public:
    explicit GestionClientes(const Sesion &s,QWidget *parent=nullptr);
    void recargar();
private:
    void mostrar();   // Tras consultar: conserva la página vigente.
    void filtrar();   // Tras cambiar búsqueda o filtros: vuelve a la página 1.
    void ordenar();
    void pintar();
    void abrirFicha(int id);
    void mostrarFicha(const ResultadoClientes &datos);
    Sesion sesion;
    QString errorConsulta;
    QVector<ClienteAdministrado> registros;
    QVector<int> orden;   // Índices de registros que pasan los filtros, ya ordenados.
    QLineEdit *buscar;
    FiltrosClientes *filtros;
    QLabel *estado,*contador,*resumenFiltros;
    QWidget *filaFiltros;
    QPushButton *limpiarFiltros;
    MensajeVacio *vacio;
    bool cargado=false;
    QPushButton *actualizar;
    ListaFilas *lista;
    Paginacion pie;
    int pagina=0;
};
