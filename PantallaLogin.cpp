#include "PantallaLogin.h"
#include "CampoContrasena.h"
#include "TareaAcceso.h"
#include "Animaciones.h"
#include <QInputDialog>
#include <QDialogButtonBox>
#include "Presentacion.h"

#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

PantallaLogin::PantallaLogin(QWidget *parent) : QWidget(parent)
{
    auto *layout = columnaDesplazable(this);
    layout->setSpacing(14);
    layout->addStretch();
    auto *titulo = new QLabel(tr("Bienvenido de nuevo"), this);
    titulo->setObjectName("title");
    titulo->setWordWrap(true);
    layout->addWidget(titulo);
    auto *subtitulo = new QLabel(tr("Explora y compara tus opciones de préstamo."), this);
    subtitulo->setObjectName("muted");
    subtitulo->setWordWrap(true);
    layout->addWidget(subtitulo);

    auto *correo = new QLineEdit(this);
    auto *contrasena = new QLineEdit(this);
    correo->setPlaceholderText("tu@correo.com");
    contrasena->setPlaceholderText(tr("Tu contraseña"));
    agregarVisibilidad(contrasena);

    auto *formulario = new QFormLayout;
    formulario->setRowWrapPolicy(QFormLayout::WrapAllRows);
    formulario->setSpacing(6); // Fase 3: mismo espacio entre etiqueta y campo que en el registro
    formulario->addRow(tr("&Correo electrónico"), correo);
    formulario->addRow(tr("C&ontraseña"), contrasena);
    layout->addLayout(formulario);
    auto *olvido = new QPushButton(tr("¿Olvidaste tu contraseña?"), this);
    olvido->setObjectName("link");
    layout->addWidget(olvido, 0, Qt::AlignRight);
    connect(olvido, &QPushButton::clicked, this, [=]() { emit olvidoSolicitado(correo->text().trimmed()); });

    correo->setObjectName("correoLogin");
    contrasena->setObjectName("claveLogin");
    correo->setMaxLength(254);
    auto *error = new QLabel;
    error->setObjectName("passwordHint");
    error->setWordWrap(true);
    error->setTextFormat(Qt::PlainText);
    layout->addWidget(error);
    auto *iniciarSesion = new QPushButton(tr("Iniciar sesión"), this);
    iniciarSesion->setObjectName("primary");
    auto enviar = [=]() {
        const QString email=correo->text(), clave=contrasena->text();
        if(email.trimmed().isEmpty() || clave.isEmpty()) { error->setText("Introduce tu correo y contraseña."); sacudir(email.trimmed().isEmpty()?static_cast<QWidget*>(correo):contrasena); return; }
        error->setText("Verificando credenciales…");
        // Paso final, con o sin folio: pasar a la pantalla del código o mostrar el error.
        auto pedirCodigo=[=](const ResultadoAcceso &r,const QString &folio) {
            contrasena->clear();
            if(!r.requiereCodigo) { error->setText(r.error); sacudir(contrasena); return; }
            error->clear();
            PeticionCodigo peticion;
            peticion.correo=email.trimmed(); peticion.explicacion="Para iniciar sesión, escribe el código de 6 dígitos que enviamos a:"; peticion.codigo=r.codigo;
            peticion.reenviar=[=](ServicioAcceso &servicio){return servicio.iniciarIngreso(email,clave,folio);};
            peticion.confirmar=[=](ServicioAcceso &servicio,int id,const QString &codigo){return servicio.ingresar(email,clave,folio,id,codigo);};
            emit codigoSolicitado(peticion);
        };
        ejecutarAcceso(this,[email,clave](ServicioAcceso &servicio){return servicio.iniciarIngreso(email,clave);},
            [=](ResultadoAcceso r) {
                if(r.requiereFolio) {
                    // Mismo ojito que la contraseña para revisar el folio antes de confirmarlo.
                    // Hijo de la ventana: dentro de la tarjeta heredaría las reglas authStack/authCard.
                    QInputDialog pedir(window());
                    pedir.setObjectName("folioLogin");
                    pedir.setWindowTitle("Folio administrativo");
                    pedir.setLabelText("Introduce el folio de tu cuenta para completar el acceso.");
                    pedir.setTextEchoMode(QLineEdit::Password);
                    pedir.setOkButtonText("Confirmar");
                    pedir.setCancelButtonText("Cancelar");
                    if(auto *campo=pedir.findChild<QLineEdit*>()) { campo->setMaxLength(13); campo->setPlaceholderText("Folio de tu cuenta"); agregarVisibilidad(campo); }
                    if(auto *botones=pedir.findChild<QDialogButtonBox*>()) usarRol(botones->button(QDialogButtonBox::Ok),"principal");
                    const bool ok=pedir.exec()==QDialog::Accepted;
                    const QString folio=pedir.textValue();
                    if(!ok || folio.trimmed().isEmpty()) { contrasena->clear(); error->clear(); return; }
                    error->setText("Validando acceso administrativo…");
                    ejecutarAcceso(this,[email,clave,folio](ServicioAcceso &servicio){return servicio.iniciarIngreso(email,clave,folio);},
                        [=](ResultadoAcceso resultado) { pedirCodigo(resultado,folio); });
                    // El círculo se retira solo cuando la pantalla vuelve a habilitarse.
                    marcarOcupado(iniciarSesion,true);
                } else {
                    pedirCodigo(r,{});
                }
            });
        marcarOcupado(iniciarSesion,true);
    };
    connect(iniciarSesion,&QPushButton::clicked,this,enviar);
    connect(contrasena,&QLineEdit::returnPressed,this,enviar);
    connect(correo,&QLineEdit::returnPressed,this,enviar);
    layout->addWidget(iniciarSesion);
    // Con Tab, de la contraseña se llega primero al botón principal.
    setTabOrder(contrasena, iniciarSesion);
    setTabOrder(iniciarSesion, olvido);

    layout->addWidget(new QLabel(tr("¿No tienes una cuenta?"), this));
    auto *crearCuenta = new QPushButton(tr("Crear cuenta"), this);
    crearCuenta->setObjectName("link");
    layout->addWidget(crearCuenta);
    connect(crearCuenta, &QPushButton::clicked,
            this, &PantallaLogin::crearCuentaSolicitada);

    layout->addWidget(new QLabel(":)",this));
    restablecer=[=]() {
        correo->clear(); contrasena->clear(); error->clear();
        for(auto *accion:contrasena->actions()) if(accion->isCheckable()) accion->setChecked(false);
    };
    layout->addStretch();
}

void PantallaLogin::escribirCorreo(const QString &correo)
{
    findChild<QLineEdit *>("correoLogin")->setText(correo);
    // El cursor queda en lo que falta por escribir.
    findChild<QLineEdit *>(correo.isEmpty() ? "correoLogin" : "claveLogin")->setFocus();
}
