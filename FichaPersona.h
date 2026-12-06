#pragma once
#include "Presentacion.h"
#include "FondoAcceso.h"
#include "IconosVisuales.h"
#include "AvatarUsuario.h"
#include <QDialog>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QEvent>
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
    // Las pastillas de estado toman su color: verde activo, ámbar pendiente, rojo deshabilitado.
    if (qstrcmp(tipo, "badge") == 0) l->setProperty("tono", tonoParaEstado(s));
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

// Barra inferior fija: mensaje de error arriba y botones a la derecha.
inline DialogoPersona barraDialogo(QVBoxLayout *raiz, QVBoxLayout *contenido)
{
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
    return barraDialogo(raiz, contenido);
}

inline AvatarCliente *avatarPersona(const QString &foto, int lado, const QString &nombre = {}, const QString &paterno = {})
{
    auto *avatar = new AvatarCliente;
    avatar->setFixedSize(lado, lado);
    avatar->setFoto(QPixmap(foto));
    if (!nombre.isEmpty()) avatar->setIniciales(nombre, paterno);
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
inline QFrame *crearSeccion(int icono, const QString &titulo, const QString &descripcion, QVBoxLayout **contenido);

// Datos compactos (Fase 2): una sola tarjeta con pares «etiqueta pequeña / valor» en dos columnas,
// que pasan a una en diálogos angostos. Ocupa mucho menos que una ficha con icono por cada dato.
inline RejillaAdaptable *datosCompactos(QVBoxLayout *l, int icono, const QString &titulo)
{
    QVBoxLayout *contenido = nullptr;
    l->addWidget(crearSeccion(icono, titulo, {}, &contenido));
    auto *r = new RejillaAdaptable(460, 100000, 16);
    contenido->addWidget(r);
    return r;
}
inline QLabel *agregarPar(RejillaAdaptable *rejilla, const QString &titulo, const QString &valor, bool completo = false)
{
    auto *par = new QWidget;
    par->setObjectName("parDato");
    auto *v = new QVBoxLayout(par);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(3);
    v->addWidget(textoPersona(titulo, "caption"));
    auto *dato = textoPersona(valor, "infoValue");
    dato->setTextInteractionFlags(Qt::TextSelectableByMouse);
    v->addWidget(dato);
    rejilla->agregar(par, completo);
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

// Unidad dentro del campo ($ al inicio, «% anual» o «meses» al final), como en las apps bancarias.
// Las etiquetas son hijas del campo y se reubican al cambiar su tamaño; el texto no las pisa.
class UnidadCampo : public QObject
{
public:
    UnidadCampo(QLineEdit *campo, const QString &prefijo, const QString &sufijo)
        : QObject(campo), campo(campo)
    {
        auto crear = [campo](const QString &t) -> QLabel * {
            if (t.isEmpty()) return nullptr;
            auto *l = new QLabel(t, campo);
            l->setObjectName("unidadCampo");
            l->setAttribute(Qt::WA_TransparentForMouseEvents);
            l->adjustSize();
            return l;
        };
        antes = crear(prefijo);
        despues = crear(sufijo);
        campo->setTextMargins(antes ? antes->width() + 4 : 0, 0, despues ? despues->width() + 6 : 0, 0);
        campo->installEventFilter(this);
    }
protected:
    bool eventFilter(QObject *o, QEvent *e) override
    {
        if (o == campo && (e->type() == QEvent::Resize || e->type() == QEvent::Show)) {
            const int margen = 12;
            if (antes) antes->move(margen, (campo->height() - antes->height()) / 2);
            if (despues) despues->move(campo->width() - margen - despues->width(), (campo->height() - despues->height()) / 2);
        }
        return QObject::eventFilter(o, e);
    }
private:
    QLineEdit *campo;
    QLabel *antes = nullptr, *despues = nullptr;
};

inline void agregarUnidad(QLineEdit *campo, const QString &prefijo, const QString &sufijo = {})
{
    new UnidadCampo(campo, prefijo, sufijo);
}

// Etiqueta encima del campo, asociada para el atajo de teclado y los lectores de pantalla.
inline void campoConEtiqueta(QBoxLayout *destino, const QString &etiqueta, QWidget *campo, int estirar = 0)
{
    auto *v = new QVBoxLayout;
    v->setSpacing(6);
    auto *t = textoPersona(etiqueta);
    t->setBuddy(campo);
    v->addWidget(t);
    v->addWidget(campo);
    destino->addLayout(v, estirar);
}
