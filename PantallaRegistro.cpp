#include "PantallaRegistro.h"
#include "CampoContrasena.h"
#include "CampoNacimiento.h"
#include "CamposNombre.h"
#include "TerminosRegistro.h"
#include "TareaAcceso.h"
#include "Animaciones.h"
#include <QCheckBox>
#include <QMessageBox>
#include <QScrollArea>
#include <QRegularExpressionValidator>

#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

// Intercepta tanto el clic como la barra espaciadora antes de cambiar el estado.
class CasillaTerminos : public QCheckBox {
public:
    using QCheckBox::QCheckBox;
    bool lecturaCompletada=false;
protected:
    void nextCheckState() override {
        if(!lecturaCompletada){
            QMessageBox::warning(this,"Lee los términos y condiciones",
                "Antes de aceptar, debes leer los términos y condiciones. Pulsa «Leer términos y condiciones», desplázate hasta el final del documento y vuelve al registro.");
            return;
        }
        QCheckBox::nextCheckState();
    }
};

PantallaRegistro::PantallaRegistro(QWidget *parent) : QWidget(parent)
{
    auto *raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(0,0,0,0);
    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setStyleSheet("QScrollArea { background:transparent; border:none; } QScrollArea > QWidget > QWidget { background:transparent; }");
    auto *contenido = new QWidget;
    // Nombre usado por Tema.h para compactar solo el registro, sin alterar el login.
    contenido->setObjectName("registroContenido");
    auto *layout = new QVBoxLayout(contenido);
    layout->setContentsMargins(8,8,12,8);
    layout->setSizeConstraint(QLayout::SetMinimumSize);
    scroll->setWidget(contenido);
    raiz->addWidget(scroll);
    layout->setSpacing(8);
    layout->addStretch();
    auto *titulo = new QLabel(tr("Crea tu cuenta"), this);
    titulo->setObjectName("title");
    titulo->setWordWrap(true);
    layout->addWidget(titulo);
    auto *nombre = new QLineEdit(this);
    auto *paterno = new QLineEdit(this);
    auto *materno = new QLineEdit(this);
    auto *correo = new QLineEdit(this);
    auto *contrasena = new QLineEdit(this);
    auto *confirmacion = new QLineEdit(this);
    nombre->setObjectName("nombreRegistro"); paterno->setObjectName("paternoRegistro"); materno->setObjectName("maternoRegistro");
    correo->setObjectName("correoRegistro"); contrasena->setObjectName("claveRegistro"); confirmacion->setObjectName("confirmacionRegistro");
    for (auto *campo : {nombre, paterno, materno}) {
        campo->setMaxLength(40);
        campo->setValidator(new QRegularExpressionValidator(
            QRegularExpression(QStringLiteral("[\\p{L}\\p{M} ]*")), campo));
        campo->setToolTip("Solo letras y espacios; máximo 40 caracteres.");
    }
    correo->setMaxLength(254);
    nombre->setPlaceholderText(tr("Tu nombre o nombres"));
    correo->setPlaceholderText("tu@correo.com");
    contrasena->setPlaceholderText(tr("Crea una contraseña"));
    confirmacion->setPlaceholderText(tr("Repite tu contraseña"));
    agregarVisibilidad(contrasena);
    agregarVisibilidad(confirmacion);

    auto *nacimiento = crearCampoNacimiento(this);
    nacimiento->setObjectName("nacimientoRegistro");
    auto *formulario = new QFormLayout;
    formulario->setRowWrapPolicy(QFormLayout::WrapAllRows);
    formulario->setHorizontalSpacing(6);
    formulario->setVerticalSpacing(6);
    formulario->addRow(tr("&Nombre(s)"), nombre);
    agregarApellidos(formulario, paterno, materno);
    formulario->addRow(tr("&Correo electrónico"), correo);
    auto *avisoCorreo = new QLabel;
    avisoCorreo->setObjectName("passwordHint");
    avisoCorreo->setWordWrap(true);
    avisoCorreo->setTextFormat(Qt::PlainText);
    avisoCorreo->hide();
    formulario->addRow(avisoCorreo);
    connect(correo, &QLineEdit::editingFinished, this, [=]() {
        const QString error = Validaciones::correo(correo->text());
        avisoCorreo->setText(error);
        avisoCorreo->setVisible(!error.isEmpty());
    });
    connect(correo, &QLineEdit::textEdited, this, [=]() {
        if (avisoCorreo->isVisible()) {
            const QString error = Validaciones::correo(correo->text());
            avisoCorreo->setText(error);
            avisoCorreo->setVisible(!error.isEmpty());
        }
    });
    formulario->addRow(tr("Fecha de &nacimiento"), nacimiento);
    formulario->addRow(tr("C&ontraseña"), contrasena);
    formulario->addRow(tr("Con&firmar contraseña"), confirmacion);
    layout->addLayout(formulario);

    auto *coincidencia = new QLabel(this);
    coincidencia->setObjectName("passwordHint");
    coincidencia->setWordWrap(true);
    coincidencia->hide();
    layout->addWidget(coincidencia);
    // El aviso solo ocupa espacio cuando tiene texto; así el formulario cabe sin desplazarse.
    auto avisar = [coincidencia](const QString &mensaje) {
        coincidencia->setText(mensaje);
        coincidencia->setVisible(!mensaje.isEmpty());
    };
    auto revisar = [contrasena, confirmacion, avisar]() {
        avisar(confirmacion->text().isEmpty() ? QString()
            : contrasena->text() == confirmacion->text() ? "Las contraseñas coinciden."
            : "Las contraseñas no coinciden. Revisa ambos campos.");
    };
    connect(contrasena, &QLineEdit::textChanged, this, revisar);
    connect(confirmacion, &QLineEdit::textChanged, this, revisar);

    auto *verTerminos=new QPushButton("Leer términos y condiciones",this);
    verTerminos->setObjectName("link");layout->addWidget(verTerminos);
    auto *aceptar=new CasillaTerminos("He leído y acepto los términos y condiciones",this);
    aceptar->setObjectName("aceptarTerminos");
    aceptar->setText("He leído y acepto los términos\ny condiciones");
    layout->addWidget(aceptar);
    aceptar->setToolTip("Abre los términos y desplázate hasta el final para habilitar esta casilla.");
    connect(verTerminos,&QPushButton::clicked,this,[=](){if(mostrarTerminos(this))aceptar->lecturaCompletada=true;});

    auto *reglas = new QLabel("Todos los campos son obligatorios. Contraseña: 8–15 caracteres, mayúscula, minúscula, número y símbolo; sin espacios.");
    reglas->setObjectName("caption"); reglas->setWordWrap(true); layout->addWidget(reglas);
    auto *registrar = new QPushButton(tr("Crear cuenta"), this);
    registrar->setObjectName("primary");
    registrar->setEnabled(false);
    connect(aceptar,&QCheckBox::toggled,registrar,&QPushButton::setEnabled);
    connect(registrar,&QPushButton::clicked,this,[=]() {
        DatosRegistro datos{nombre->text(),paterno->text(),materno->text(),correo->text(),
            contrasena->text(),confirmacion->text(),nacimiento->date(),aceptar->lecturaCompletada,aceptar->isChecked()};
        const QString error=Validaciones::registro(datos);
        if(!error.isEmpty()) { avisar(error); return; }
        avisar("Enviando el código a tu correo…");
        // La cuenta se crea después, en la pantalla del código. Los campos se conservan por si vuelve.
        ejecutarAcceso(this,[datos](ServicioAcceso &servicio){return servicio.iniciarRegistro(datos);},
            [=](ResultadoAcceso resultado) {
                avisar(resultado.error);
                if(!resultado.requiereCodigo) return;
                PeticionCodigo peticion;
                peticion.correo=datos.correo.trimmed(); peticion.explicacion="Para crear tu cuenta, escribe el código de 6 dígitos que enviamos a:"; peticion.codigo=resultado.codigo;
                peticion.reenviar=[datos](ServicioAcceso &servicio){return servicio.iniciarRegistro(datos);};
                peticion.confirmar=[datos](ServicioAcceso &servicio,int id,const QString &codigo){return servicio.registrar(datos,id,codigo);};
                emit codigoSolicitado(peticion);
            });
    });
    ocupableAlPulsar(registrar);
    restablecer=[=]() {
        for(auto *campo:{nombre,paterno,materno,correo,contrasena,confirmacion}) campo->clear();
        for(auto *campo:{contrasena,confirmacion})
            for(auto *accion:campo->actions()) if(accion->isCheckable()) accion->setChecked(false);
        nacimiento->setDate(QDate(2000,1,1));
        aceptar->setChecked(false); aceptar->lecturaCompletada=false;
        avisoCorreo->clear(); avisoCorreo->hide();
        avisar(QString()); scroll->verticalScrollBar()->setValue(0);
    };
    layout->addWidget(registrar);

    auto *volver = new QPushButton(tr("Ya tengo una cuenta"), this);
    volver->setObjectName("link");
    layout->addWidget(volver);
    connect(volver, &QPushButton::clicked,
            this, &PantallaRegistro::volverSolicitado);

    layout->addStretch();
}
