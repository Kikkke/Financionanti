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
    d.setMinimumWidth(qMin(medida(ancho), d.screen()->availableSize().width() - 40));
    auto *raiz = new QVBoxLayout(&d);
    raiz->setContentsMargins(0,0,0,0);
    raiz->setSpacing(0);
    // Si el contenido no cabe en la pantalla, se desplaza y los botones quedan siempre a la vista.
    auto *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFocusPolicy(Qt::NoFocus); // El cursor empieza en el folio.
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto *fondo = new FondoAcceso;
    scroll->setWidget(fondo);
    raiz->addWidget(scroll, 1);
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
    ancho = qMax(medida(ancho), d.minimumWidth());
    auto *scroll = d.findChild<QScrollArea *>();
    auto *barra = d.findChild<QFrame *>("barraDialogo");
    auto *contenido = static_cast<QVBoxLayout *>(scroll->widget()->layout());
    contenido->addStretch();
    for (auto *w : d.findChildren<QWidget *>()) w->ensurePolished(); // Con su letra definitiva.
    contenido->activate();
    const int alto = contenido->hasHeightForWidth() ? contenido->totalHeightForWidth(ancho) : contenido->sizeHint().height();
    ajustarVentana(&d, ancho, alto + barra->sizeHint().height() + 28);
}
