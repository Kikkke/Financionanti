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

// Ícono de 64 × 64 para el encabezado de cada apartado administrativo. Ocupa el lugar
// de las ilustraciones del panel del cliente y se dibuja con la misma paleta cobre.
class IconoAdministracion : public QWidget {
public:
    explicit IconoAdministracion(int tipo, QWidget *parent=nullptr):QWidget(parent),tipo(tipo) {
        setObjectName("assetIllustration");setFixedSize(64,64);setAttribute(Qt::WA_TransparentForMouseEvents);
    }
protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(QColor("#49362e"),1));p.setBrush(QColor("#1d1819"));
        p.drawRoundedRect(QRectF(0.5,0.5,63,63),14,14);
        p.translate(12,12);
        p.setPen(QPen(QColor("#ed916f"),1.9,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));p.setBrush(Qt::NoBrush);
        switch(tipo) {
        case 0: // Clientes: dos personas.
            p.drawEllipse(QRectF(7,8,11,11));p.drawArc(QRectF(3,22,19,16),0,180*16);
            p.drawEllipse(QRectF(22,10,9,9));p.drawArc(QRectF(19,23,16,13),0,180*16);break;
        case 1: { // Administradores: escudo con marca.
            QPainterPath escudo;escudo.moveTo(20,4);escudo.lineTo(33,9);escudo.lineTo(33,19);
            escudo.cubicTo(33,28,27,33,20,36);escudo.cubicTo(13,33,7,28,7,19);escudo.lineTo(7,9);escudo.closeSubpath();
            p.drawPath(escudo);p.drawPolyline(QPolygonF{QPointF(14,20),QPointF(18,25),QPointF(26,15)});break; }
        case 2: // Apelaciones: globo de diálogo.
            p.drawRoundedRect(QRectF(5,7,30,20),4,4);p.drawPolyline(QPolygonF{QPointF(12,27),QPointF(10,34),QPointF(19,27)});
            p.drawLine(11,14,29,14);p.drawLine(11,20,23,20);break;
        default: // Actividad: registro con renglones.
            p.drawRoundedRect(QRectF(8,4,24,32),3,3);p.drawLine(14,4,14,2);p.drawLine(26,4,26,2);
            for(int y:{13,20,27}){p.drawPoint(QPointF(13,y));p.drawLine(17,y,27,y);}break;
        }
    }
private:
    int tipo;
};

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
    static QLabel *label(const QString &s,const char *tipo="") {auto *l=new QLabel(s);l->setTextFormat(Qt::PlainText);l->setWordWrap(true);l->setObjectName(tipo);return l;}
    static QPushButton *button(const QString &s,QBoxLayout *l) {auto *b=new QPushButton(s);b->setCursor(Qt::PointingHandCursor);l->addWidget(b);return b;}
    static QVBoxLayout *card(QBoxLayout *l) {auto *f=new QFrame;f->setObjectName("card");auto *c=new QVBoxLayout(f);c->setContentsMargins(20,16,20,16);c->setSpacing(12);l->addWidget(f);return c;}
    void render() {
        avatarLateral->setFoto(QPixmap(sesionActual.fotoRuta));saludoLateral->setText("Bienvenido, "+sesionActual.nombre);
        auto *viejo=scroll->takeWidget(); if(viejo)viejo->deleteLater();
        auto *f=new FondoAcceso; auto *l=columnaCentrada(f);scroll->setWidget(f);
        // Encabezado con la misma estructura que el cliente: categoría, título, descripción e ícono.
        const QStringList paginas={"Clientes","Administradores","Apelaciones","Actividad administrativa"};
        const QStringList categorias={"CLIENTES","ADMINISTRADORES","APELACIONES","ACTIVIDAD"};
        const QStringList descripciones={"Consulta, filtra y gestiona las cuentas de clientes y sus simulaciones.",
            "Equipo de administración · Mismos permisos para todas las cuentas.",
            "Revisa las solicitudes y comunica una resolución al cliente.",
            "Historial compartido · Disponible para todos los administradores."};
        const int indice=qMax(0,paginas.indexOf(pagina));
        ruta->setText("Administración  /  "+(indice==3?QString("Actividad"):pagina));
        auto *cabecera=new QHBoxLayout;auto *titulos=new QVBoxLayout;titulos->setSpacing(12);
        auto *categoria=label(categorias[indice],"eyebrow");categoria->setWordWrap(false);titulos->addWidget(categoria);
        titulos->addWidget(label(pagina,"title"));titulos->addWidget(label(descripciones[indice],"muted"));
        cabecera->addLayout(titulos,1);cabecera->addWidget(new IconoAdministracion(indice),0,Qt::AlignTop);l->addLayout(cabecera);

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
