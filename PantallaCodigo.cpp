#include "PantallaCodigo.h"
#include "TareaAcceso.h"
#include "Animaciones.h"
#include "EstructuraPanel.h"

#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>

PantallaCodigo::PantallaCodigo(QWidget *parent) : QWidget(parent)
{
    auto *layout = columnaDesplazable(this);
    layout->setSpacing(14);
    layout->addStretch();
    auto *titulo = new QLabel(tr("Revisa tu correo"), this);
    titulo->setObjectName("title");
    titulo->setWordWrap(true);
    layout->addWidget(titulo);
    auto *explicacion = new QLabel(this);
    explicacion->setObjectName("muted");
    explicacion->setWordWrap(true);
    layout->addWidget(explicacion);
    // Un correo muy largo se recorta con «…» en lugar de ensanchar la tarjeta.
    auto *destino = new TextoRecortado({}, "correoCodigo");
    layout->addWidget(destino);

    auto *campo = new QLineEdit(this);
    campo->setObjectName("codigoVerificacion");
    campo->setAlignment(Qt::AlignCenter);
    campo->setPlaceholderText("000000");
    campo->setInputMethodHints(Qt::ImhDigitsOnly);
    campo->setAccessibleName(tr("Código de 6 dígitos"));
    auto *formulario = new QFormLayout;
    formulario->setRowWrapPolicy(QFormLayout::WrapAllRows);
    formulario->setSpacing(6);
    formulario->addRow(tr("Có&digo de verificación"), campo);
    layout->addLayout(formulario);
    // Conserva solo los números: se puede pegar «123 456» tal como venga del correo.
    connect(campo, &QLineEdit::textChanged, this, [campo](const QString &texto) {
        QString digitos;
        for (const QChar c : texto) if (c >= '0' && c <= '9') digitos += c;
        digitos.truncate(6);
        if (digitos != texto) campo->setText(digitos);
    });

    auto *aviso = new QLabel(this);
    aviso->setObjectName("passwordHint");
    aviso->setWordWrap(true);
    aviso->setTextFormat(Qt::PlainText);
    layout->addWidget(aviso);

    auto *verificar = new QPushButton(tr("Verificar código"), this);
    verificar->setObjectName("primary");
    layout->addWidget(verificar);
    auto *ayuda = new QLabel("El código vence en " + QString::number(ServicioVerificacion::MINUTOS_VIGENCIA)
        + " minutos. Si no lo encuentras, revisa tu carpeta de spam.", this);
    ayuda->setObjectName("caption");
    ayuda->setWordWrap(true);
    layout->addWidget(ayuda);

    auto *reenviar = new QPushButton(this);
    reenviar->setObjectName("reenviarCodigo");
    layout->addWidget(reenviar);
    auto *volver = new QPushButton(tr("Volver"), this);
    volver->setObjectName("link");
    layout->addWidget(volver);
    layout->addStretch();

    // Cuenta regresiva: el botón de reenviar se habilita al llegar a cero.
    auto *reloj = new QTimer(this);
    reloj->setInterval(1000);
    auto mostrarEspera = [=]() {
        const int faltan = reloj->property("faltan").toInt();
        reenviar->setEnabled(faltan <= 0);
        reenviar->setText(faltan <= 0 ? QString("Reenviar código")
            : faltan <= 90 ? "Reenviar código en " + QString::number(faltan) + " s"
            : "Reenviar código en " + QString::number((faltan + 59) / 60) + " min");
        if (faltan <= 0) reloj->stop();
    };
    auto contar = [=](int segundos) {
        reloj->setProperty("faltan", segundos);
        if (segundos > 0) reloj->start();
        mostrarEspera();
    };
    connect(reloj, &QTimer::timeout, this, [=]() {
        reloj->setProperty("faltan", reloj->property("faltan").toInt() - 1);
        mostrarEspera();
    });
    const QString anterior = "Ya te enviamos un código hace poco y sigue siendo válido.";

    preparar = [=](const PeticionCodigo &datos) {
        restablecer();
        peticion = datos;
        explicacion->setText(datos.explicacion);
        destino->setText(datos.correo);
        destino->setToolTip(datos.correo);
        if (datos.codigo.yaEnviado) aviso->setText(anterior);
        contar(datos.codigo.esperaSegundos);
        // La pantalla todavía no está a la vista: el cursor se coloca cuando ya lo está.
        QTimer::singleShot(0, campo, [campo]() { campo->setFocus(); });
    };
    restablecer = [=]() {
        campo->clear(); aviso->clear(); destino->clear();
        contar(0);
    };

    auto comprobar = [=]() {
        if (!peticion.confirmar) return;
        const QString codigo = campo->text();
        if (codigo.size() < 6) { aviso->setText("Escribe los 6 dígitos del código."); sacudir(campo); return; }
        aviso->setText("Comprobando el código…");
        ejecutarAcceso(this, [confirmar = peticion.confirmar, id = peticion.codigo.id, codigo](ServicioAcceso &servicio) {
            return confirmar(servicio, id, codigo);
        }, [=](ResultadoAcceso r) {
            const auto siguiente = peticion.alComprobar;
            if (siguiente && r.error.isEmpty()) { const int id = peticion.codigo.id; limpiar(); siguiente(id, codigo); return; }
            if (r.correcto()) { limpiar(); emit accesoCompletado(r.sesion); return; }
            campo->clear();
            aviso->setText(r.error);
            sacudir(campo);
            campo->setFocus();
        });
        marcarOcupado(verificar, true);
    };
    connect(verificar, &QPushButton::clicked, this, comprobar);
    connect(campo, &QLineEdit::returnPressed, this, comprobar);

    connect(reenviar, &QPushButton::clicked, this, [=]() {
        if (!peticion.reenviar) return;
        aviso->setText("Enviando un código nuevo…");
        ejecutarAcceso(this, peticion.reenviar, [=](ResultadoAcceso r) {
            if (r.requiereCodigo) {
                peticion.codigo = r.codigo;
                campo->clear();
                aviso->setText(r.codigo.yaEnviado ? anterior : "Te enviamos un código nuevo. El anterior ya no sirve.");
            } else {
                aviso->setText(r.error);
            }
            contar(r.codigo.esperaSegundos);
            campo->setFocus();
        });
    });
    connect(volver, &QPushButton::clicked, this, &PantallaCodigo::volverSolicitado);
    restablecer();
}
