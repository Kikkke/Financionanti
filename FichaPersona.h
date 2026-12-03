#pragma once
#include "Presentacion.h"
#include "FondoAcceso.h"
#include "IconosVisuales.h"
#include "AvatarUsuario.h"
#include <QDialog>
#include <QFormLayout>
#include <QLabel>
#include <QLocale>
#include <QScreen>
#include <QScrollArea>

// Piezas comunes de las fichas y los editores de personas: cliente, administrador y Mi cuenta.
// Comparten encabezado, fichas con icono, secciones y una barra de acciones fija.

inline QLabel *textoPersona(const QString &s, const char *tipo = "")
{
    auto *l = new QLabel(s);
    l->setTextFormat(Qt::PlainText);
    l->setObjectName(tipo);
    l->setWordWrap(qstrcmp(tipo, "badge") != 0);
    return l;
}

inline QString fechaLarga(const QDate &fecha)
{
    return QLocale(QLocale::Spanish, QLocale::Mexico).toString(fecha, "d 'de' MMMM 'de' yyyy");
}

// Mensaje del pie: sin texto no ocupa alto, así la barra no deja un hueco vacío sobre los botones.
class MensajeDialogo : public QLabel
{
public:
    using QLabel::QLabel;
    QSize sizeHint() const override { return text().isEmpty() ? QSize(0,0) : QLabel::sizeHint(); }
    QSize minimumSizeHint() const override { return text().isEmpty() ? QSize(0,0) : QLabel::minimumSizeHint(); }
    int heightForWidth(int ancho) const override { return text().isEmpty() ? 0 : QLabel::heightForWidth(ancho); }
};

// Partes de un diálogo armado: contenido desplazable, pie (para el error) y fila de acciones.
struct DialogoPersona {
    QVBoxLayout *contenido;
    QVBoxLayout *pie;
    QHBoxLayout *acciones;
};

// El contenido se desplaza; la barra inferior queda fija para que Guardar/Cerrar y el error
// siempre estén a la vista. La altura no supera el espacio disponible de la pantalla.
inline DialogoPersona armarDialogoPersona(QDialog &d, const QString &titulo, int ancho = 640, int alto = 720)
{
    d.setWindowTitle(titulo);
    d.setMinimumSize(460, 420);
    if (auto *pantalla = d.screen()) alto = qMin(alto, pantalla->availableGeometry().height() - 80);
    d.resize(ancho, alto);
    auto *raiz = new QVBoxLayout(&d);
    raiz->setContentsMargins(0,0,0,0);
    raiz->setSpacing(0);
    auto *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto *fondo = new FondoAcceso;
    scroll->setWidget(fondo);
    raiz->addWidget(scroll, 1);
    auto *contenido = new QVBoxLayout(fondo);
    contenido->setContentsMargins(28,24,28,24);
    contenido->setSpacing(18);
    contenido->addWidget(textoPersona(titulo, "title"));
    auto *barra = new QFrame;
    barra->setObjectName("barraDialogo");
    raiz->addWidget(barra);
    auto *pie = new QVBoxLayout(barra);
    pie->setContentsMargins(24,12,24,14);
    pie->setSpacing(0);
    auto *acciones = new QHBoxLayout;
    acciones->setSpacing(10);
    acciones->addStretch();
    pie->addLayout(acciones);
    return {contenido, pie, acciones};
}

inline AvatarCliente *avatarPersona(const QString &foto, int lado)
{
    auto *avatar = new AvatarCliente;
    avatar->setFixedSize(lado, lado);
    avatar->setFoto(QPixmap(foto));
    return avatar;
}

// Avatar, distintivo, nombre y correo: la misma cabecera que Mi cuenta, a escala de diálogo.
inline void encabezadoPersona(QVBoxLayout *l, QWidget *avatar, const QString &distintivo,
                              const QString &nombre, const QString &detalle)
{
    auto *fila = new QHBoxLayout;
    fila->setSpacing(18);
    l->addLayout(fila);
    fila->addWidget(avatar, 0, Qt::AlignVCenter);
    auto *textos = new QVBoxLayout;
    textos->setSpacing(5);
    fila->addLayout(textos, 1);
    textos->addStretch();
    if (!distintivo.isEmpty()) textos->addWidget(textoPersona(distintivo, "badge"), 0, Qt::AlignLeft);
    textos->addWidget(textoPersona(nombre, "nombreFicha"));
    if (!detalle.isEmpty()) textos->addWidget(textoPersona(detalle, "muted"));
    textos->addStretch();
}

