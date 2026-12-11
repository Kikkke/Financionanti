#include "PantallaRestablecer.h"
#include "CampoContrasena.h"
#include "EstructuraPanel.h"
#include "TareaAcceso.h"
#include "Animaciones.h"

#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QStackedWidget>
#include <QTimer>
#include <QVBoxLayout>

namespace {
// Título y explicación con los que empieza cada paso.
QVBoxLayout *crearPaso(QStackedWidget *pasos, const QString &titulo, const QString &explicacion)
{
    auto *paso = new QWidget;
    auto *layout = columnaDesplazable(paso);
    layout->setSpacing(14);
    layout->addStretch();
    auto *encabezado = new QLabel(titulo);
    encabezado->setObjectName("title");
    encabezado->setWordWrap(true);
    layout->addWidget(encabezado);
    auto *texto = new QLabel(explicacion);
    texto->setObjectName("muted");
    texto->setWordWrap(true);
    layout->addWidget(texto);
    pasos->addWidget(paso);
    return layout;
}
QFormLayout *crearFormulario()
{
    auto *formulario = new QFormLayout;
    formulario->setRowWrapPolicy(QFormLayout::WrapAllRows);
    formulario->setSpacing(6);
    return formulario;
}
QLabel *crearAviso()
{
    auto *aviso = new QLabel;
    aviso->setObjectName("passwordHint");
    aviso->setWordWrap(true);
    aviso->setTextFormat(Qt::PlainText);
    return aviso;
}
QPushButton *crearBoton(const QString &texto, const char *nombre)
{
    auto *boton = new QPushButton(texto);
    boton->setObjectName(nombre);
    return boton;
}
}

