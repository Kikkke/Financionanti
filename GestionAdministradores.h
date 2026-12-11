#pragma once
#include "ServicioAdministradores.h"
#include "EstructuraPanel.h"
#include <QWidget>
class QLineEdit;
class QPushButton;
class QLabel;
class MensajeVacio;
class GestionAdministradores:public QWidget {
    Q_OBJECT
public:
    explicit GestionAdministradores(const Sesion &,QWidget *parent=nullptr);
    void recargar();
signals:
    void perfilSesionActualizado(const Sesion &sesion);
private:
    void mostrar();   // Tras consultar: conserva la página vigente.
    void filtrar();   // Tras cambiar la búsqueda: vuelve a la página 1.
    void ordenar();
    void pintar();
    void ficha(int id);
    void mostrarFicha(const AdministradorGestion &);
    void avisar(const QString &mensaje);
    void alta();
    void eliminar(int id,const QString &nombre);
    void revelar();
    void actualizarSesion(const AdministradorGestion &);
    Sesion sesion;
    QString errorConsulta;
    QVector<AdministradorGestion> registros;
    QVector<int> orden;   // Índices que coinciden con la búsqueda; tu sesión va primero.
    QLineEdit *buscar;
    QPushButton *actualizar,*agregar;
    QLabel *estado,*contador,*avisoFolio;
    MensajeVacio *vacio;
    bool cargado=false;
    ListaFilas *lista;
    Paginacion pie;
    int pagina=0;
    int porResaltar=0; // Entrega B: administrador recién creado que se resalta al aparecer en la lista.
};