inline void tituloSeccion(QVBoxLayout *l, const QString &titulo, const QString &descripcion = {})
{
    auto *v = new QVBoxLayout;
    v->setSpacing(4);
    v->addWidget(textoPersona(titulo, "section"));
    if (!descripcion.isEmpty()) v->addWidget(textoPersona(descripcion, "caption"));
    l->addLayout(v);
}

inline RejillaAdaptable *rejillaDatos(QVBoxLayout *l, int corte = 520)
{
    auto *r = new RejillaAdaptable(corte, 100000, 12);
    l->addWidget(r);
    return r;
}

// Ficha de dato: icono cobre, etiqueta pequeña y valor seleccionable. Devuelve el valor.
inline QLabel *agregarDato(RejillaAdaptable *rejilla, int icono, const QString &titulo,
                           const QString &valor = {}, bool completo = false)
{
    auto *f = new QFrame;
    f->setObjectName("infoTile");
    auto *l = new QHBoxLayout(f);
    l->setContentsMargins(16,14,16,14);
    l->setSpacing(14);
    l->addWidget(marcoIcono(icono), 0, Qt::AlignVCenter);
    auto *textos = new QVBoxLayout;
    textos->setSpacing(3);
    l->addLayout(textos, 1);
    textos->addWidget(textoPersona(titulo, "caption"));
    auto *dato = textoPersona(valor, "infoValue");
    dato->setTextInteractionFlags(Qt::TextSelectableByMouse);
    textos->addWidget(dato);
    rejilla->agregar(f, completo);
    return dato;
}

// Sección en tarjeta con icono, título y descripción; *contenido recibe su layout interior.
inline QFrame *crearSeccion(int icono, const QString &titulo, const QString &descripcion, QVBoxLayout **contenido)
{
    auto *f = new QFrame;
    f->setObjectName("panelCuenta");
    auto *l = new QVBoxLayout(f);
    l->setContentsMargins(20,18,20,20);
    l->setSpacing(14);
    auto *encabezado = new QHBoxLayout;
    encabezado->setSpacing(14);
    l->addLayout(encabezado);
    encabezado->addWidget(marcoIcono(icono), 0, Qt::AlignTop);
    auto *t = new QVBoxLayout;
    t->setSpacing(3);
    encabezado->addLayout(t, 1);
    t->addWidget(textoPersona(titulo, "section"));
    if (!descripcion.isEmpty()) t->addWidget(textoPersona(descripcion, "caption"));
    if (contenido) *contenido = l;
    return f;
}

// Sección de formulario para los editores: filas nativas de QFormLayout, una debajo de otra.
inline QFormLayout *formularioSeccion(QVBoxLayout *l, int icono, const QString &titulo,
                                      const QString &descripcion, QVBoxLayout **caja = nullptr)
{
    QVBoxLayout *interior = nullptr;
    l->addWidget(crearSeccion(icono, titulo, descripcion, &interior));
    auto *form = new QFormLayout;
    form->setRowWrapPolicy(QFormLayout::WrapAllRows);
    form->setSpacing(10);
    interior->addLayout(form);
    if (caja) *caja = interior;
    return form;
}

// Aviso cálido con barra cobre, por ejemplo para una cuenta deshabilitada.
inline QFrame *avisoPersona(const QString &etiqueta, const QString &texto)
{
    auto *f = new QFrame;
    f->setObjectName("bloqueAviso");
    auto *l = new QHBoxLayout(f);
    l->setContentsMargins(0,14,20,14);
    l->setSpacing(16);
    auto *acento = new QFrame;
    acento->setObjectName("acentoGuia");
    acento->setFixedWidth(4);
    l->addWidget(acento);
    auto *v = new QVBoxLayout;
    v->setSpacing(6);
    l->addLayout(v, 1);
    auto *chip = textoPersona(etiqueta, "etiquetaBloque");
    chip->setWordWrap(false);
    v->addWidget(chip, 0, Qt::AlignLeft);
    v->addWidget(textoPersona(texto));
    return f;
}

// Crea el mensaje de error del pie con el nombre que usan las pruebas.
inline QLabel *mensajeDialogo(const DialogoPersona &partes, const char *nombre)
{
    auto *m = new MensajeDialogo;
    m->setObjectName(nombre);
    m->setTextFormat(Qt::PlainText);
    m->setWordWrap(true);
    m->setContentsMargins(0,0,0,8);
    partes.pie->insertWidget(0, m);
    return m;
}