PantallaRestablecer::PantallaRestablecer(QWidget *parent) : QWidget(parent)
{
    auto *raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(0, 0, 0, 0);
    auto *pasos = new QStackedWidget;
    raiz->addWidget(pasos);

    // Paso 1: a qué correo se envía el código.
    auto *layout = crearPaso(pasos, tr("¿Olvidaste tu contraseña?"),
        tr("Escribe el correo de tu cuenta. Te enviaremos un código para crear una contraseña nueva."));
    auto *correo = new QLineEdit;
    correo->setObjectName("correoRestablecer");
    correo->setMaxLength(254);
    correo->setPlaceholderText("tu@correo.com");
    auto *formulario = crearFormulario();
    formulario->addRow(tr("&Correo electrónico"), correo);
    layout->addLayout(formulario);
    auto *avisoCorreo = crearAviso();
    layout->addWidget(avisoCorreo);
    auto *enviar = crearBoton(tr("Enviar código"), "primary");
    layout->addWidget(enviar);
    auto *volver = crearBoton(tr("Volver al inicio de sesión"), "link");
    layout->addWidget(volver);
    layout->addStretch();

    // Paso 2: la contraseña nueva, cuando el código ya se comprobó.
    layout = crearPaso(pasos, tr("Crea tu contraseña nueva"), tr("Es para la cuenta:"));
    auto *cuenta = new TextoRecortado({}, "correoCodigo");
    layout->addWidget(cuenta);
    auto *clave = new QLineEdit;
    auto *confirmacion = new QLineEdit;
    clave->setObjectName("claveNueva");
    confirmacion->setObjectName("confirmacionNueva");
    clave->setPlaceholderText(tr("Crea una contraseña"));
    confirmacion->setPlaceholderText(tr("Repite tu contraseña"));
    agregarVisibilidad(clave);
    agregarVisibilidad(confirmacion);
    formulario = crearFormulario();
    formulario->addRow(tr("C&ontraseña nueva"), clave);
    formulario->addRow(tr("Con&firmar contraseña"), confirmacion);
    layout->addLayout(formulario);
    auto *avisoClave = crearAviso();
    layout->addWidget(avisoClave);
    auto *reglas = new QLabel(tr("Entre 8 y 15 caracteres, con mayúscula, minúscula, número y símbolo; sin espacios."));
    reglas->setObjectName("caption");
    reglas->setWordWrap(true);
    layout->addWidget(reglas);
    auto *guardar = crearBoton(tr("Guardar contraseña"), "primary");
    layout->addWidget(guardar);
    auto *cancelar = crearBoton(tr("Cancelar"), "link");
    layout->addWidget(cancelar);
    layout->addStretch();

    auto vaciarClaves = [=]() {
        for (auto *campo : {clave, confirmacion}) {
            campo->clear();
            for (auto *accion : campo->actions()) if (accion->isCheckable()) accion->setChecked(false);
        }
    };
    restablecer = [=]() {
        vaciarClaves();
        correo->clear(); cuenta->clear(); avisoCorreo->clear(); avisoClave->clear();
        pasos->setCurrentIndex(0);
    };
    preparar = [=](const QString &email) {
        limpiar();
        correo->setText(email);
        QTimer::singleShot(0, correo, [correo]() { correo->setFocus(); });
    };

    auto pedirCodigo = [=]() {
        const QString email = correo->text().trimmed().toLower();
        if (const QString error = Validaciones::correo(email); !error.isEmpty()) { avisoCorreo->setText(error); sacudir(correo); return; }
        avisoCorreo->setText("Enviando el código…");
        ejecutarAcceso(this, [email](ServicioAcceso &servicio) { return servicio.iniciarRestablecer(email); },
            [=](ResultadoAcceso r) {
                avisoCorreo->setText(r.error);
                if (!r.requiereCodigo) { sacudir(correo); return; }
                PeticionCodigo peticion;
                peticion.correo = email;
                // No se confirma si el correo tiene cuenta: otra persona podría averiguarlo.
                peticion.explicacion = "Si este correo tiene una cuenta, le enviamos un código de 6 dígitos. Escríbelo para continuar:";
                peticion.codigo = r.codigo;
                peticion.reenviar = [email](ServicioAcceso &servicio) { return servicio.iniciarRestablecer(email); };
                peticion.confirmar = [email](ServicioAcceso &servicio, int id, const QString &escrito) {
                    return servicio.comprobarRestablecer(email, id, escrito);
                };
                peticion.alComprobar = [=](int id, const QString &escrito) {
                    correoCuenta = email; codigoId = id; codigo = escrito;
                    vaciarClaves();
                    avisoClave->clear();
                    cuenta->setText(email);
                    cuenta->setToolTip(email);
                    pasos->setCurrentIndex(1);
                    emit claveSolicitada();
                    QTimer::singleShot(0, clave, [clave]() { clave->setFocus(); });
                };
                emit codigoSolicitado(peticion);
            });
        marcarOcupado(enviar, true);
    };
    connect(enviar, &QPushButton::clicked, this, pedirCodigo);
    connect(correo, &QLineEdit::returnPressed, this, pedirCodigo);
    connect(volver, &QPushButton::clicked, this, &PantallaRestablecer::volverSolicitado);

    auto revisar = [=]() {
        avisoClave->setText(confirmacion->text().isEmpty() ? QString()
            : clave->text() == confirmacion->text() ? "Las contraseñas coinciden."
            : "Las contraseñas no coinciden. Revisa ambos campos.");
    };
    connect(clave, &QLineEdit::textChanged, this, revisar);
    connect(confirmacion, &QLineEdit::textChanged, this, revisar);
    auto cambiar = [=]() {
        const QString nueva = clave->text(), repetida = confirmacion->text();
        if (const QString error = Validaciones::clave(nueva); !error.isEmpty()) { avisoClave->setText(error); sacudir(clave); return; }
        if (nueva != repetida) { avisoClave->setText("Las contraseñas no coinciden. Revisa ambos campos."); sacudir(confirmacion); return; }
        avisoClave->setText("Guardando tu contraseña…");
        ejecutarAcceso(this, [email = correoCuenta, id = codigoId, escrito = codigo, nueva, repetida](ServicioAcceso &servicio) {
            return servicio.restablecer(email, id, escrito, nueva, repetida);
        }, [=](ResultadoAcceso r) {
            if (!r.error.isEmpty()) { avisoClave->setText(r.error); sacudir(clave); return; }
            const QString email = correoCuenta;
            limpiar();
            emit claveCambiada(email);
        });
        marcarOcupado(guardar, true);
    };
    connect(guardar, &QPushButton::clicked, this, cambiar);
    connect(clave, &QLineEdit::returnPressed, this, cambiar);
    connect(confirmacion, &QLineEdit::returnPressed, this, cambiar);
    connect(cancelar, &QPushButton::clicked, this, &PantallaRestablecer::volverSolicitado);
}
