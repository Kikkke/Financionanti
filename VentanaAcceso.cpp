#include "VentanaAcceso.h"
#include "PantallaLogin.h"
#include "PantallaRegistro.h"
#include "PantallaCodigo.h"
#include "PantallaRestablecer.h"
#include "PantallaApariencia.h"
#include "ComponentesVisuales.h"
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
    ajustarVentana(this, 1180, 820);
    setMinimumSize(760, 520);

    auto *pantallas = new QStackedWidget(this);
    auto *acceso = new FondoAcceso;
    acceso->setObjectName("access");
    auto *fila = new QHBoxLayout(acceso);
    fila->setContentsMargins(48, 24, 48, 24);
    fila->setSpacing(44);
    marca = new QFrame;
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
    auto *codigo = new PantallaCodigo;
    formularios->addWidget(registro);
    formularios->addWidget(codigo);
    auto *restablecer = new PantallaRestablecer;
    formularios->addWidget(restablecer);
    // Nada de lo escrito en el acceso debe quedar para la siguiente persona.
    auto limpiarAcceso=[=]() { login->limpiar(); registro->limpiar(); codigo->limpiar(); restablecer->limpiar(); };
    auto *tarjeta = new QFrame;
    tarjeta->setObjectName("authCard");
    alCambiarApariencia(this, [this, tarjeta] { tarjeta->setMaximumWidth(medida(470)); acomodar(); });
    auto *tarjetaLayout = new QGridLayout(tarjeta);
    tarjetaLayout->setContentsMargins(28, 20, 28, 20);
    tarjetaLayout->addWidget(formularios, 0, 0);
    // La apariencia también se puede cambiar antes de entrar. Comparte la celda con los formularios:
    // así queda en la esquina de todos sin quitarles espacio.
    auto *paleta = new QPushButton;
    paleta->setObjectName("aparienciaAcceso");
    paleta->setAccessibleName("Apariencia");
    paleta->setToolTip("Cambiar la apariencia");
    paleta->setCursor(Qt::PointingHandCursor);
    paleta->setFixedSize(42, 42);
    paleta->setIconSize(QSize(24, 24));
    alCambiarApariencia(paleta, [paleta] {
        QPixmap dibujo(96, 96);
        dibujo.fill(Qt::transparent);
        QPainter p(&dibujo);
        p.setRenderHint(QPainter::Antialiasing);
        p.scale(2.4, 2.4);
        dibujarIcono(p, 25, colorTema("acento"), 2.4);
        p.end();
        paleta->setIcon(QIcon(dibujo));
    });
    auto *esquina = new QHBoxLayout;
    esquina->setContentsMargins(0, 4, 11, 0); // Alineada con los campos y sin tapar la barra de desplazamiento.
    esquina->addWidget(paleta);
    tarjetaLayout->addLayout(esquina, 0, 0, Qt::AlignTop | Qt::AlignRight);
    for (auto *titulo : formularios->findChildren<QLabel *>("title"))
        titulo->setContentsMargins(0, 0, 54, 0); // Los títulos largos no pasan por debajo del botón.
    connect(paleta, &QPushButton::clicked, this, [this] { abrirApariencia(this); });
    fila->addWidget(tarjeta, 1);
    auto *areaAcceso = new QScrollArea;
    areaAcceso->setWidgetResizable(true);
    areaAcceso->setFocusPolicy(Qt::NoFocus); // El primer campo recibe el cursor.
    areaAcceso->setWidget(acceso);
    pantallas->addWidget(areaAcceso);
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0,0,0,0);
    layout->addWidget(pantallas);

    // Opcional 18: al cerrar sesión, el panel se desvanece sobre la pantalla de acceso.
    auto salir=[=]() { fundidoAlCambiar(pantallas,[=]() {
        sesion={};
        pantallas->setCurrentWidget(areaAcceso);
        while(pantallas->count()>1) {
            auto *anterior=pantallas->widget(1);
            pantallas->removeWidget(anterior);
            anterior->deleteLater();
        }
        limpiarAcceso();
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
        limpiarAcceso();
    };
    // Verificación en dos pasos: solo la pantalla del código entrega una sesión.
    auto pedirCodigo=[=](QWidget *origen,const PeticionCodigo &peticion) {
        origenCodigo=origen;
        codigo->abrir(peticion); formularios->setCurrentWidget(codigo); entradaLateral(codigo,32);
    };
    connect(login,&PantallaLogin::codigoSolicitado,this,[=](const PeticionCodigo &p) { pedirCodigo(login,p); });
    connect(registro,&PantallaRegistro::codigoSolicitado,this,[=](const PeticionCodigo &p) { pedirCodigo(registro,p); });
    connect(codigo,&PantallaCodigo::volverSolicitado,this,[=]() {
        codigo->limpiar(); formularios->setCurrentWidget(origenCodigo); entradaLateral(origenCodigo,-32);
    });
    connect(codigo,&PantallaCodigo::accesoCompletado,this,entrar);
    // Restablecer contraseña: correo, código, contraseña nueva y de vuelta al inicio de sesión.
    connect(login,&PantallaLogin::olvidoSolicitado,this,[=](const QString &correo) {
        login->limpiar(); restablecer->abrir(correo); formularios->setCurrentWidget(restablecer); entradaLateral(restablecer,32);
    });
    connect(restablecer,&PantallaRestablecer::codigoSolicitado,this,[=](const PeticionCodigo &p) { pedirCodigo(restablecer,p); });
    connect(restablecer,&PantallaRestablecer::claveSolicitada,this,[=]() {
        formularios->setCurrentWidget(restablecer); entradaLateral(restablecer,32);
    });
    auto volverAlLogin=[=](const QString &correo) {
        limpiarAcceso(); formularios->setCurrentWidget(login); login->escribirCorreo(correo); entradaLateral(login,-32);
    };
    connect(restablecer,&PantallaRestablecer::volverSolicitado,this,[=]() { volverAlLogin({}); });
    connect(restablecer,&PantallaRestablecer::claveCambiada,this,[=](const QString &correo) {
        volverAlLogin(correo); avisoBreve(this,"Tu contraseña se cambió. Ya puedes iniciar sesión.");
    });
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

// Si la ilustración no cabe junto al formulario, se oculta.
void VentanaAcceso::acomodar()
{
    const QSize necesita = marca->minimumSizeHint() + QSize(medida(400) + 140, 48);
    marca->setVisible(width() >= necesita.width() && height() >= necesita.height());
}

void VentanaAcceso::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    acomodar();
}
