#pragma once
#include "ServicioApelaciones.h"
#include <QWidget>
class QLineEdit;class QTextEdit;class QLabel;class QPushButton;class QComboBox;class QVBoxLayout;
class MensajeVacio;
class GestionApelaciones:public QWidget {
    Q_OBJECT
public:
    explicit GestionApelaciones(const Sesion &,QWidget *parent=nullptr);
    void recargar();
signals:
    void salirSolicitado();
private:
    Sesion sesion;
    ResultadoApelaciones datos;
    QLineEdit *buscar=nullptr;
    QComboBox *filtro=nullptr;
    QTextEdit *mensaje=nullptr;
    QPushButton *enviar=nullptr;
    QLabel *estado,*resumen,*suspension=nullptr;
    QLabel *contadores[4]{};
    QLabel *estadoCuenta=nullptr;
    QWidget *conteos=nullptr;
    MensajeVacio *vacio;
    QVBoxLayout *lista;
    void mostrar();
    void resolver(const ApelacionGuardada &,bool aprobar);
};
