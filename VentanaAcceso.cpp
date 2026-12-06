#include "VentanaAcceso.h"
#include "PantallaLogin.h"
#include "PantallaRegistro.h"
#include "PanelPrincipal.h"
#include "PanelAdministrador.h"
#include "GestionApelaciones.h"
#include "FondoAcceso.h"
#include "MarcaFinancionanti.h"
#include "Animaciones.h"

#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QSqlQuery>
#include <QVariant>
#include <QFrame>
#include <QStackedWidget>
#include <QScrollArea>
#include <QVBoxLayout>

VentanaAcceso::VentanaAcceso(QSqlDatabase base, QWidget *parent) : QWidget(parent)
{
    setWindowTitle(tr("FinancionantiMex — Simulador de préstamos"));
    setWindowIcon(iconoFinancionanti());
    resize(1180, 820);
    setMinimumSize(920, 700);

    auto *pantallas = new QStackedWidget(this);
    auto *acceso = new FondoAcceso;
    acceso->setObjectName("access");
    auto *fila = new QHBoxLayout(acceso);
    fila->setContentsMargins(48, 24, 48, 24);
    fila->setSpacing(44);
    auto *marca = new QFrame;
    marca->setObjectName("illustration");
    auto *presentacion = new QVBoxLayout(marca);
    presentacion->setContentsMargins(12, 24, 12, 24);
    auto *identidad = new QHBoxLayout;
    identidad->setSpacing(12);
    identidad->addWidget(logoFinancionanti(68));
    auto *nombre = new QLabel("FinancionantiMex");
    nombre->setObjectName("brandAccess");
    identidad->addWidget(nombre, 1);
    presentacion->addLayout(identidad);
    presentacion->addWidget(new IlustracionAcceso, 1);
    auto *mensaje = new QLabel("Una forma impresionanti\nde obtener un préstamo");
    mensaje->setObjectName("brandSlogan");
    mensaje->setWordWrap(true);
    presentacion->addWidget(mensaje);
    auto *detalle = new QLabel("Explora tus pagos y compara opciones con claridad.");
    detalle->setWordWrap(true);
    detalle->setObjectName("muted");
    presentacion->addWidget(detalle);
    presentacion->addSpacing(24);
    presentacion->addWidget(new QLabel("SIMULADOR DE PRÉSTAMOS  /  MXN"));
    fila->addWidget(marca, 1);
    auto *formularios = new QStackedWidget;
    formularios->setObjectName("authStack");
    auto *login = new PantallaLogin;
    auto *registro = new PantallaRegistro;
    formularios->addWidget(login);
    formularios->addWidget(registro);
    auto *tarjeta = new QFrame;
    tarjeta->setObjectName("authCard");
    tarjeta->setMaximumWidth(470);
    auto *tarjetaLayout = new QVBoxLayout(tarjeta);
    tarjetaLayout->setContentsMargins(28, 20, 28, 20);
    tarjetaLayout->addWidget(formularios);
    fila->addWidget(tarjeta, 1);
    pantallas->addWidget(acceso);
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0,0,0,0);
    layout->addWidget(pantallas);

    // Opcional 18: al cerrar sesión, el panel se desvanece sobre la pantalla de acceso.
    auto salir=[=]() { fundidoAlCambiar(pantallas,[=]() {
        sesion={};
        pantallas->setCurrentWidget(acceso);
        while(pantallas->count()>1) {
            auto *anterior=pantallas->widget(1);
            pantallas->removeWidget(anterior);
            anterior->deleteLater();
        }
        login->limpiar(); registro->limpiar();
        formularios->setCurrentWidget(login);
    }); };
    auto entrar=[=](const Sesion &autenticada) {
        if(!autenticada.valida()) return;
        sesion=autenticada;
        QWidget *destino=nullptr;
        if(sesion.restringida) {
            auto *fondo=new FondoAcceso;
            // Columna centrada del mismo ancho que GestionApelaciones, encabezada por la marca.
            auto *l=columnaCentrada(fondo,32,1100);
            auto *marcaRestringida=new QHBoxLayout;marcaRestringida->setSpacing(12);
            marcaRestringida->addWidget(logoFinancionanti(48));
            auto *nombreRestringida=new QLabel("FinancionantiMex");nombreRestringida->setObjectName("brandAccess");
            marcaRestringida->addWidget(nombreRestringida);marcaRestringida->addStretch();l->addLayout(marcaRestringida);
            auto *apelaciones=new GestionApelaciones(sesion);l->addWidget(apelaciones);
            connect(apelaciones,&GestionApelaciones::salirSolicitado,this,salir);
            auto *desplazamiento=new QScrollArea;
            desplazamiento->setWidgetResizable(true);
            desplazamiento->setWidget(fondo);
            destino=desplazamiento;
        } else if(sesion.rol==Rol::Administrador) {
            auto *admin=new PanelAdministrador(base,sesion);
            admin->salir=salir;
            destino=admin;
        } else {
            auto *panel=new PanelPrincipal;
            panel->sesionActual=sesion;
            panel->cargarPerfilSesion(sesion.nombre,sesion.paterno,sesion.materno,sesion.correo,sesion.nacimiento);
            connect(panel,&PanelPrincipal::salirSolicitado,this,salir);
            destino=panel;
        }
        pantallas->addWidget(destino);
        pantallas->setCurrentWidget(destino);
    };
    connect(login,&PantallaLogin::accesoCompletado,this,entrar);
    connect(registro,&PantallaRegistro::accesoCompletado,this,entrar);
    // Entrega B: crear cuenta entra desde la derecha; volver al inicio de sesión, desde la izquierda.
    connect(login,&PantallaLogin::crearCuentaSolicitada,this,[=]() {
        login->limpiar(); registro->limpiar(); formularios->setCurrentWidget(registro); entradaLateral(registro,32);
    });
    connect(registro,&PantallaRegistro::volverSolicitado,this,[=]() {
        registro->limpiar(); login->limpiar(); formularios->setCurrentWidget(login); entradaLateral(login,-32);
    });
    // Entrega B: al abrir la aplicación, la tarjeta de acceso aparece con un fundido y una leve subida.
    entradaSuave(tarjeta,16,280);
}
