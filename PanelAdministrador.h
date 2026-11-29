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

// Panel administrativo conectado a MySQL.
class PanelAdministrador : public QWidget {
public:
    std::function<void()> salir;
    PanelAdministrador(QSqlDatabase base, const Sesion &sesion, QWidget *parent=nullptr):QWidget(parent),bd(base),sesionActual(sesion) {
        setObjectName("dashboard");
        auto *raiz=new QHBoxLayout(this); raiz->setContentsMargins(0,0,0,0); raiz->setSpacing(0);
        auto *lateral=new QFrame; lateral->setObjectName("sidebar"); lateral->setFixedWidth(206);
        auto *menu=new QVBoxLayout(lateral); menu->setContentsMargins(16,24,16,20); menu->setSpacing(12);
        menu->addWidget(logoFinancionanti(64)); menu->addWidget(label("FinancionantiMex","brandSidebar"));
        avatarLateral=new AvatarCliente;avatarLateral->setFixedSize(56,56);menu->addWidget(avatarLateral);
        saludoLateral=label("Bienvenido, Enrique","section");menu->addWidget(saludoLateral); menu->addWidget(label("ADMINISTRACIÓN","eyebrow"));
        auto *navegacion=new QButtonGroup(this);
        navegacion->setExclusive(true);
        for(const auto &s:QStringList{"Clientes","Administradores","Apelaciones","Actividad administrativa"}) {
            auto *b=button(s=="Actividad administrativa"?"Actividad":s,menu); b->setCheckable(true);
            navegacion->addButton(b); b->setChecked(s==pagina);
            connect(b,&QPushButton::clicked,this,[this,s](){ if(pagina!=s) { pagina=s; render(); } });
        }
        menu->addStretch();
        connect(button("Cerrar sesión",menu),&QPushButton::clicked,this,[this](){sesionActual={};if(salir)salir();});
        raiz->addWidget(lateral);
        scroll=new QScrollArea; scroll->setWidgetResizable(true); raiz->addWidget(scroll,1); render();
    }
private:
    QSqlDatabase bd;
    Sesion sesionActual;
    AvatarCliente *avatarLateral;QLabel *saludoLateral;
    QScrollArea *scroll; QString pagina="Clientes";
    static QLabel *label(const QString &s,const char *tipo="") {auto *l=new QLabel(s);l->setTextFormat(Qt::PlainText);l->setWordWrap(true);l->setObjectName(tipo);return l;}
    static QPushButton *button(const QString &s,QBoxLayout *l) {auto *b=new QPushButton(s);b->setCursor(Qt::PointingHandCursor);l->addWidget(b);return b;}
    static QVBoxLayout *card(QBoxLayout *l) {auto *f=new QFrame;f->setObjectName("card");auto *c=new QVBoxLayout(f);c->setContentsMargins(20,16,20,16);c->setSpacing(12);l->addWidget(f);return c;}
    void render() {
        avatarLateral->setFoto(QPixmap(sesionActual.fotoRuta));saludoLateral->setText("Bienvenido, "+sesionActual.nombre);
        auto *viejo=scroll->takeWidget(); if(viejo)viejo->deleteLater();
        auto *f=new FondoAcceso; auto *l=new QVBoxLayout(f);l->setContentsMargins(24,24,24,24);l->setSpacing(16);scroll->setWidget(f);
        l->addWidget(label("ADMINISTRACIÓN / "+pagina,"eyebrow"));l->addWidget(label(pagina,"title"));

        if(pagina=="Clientes") {
            l->addWidget(new GestionClientes(sesionActual),1);
        } else if(pagina=="Administradores") {
            auto *gestion=new GestionAdministradores(sesionActual);l->addWidget(gestion,1);
            connect(gestion,&GestionAdministradores::perfilSesionActualizado,this,[this](const Sesion &s){sesionActual=s;avatarLateral->setFoto(QPixmap(s.fotoRuta));saludoLateral->setText("Bienvenido, "+s.nombre);});
        } else if(pagina=="Actividad administrativa") {
            l->addWidget(new ActividadAdministrativa(sesionActual),1);
        } else {
            l->addWidget(new GestionApelaciones(sesionActual),1);
        } l->addStretch();
    }
};
