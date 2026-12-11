#pragma once
#include "SelectorDesplegable.h"
#include "Acceso.h"
#include "Simulador.h"
#include <QSqlQuery>
#include <QVariant>
#include "FondoAcceso.h"
#include "MarcaFinancionanti.h"
#include "CampoContrasena.h"
#include "CampoNacimiento.h"
#include "EditarPerfil.h"
#include "ActividadAdministrativa.h"
#include "FiltrosClientes.h"
#include "GestionClientes.h"
#include "GestionAdministradores.h"
#include "GestionApelaciones.h"
#include <algorithm>
#include <QCryptographicHash>
#include <QDialog>
#include <QPushButton>
#include <QButtonGroup>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QComboBox>
#include <QDateEdit>
#include <QCalendarWidget>
#include <QTextCharFormat>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QTextEdit>
#include <QScrollArea>
#include <QGridLayout>
#include <QRandomGenerator>
#include <functional>
#include <QRegularExpression>
#include <QLocale>

#include "AvatarUsuario.h"
#include "FotoPerfil.h"
#include "EstructuraPanel.h"
#include "PantallaApariencia.h"

// Panel administrativo conectado a MySQL.
class PanelAdministrador : public QWidget {
public:
    std::function<void()> salir;
    PanelAdministrador(QSqlDatabase base, const Sesion &sesion, QWidget *parent=nullptr):QWidget(parent),bd(base),sesionActual(sesion) {
        setObjectName("dashboard");
        auto *raiz=new QHBoxLayout(this); raiz->setContentsMargins(0,0,0,0); raiz->setSpacing(0);
        auto *lateral=new QFrame; lateral->setObjectName("sidebar");
        auto *menu=new QVBoxLayout(lateral); menu->setContentsMargins(16,24,16,20); menu->setSpacing(Espacio::s);
        // Misma barra que el cliente: marca con eslogan, apartados con icono y el usuario al pie.
        marcaLateral(menu,logoFinancionanti(56)); menu->addSpacing(Espacio::l);
        menu->addWidget(label("ADMINISTRACIÓN","eyebrow"));
        auto *navegacion=new QButtonGroup(this);
        navegacion->setExclusive(true);
        const QStringList apartados={"Clientes","Administradores","Apelaciones","Actividad administrativa","Apariencia"};
        for(const auto &s:apartados) {
            auto *b=botonNavegacion(menu,s=="Actividad administrativa"?"Actividad":s,iconosApartados[apartados.indexOf(s)]);
            navegacion->addButton(b); b->setChecked(s==pagina);
            connect(b,&QPushButton::clicked,this,[this,s](){ if(pagina!=s) { pagina=s; render(); } });
        }
        new IndicadorNavegacion(navegacion,lateral);
        menu->addStretch();
        const BloqueUsuario usuario=bloqueUsuario(menu,"Administrador");
        avatarLateral=usuario.avatar;saludoLateral=usuario.saludo;saludoLateral->setText("Bienvenido, Enrique");
        connect(usuario.salir,&QPushButton::clicked,this,[this](){sesionActual={};if(salir)salir();});
        raiz->addWidget(new MenuLateral(lateral, this));
        // Barra superior equivalente a la del cliente: ruta del apartado y distintivo.
        auto *cuerpo=new QVBoxLayout;cuerpo->setSpacing(0);
        auto *barra=new QFrame;barra->setObjectName("topbar");auto *filaBarra=new QHBoxLayout(barra);filaBarra->setContentsMargins(28,12,28,12);
        ruta=label("","muted");ruta->setWordWrap(false);filaBarra->addWidget(ruta);filaBarra->addStretch();
        auto *distintivo=label("PANEL ADMINISTRATIVO","badge");distintivo->setWordWrap(false);filaBarra->addWidget(distintivo);
        cuerpo->addWidget(barra);
        scroll=new QScrollArea; scroll->setWidgetResizable(true); cuerpo->addWidget(scroll,1); raiz->addLayout(cuerpo,1); render();
    }
private:
    QSqlDatabase bd;
    Sesion sesionActual;
    AvatarCliente *avatarLateral;QLabel *saludoLateral;
    QScrollArea *scroll; QLabel *ruta; QString pagina="Clientes";
    // Icono de cada apartado: el mismo en la barra lateral y en el encabezado de la página.
    static constexpr int iconosApartados[5]={20,12,21,22,25};
    static QLabel *label(const QString &s,const char *tipo="") {auto *l=new QLabel(s);l->setTextFormat(Qt::PlainText);l->setWordWrap(true);l->setObjectName(tipo);return l;}
    static QPushButton *button(const QString &s,QBoxLayout *l) {auto *b=new QPushButton(s);b->setCursor(Qt::PointingHandCursor);l->addWidget(b);return b;}
    static QVBoxLayout *card(QBoxLayout *l) {auto *f=new QFrame;f->setObjectName("card");auto *c=new QVBoxLayout(f);c->setContentsMargins(20,16,20,16);c->setSpacing(12);l->addWidget(f);return c;}
    void render() {
        avatarLateral->setFoto(QPixmap(sesionActual.fotoRuta));avatarLateral->setIniciales(sesionActual.nombre,sesionActual.paterno);saludoLateral->setText("Bienvenido, "+sesionActual.nombre);
        auto *viejo=scroll->takeWidget(); if(viejo)viejo->deleteLater();
        if(pagina=="Apariencia") {
            ruta->setText("Administración  /  Apariencia");
            auto *apariencia=new PantallaApariencia;scroll->setWidget(apariencia);entradaSuave(apariencia);return;
        }
        auto *f=new FondoAcceso; auto *l=columnaCentrada(f);scroll->setWidget(f);
        // Encabezado único (EstructuraPanel.h). Administradores arma el suyo para colocar sus acciones.
        const QStringList paginas={"Clientes","Administradores","Apelaciones","Actividad administrativa"};
        const QStringList categorias={"CLIENTES","ADMINISTRADORES","APELACIONES","ACTIVIDAD"};
        const QStringList descripciones={"Consulta, filtra y gestiona las cuentas de clientes y sus simulaciones.",
            "Equipo de administración · Mismos permisos para todas las cuentas.",
            "Revisa las solicitudes y comunica una resolución al cliente.",
            "Historial compartido · Disponible para todos los administradores."};
        const int indice=qMax(0,paginas.indexOf(pagina));
        ruta->setText("Administración  /  "+(indice==3?QString("Actividad"):pagina));
        if(pagina!="Administradores")encabezadoPagina(l,categorias[indice],pagina,descripciones[indice],iconosApartados[indice]);

        if(pagina=="Clientes") {
            l->addWidget(new GestionClientes(sesionActual),1);
        } else if(pagina=="Administradores") {
            auto *gestion=new GestionAdministradores(sesionActual);l->addWidget(gestion,1);
            connect(gestion,&GestionAdministradores::perfilSesionActualizado,this,[this](const Sesion &s){sesionActual=s;avatarLateral->cambiarFoto(QPixmap(s.fotoRuta));avatarLateral->setIniciales(s.nombre,s.paterno);saludoLateral->setText("Bienvenido, "+s.nombre);});
        } else if(pagina=="Actividad administrativa") {
            l->addWidget(new ActividadAdministrativa(sesionActual),1);
        } else {
            l->addWidget(new GestionApelaciones(sesionActual),1);
        } l->addStretch();
        entradaSuave(f);
    }
};
