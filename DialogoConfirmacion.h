#pragma once
#include "FichaPersona.h"
#include "CampoContrasena.h"
#include "TareaAcceso.h"
#include "Animaciones.h"
#include <QGridLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QTimer>

// Diálogos compactos de confirmación: icono, título, explicación, resumen en filas,
// folio con ojito y la misma barra fija de las fichas. Sustituyen a los diálogos sueltos
// de folio para que todas las confirmaciones se vean y se lean igual.

using FilasResumen = QList<QPair<QString, QString>>;

// Qué se hará, sobre quién y con qué datos. Rol «peligroLleno» para lo que no se deshace.
struct Confirmacion {
    QString titulo, explicacion;
    FilasResumen resumen;
    int icono = 12;
    const char *rol = "principal";
};

inline DialogoPersona armarConfirmacion(QDialog &d, const QString &ventana, int icono,
                                        const QString &titulo, const QString &explicacion, int ancho = 520)
{
    d.setWindowTitle(ventana);
    d.setMinimumWidth(ancho);
    auto *raiz = new QVBoxLayout(&d);
    raiz->setContentsMargins(0,0,0,0);
    raiz->setSpacing(0);
    auto *fondo = new FondoAcceso;
    raiz->addWidget(fondo, 1);
    auto *contenido = new QVBoxLayout(fondo);
    contenido->setContentsMargins(28,26,28,22);
    contenido->setSpacing(16);
    auto *cabecera = new QHBoxLayout;
    cabecera->setSpacing(16);
    contenido->addLayout(cabecera);
    cabecera->addWidget(marcoIcono(icono, 52, 30), 0, Qt::AlignTop);
    auto *textos = new QVBoxLayout;
    textos->setSpacing(4);
    cabecera->addLayout(textos, 1);
    textos->addWidget(textoPersona(titulo, "nombreFicha"));
    if (!explicacion.isEmpty()) textos->addWidget(textoPersona(explicacion, "muted"));
    return barraDialogo(raiz, contenido);
}

// Resumen de la operación: etiqueta a la izquierda y valor a la derecha, una fila por dato.
inline QFrame *resumenConfirmacion(QVBoxLayout *l, const FilasResumen &filas)
{
    auto *f = new QFrame;
    f->setObjectName("panelCuenta");
    auto *g = new QGridLayout(f);
    g->setContentsMargins(18,14,18,14);
    g->setHorizontalSpacing(24);
    g->setVerticalSpacing(10);
    for (int i = 0; i < filas.size(); ++i) {
        g->addWidget(textoPersona(filas[i].first, "caption"), i, 0, Qt::AlignLeft | Qt::AlignTop);
        auto *valor = textoPersona(filas[i].second, "valorResumen");
        valor->setAlignment(Qt::AlignRight | Qt::AlignTop);
        g->addWidget(valor, i, 1);
    }
    g->setColumnStretch(1, 1);
    l->addWidget(f);
    return f;
}

// Campo de folio con ojito. El folio confirma una sola operación y no se conserva.
inline QLineEdit *campoFolio(QVBoxLayout *l, const char *nombre, const QString &etiqueta = QStringLiteral("Folio administrativo"))
{
    auto *campo = new QLineEdit;
    campo->setObjectName(nombre);
    campo->setMaxLength(13);
    campo->setPlaceholderText(QStringLiteral("Folio de tu sesión"));
    agregarVisibilidad(campo);
    campoConEtiqueta(l, etiqueta, campo);
    l->addWidget(textoPersona(QStringLiteral("El folio confirma solo esta operación; no se guarda."), "caption"));
    QTimer::singleShot(0, campo, [campo] { campo->setFocus(); });
    return campo;
}

// Botones Cancelar / Confirmar de la barra. El rol de Confirmar es «principal» o, si la
// operación no se puede deshacer, «peligroLleno».
inline QPushButton *botonesConfirmacion(QDialog &d, const DialogoPersona &partes, const QString &texto,
                                        const char *rol = "principal", const char *nombre = "", const char *nombreCancelar = "")
{
    auto *cancelar = new QPushButton(QStringLiteral("Cancelar"));
    cancelar->setObjectName(nombreCancelar);
    cancelar->setAutoDefault(false);
    partes.acciones->addWidget(cancelar);
    auto *confirmar = new QPushButton(texto);
    confirmar->setObjectName(nombre);
    confirmar->setAutoDefault(false);
    usarRol(confirmar, rol);
    partes.acciones->addWidget(confirmar);
    QObject::connect(cancelar, &QPushButton::clicked, &d, &QDialog::reject);
    // Mientras el diálogo queda deshabilitado (consulta en curso), un círculo gira en el botón.
    ocupableAlPulsar(confirmar);
    return confirmar;
}

// Fija el ancho y deja que el alto lo marque el contenido. Reserva una línea para el mensaje
// del pie: así el diálogo no crece (ni salta) cuando aparece «Verificando…» o un error.
inline void ajustarConfirmacion(QDialog &d, int ancho = 520)
{
    // El primer elemento de la raíz es el fondo con el contenido (ver armarConfirmacion).
    if (auto *item = d.layout()->itemAt(0); item && item->widget())
        if (auto *contenido = qobject_cast<QVBoxLayout *>(item->widget()->layout())) contenido->addStretch();
    d.layout()->activate();
    const int alto = d.layout()->hasHeightForWidth() ? d.layout()->totalHeightForWidth(ancho) : d.sizeHint().height();
    d.resize(ancho, qMax(alto, d.minimumSizeHint().height()) + 28);
}

// Solicita el folio de la sesión para una operación que valida el servicio. Devuelve vacío si se cancela.
inline QString pedirFolio(QWidget *padre, const QString &titulo, const QString &explicacion)
{
    DialogoGuardado d(padre);
    d.setObjectName("pedirFolio");
    auto partes = armarConfirmacion(d, QStringLiteral("Confirmación administrativa"), 15, titulo, explicacion);
    auto *campo = campoFolio(partes.contenido, "folioSolicitado");
    auto *error = mensajeDialogo(partes, "errorFolioSolicitado");
    auto *confirmar = botonesConfirmacion(d, partes, QStringLiteral("Confirmar"));
    confirmarConEnter(campo, confirmar);
    QObject::connect(confirmar, &QPushButton::clicked, &d, [&] {
        if (campo->text().trimmed().isEmpty()) { error->setText(QStringLiteral("Ingresa tu folio para continuar.")); return; }
        d.accept();
    });
    ajustarConfirmacion(d);
    return d.exec() == QDialog::Accepted ? campo->text().trimmed() : QString();
}
