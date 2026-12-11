#include "PantallaApariencia.h"
#include "ComponentesVisuales.h"
#include "EstructuraPanel.h"
#include "IconosApariencia.h"
#include "VistaPrevia.h"
#include <QButtonGroup>
#include <QDialog>
#include <QGuiApplication>

namespace {
// Botón de un tema: una miniatura con sus colores y su nombre debajo.
class MuestraTema : public QPushButton
{
public:
    explicit MuestraTema(const Tema &tema) : QPushButton(tema.nombre), tema(tema)
    {
        setCheckable(true);
        setCursor(Qt::PointingHandCursor);
        setAccessibleName("Tema " + tema.nombre);
        setToolTip(tema.nombre);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    }
    QSize sizeHint() const override { return QSize(130, altoMuestra + 8 + fontMetrics().height()); }
    QSize minimumSizeHint() const override { return QSize(90, sizeHint().height()); }
protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QRectF r(2, 2, width() - 4, altoMuestra - 4);
        QPainterPath forma;
        forma.addRoundedRect(r, 10, 10);
        // Fondo, cinta y menú lateral.
        p.save();
        p.setClipPath(forma);
        p.fillRect(r, tema.fondo);
        p.setPen(Qt::NoPen);
        QColor cinta = tema.cinta;
        cinta.setAlpha(110);
        p.setBrush(cinta);
        const qreal w = r.width();
        p.drawPolygon(QPolygonF{QPointF(w * 0.35, 0), QPointF(w * 0.6, 0), QPointF(w, altoMuestra), QPointF(w * 0.7, altoMuestra)});
        p.fillRect(QRectF(0, 0, w * 0.2, altoMuestra), tema.tarjeta);
        p.restore();
        // Tarjeta con título, texto y botón.
        const QRectF tarjeta(r.x() + w * 0.28, 16, w * 0.62, altoMuestra - 32);
        p.setPen(QPen(tema.borde, 1));
        p.setBrush(tema.tarjeta);
        p.drawRoundedRect(tarjeta, 6, 6);
        auto linea = [&](qreal y, qreal ancho, const QColor &color) {
            p.setPen(Qt::NoPen);
            p.setBrush(color);
            p.drawRoundedRect(QRectF(tarjeta.x() + 9, tarjeta.y() + y, tarjeta.width() * ancho, 5), 2.5, 2.5);
        };
        linea(9, 0.55, tema.titulo);
        linea(19, 0.4, tema.tenue);
        linea(29, 0.7, tema.acento);
        // Contorno: del color de acento si está elegido.
        const bool resaltado = underMouse() || property("focoTeclado").toBool();
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(colorTema(isChecked() ? "acento" : resaltado ? "titulo" : "borde"), isChecked() ? 3 : 1));
        p.drawPath(forma);
        p.setPen(colorTema(isChecked() ? "acento" : "titulo"));
        const QRect nombre(0, altoMuestra, width(), height() - altoMuestra);
        // La marca solo se pone si el nombre sigue cabiendo completo.
        const QString marcado = "✓ " + text();
        const bool cabe = fontMetrics().horizontalAdvance(marcado) <= width();
        p.drawText(nombre, Qt::AlignCenter, fontMetrics().elidedText(isChecked() && cabe ? marcado : text(), Qt::ElideRight, width()));
    }
private:
    static constexpr int altoMuestra = 78;
    Tema tema;
};

QLabel *etiqueta(const QString &texto, const char *tipo)
{
    auto *l = new QLabel(texto);
    l->setObjectName(tipo);
    l->setWordWrap(true);
    return l;
}

// Tarjeta con título y explicación. Devuelve el layout donde se agregan sus opciones.
QVBoxLayout *seccion(QVBoxLayout *padre, const QString &titulo, const QString &detalle)
{
    auto *marco = new QFrame;
    marco->setObjectName("card");
    auto *l = new QVBoxLayout(marco);
    l->setContentsMargins(20, Espacio::l, 20, 20);
    l->setSpacing(Espacio::m);
    l->addWidget(etiqueta(titulo, "section"));
    l->addWidget(etiqueta(detalle, "caption"));
    padre->addWidget(marco);
    return l;
}
}

PantallaApariencia::PantallaApariencia(QWidget *parent) : FondoAcceso(parent)
{
    setObjectName("pantallaApariencia");
    auto *pagina = columnaCentrada(this);
    encabezadoPagina(pagina, "PERSONALIZACIÓN", "Apariencia",
                     "Elige cómo se ve la aplicación. Tu diseño se guarda en esta computadora.", 25);
    auto *cuerpo = new QHBoxLayout;
    cuerpo->setSpacing(Espacio::l);
    pagina->addLayout(cuerpo, 1);

    // Las opciones se desplazan por su cuenta para que la vista previa siempre quede a la vista.
    auto *opciones = new QWidget;
    opciones->setObjectName("page");
    auto *lista = new QVBoxLayout(opciones);
    lista->setContentsMargins(0, 0, Espacio::s, 0);
    lista->setSpacing(Espacio::l);
    auto *desplazable = new QScrollArea;
    desplazable->setObjectName("page");
    desplazable->viewport()->setObjectName("page");
    desplazable->setWidgetResizable(true);
    desplazable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    desplazable->setWidget(opciones);
    // Cada pestaña muestra una sola tarjeta de opciones.
    auto *izquierda = new QVBoxLayout;
    izquierda->setSpacing(Espacio::m);
    auto *pestanas = new QHBoxLayout;
    pestanas->setSpacing(Espacio::s);
    izquierda->addLayout(pestanas);
    izquierda->addWidget(desplazable, 1);
    cuerpo->addLayout(izquierda, 1);

    auto *tema = seccion(lista, "Tema", "Cambia los colores de todas las pantallas.");
    for (bool claro : {false, true}) {
        tema->addWidget(etiqueta(claro ? "CLAROS" : "OSCUROS", "eyebrow"));
        auto *rejilla = new RejillaAdaptable(240, 470, Espacio::m);
        tema->addWidget(rejilla);
        for (const Tema &t : Apariencia::temas()) {
            if (t.claro != claro) continue;
            auto *b = new MuestraTema(t);
            rejilla->agregar(b);
            temas << b;
            connect(b, &QPushButton::clicked, this, [this, t] { elegidas.tema = t.nombre; mostrar(); });
        }
    }

    auto *texto = seccion(lista, "Letra", "Elige el tipo de letra, su tamaño y su grosor.");
    auto *rejillaLetras = new RejillaAdaptable(400, 620, Espacio::s);
    texto->addWidget(rejillaLetras);
    for (const Letra &l : Apariencia::letras()) {
        auto *b = new QPushButton(l.nombre);
        b->setObjectName("muestraLetra");
        b->setMinimumWidth(90);
        b->setCheckable(true);
        b->setCursor(Qt::PointingHandCursor);
        b->setStyleSheet("font-family: '" + l.titulos + "'; font-size: 16px;"); // Cada nombre, en su letra.
        rejillaLetras->agregar(b);
        letras << b;
        connect(b, &QPushButton::clicked, this, [this, l] {
            elegidas.letra = l.nombre;
            if (!l.delgada) elegidas.grosor = qMax(1, elegidas.grosor);
            mostrar();
        });
    }
    // Cada grupo de iconos cambia un dato de la apariencia elegida.
    auto agregar = [this](RejillaAdaptable *rejilla, const char *nombre, const QString &titulo,
                          const IconosApariencia::Opciones &opciones, std::function<void(int)> elegir, bool filaCompleta = false) {
        auto *selector = new SelectorIconos(titulo, opciones, [this, elegir](int i) { elegir(i); mostrar(); });
        selector->setObjectName(nombre);
        rejilla->agregar(selector, filaCompleta);
        return selector;
    };
    auto *medidas = new RejillaAdaptable(560, 100000, Espacio::l);
    texto->addWidget(medidas);
    tamano = agregar(medidas, "tamanoLetra", "Tamaño", IconosApariencia::tamanos(), [this](int i) { elegidas.tamano = i; });
    grosor = agregar(medidas, "grosorLetra", "Grosor", IconosApariencia::grosores(), [this](int i) { elegidas.grosor = i; });

    auto *diseno = seccion(lista, "Diseño", "Ajusta el fondo, las tarjetas, los botones y otros detalles.");
    auto *detalles = new RejillaAdaptable(560, 100000, Espacio::l);
    diseno->addWidget(detalles);
    fondo = agregar(detalles, "fondoPantallas", "Fondo", IconosApariencia::fondos(), [this](int i) { elegidas.fondo = i; }, true);
    tarjetas = agregar(detalles, "estiloTarjetas", "Tarjetas", IconosApariencia::tarjetas(), [this](int i) { elegidas.tarjetas = i; });
    botones = agregar(detalles, "estiloBotones", "Botones", IconosApariencia::botones(), [this](int i) { elegidas.botones = i; });
    esquinas = agregar(detalles, "esquinas", "Esquinas", IconosApariencia::esquinas(), [this](int i) { elegidas.esquinas = i; });
    menu = agregar(detalles, "menuLateral", "Menú lateral", IconosApariencia::menus(), [this](int i) { elegidas.menuCompleto = i == 0; });
    animaciones = agregar(detalles, "animaciones", "Animaciones", IconosApariencia::animaciones(), [this](int i) { elegidas.animaciones = i == 0; vista->mostrarAnimaciones(i, i + 1); });
    lista->addStretch();

    const QList<QWidget *> tarjetasOpciones = {tema->parentWidget(), texto->parentWidget(), diseno->parentWidget()};
    auto *grupo = new QButtonGroup(this);
    for (const QString &nombre : {"Temas", "Letra", "Diseño"}) {
        auto *b = new QPushButton(nombre);
        b->setObjectName("pestanaApariencia");
        b->setCheckable(true);
        b->setCursor(Qt::PointingHandCursor);
        grupo->addButton(b, grupo->buttons().size());
        pestanas->addWidget(b, 1);
    }
    connect(grupo, &QButtonGroup::idToggled, this, [=](int i, bool abierta) {
        tarjetasOpciones[i]->setVisible(abierta);
        desplazable->verticalScrollBar()->setValue(0);
    });
    for (auto *tarjeta : tarjetasOpciones) tarjeta->hide();
    grupo->button(0)->setChecked(true);

    derecha = new QFrame;
    derecha->setObjectName("card");
    auto *columna = new QVBoxLayout(derecha);
    columna->setContentsMargins(Espacio::l, Espacio::l, Espacio::l, Espacio::l);
    columna->setSpacing(Espacio::m);
    // Título y botón en la misma fila; con una letra grande, uno debajo del otro.
    auto *encabezado = new FilaAdaptable(265, Espacio::s);
    columna->addWidget(encabezado);
    encabezado->caja->addWidget(etiqueta("Vista previa", "section"), 1);
    auto *verAnimaciones = new QPushButton("Ver animaciones");
    verAnimaciones->setObjectName("verAnimaciones");
    verAnimaciones->setCursor(Qt::PointingHandCursor);
    encabezado->caja->addWidget(verAnimaciones);
    vista = new VistaPrevia;
    connect(verAnimaciones, &QPushButton::clicked, vista, [this] { vista->mostrarAnimaciones(0, 2); });
    vista->setMinimumHeight(100);
    vista->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored); // Se adapta al espacio libre.
    columna->addWidget(vista, 1);
    estado = etiqueta({}, "caption");
    columna->addWidget(estado);
    botonAplicar = new QPushButton("Aplicar cambios");
    botonAplicar->setObjectName("aplicarApariencia");
    usarRol(botonAplicar, "principal");
    botonRestaurar = new QPushButton("Restaurar original");
    botonRestaurar->setObjectName("restaurarApariencia");
    for (auto *b : {botonAplicar, botonRestaurar}) {
        b->setCursor(Qt::PointingHandCursor);
        columna->addWidget(b);
    }
    cuerpo->addWidget(derecha);

    connect(botonAplicar, &QPushButton::clicked, this, [this] { aplicar("Tu diseño se aplicó."); });
    connect(botonRestaurar, &QPushButton::clicked, this, [this] {
        elegidas = Preferencias();
        aplicar("Se restauró el diseño original.");
    });
    connect(&Apariencia::actual(), &Apariencia::cambiada, this, [this] { ajustarVistaPrevia(); });
}

void PantallaApariencia::mostrar()
{
    for (auto *b : temas) b->setChecked(b->text() == elegidas.tema);
    for (auto *b : letras) b->setChecked(b->text() == elegidas.letra);
    // «Delgada» solo aparece en las letras que tienen ese grosor.
    bool delgada = false;
    for (const Letra &l : Apariencia::letras())
        if (l.nombre == elegidas.letra) delgada = l.delgada;
    grosor->permitir(0, delgada);
    tamano->poner(elegidas.tamano);
    grosor->poner(elegidas.grosor);
    fondo->poner(elegidas.fondo);
    tarjetas->poner(elegidas.tarjetas);
    botones->poner(elegidas.botones);
    esquinas->poner(elegidas.esquinas);
    menu->poner(elegidas.menuCompleto ? 0 : 1);
    animaciones->poner(elegidas.animaciones ? 0 : 1);

    vista->mostrar(elegidas);
    const Preferencias &actuales = Apariencia::actual().preferencias();
    const bool cambios = !(elegidas == actuales);
    botonAplicar->setEnabled(cambios);
    botonRestaurar->setEnabled(cambios || !(actuales == Preferencias()));
    estado->setText(cambios ? "Tienes cambios sin aplicar." : "Este es tu diseño actual.");
}

void PantallaApariencia::aplicar(const QString &aviso)
{
    QGuiApplication::setOverrideCursor(Qt::WaitCursor);
    fundidoAlCambiar(window(), [this] {
        Apariencia::actual().usar(elegidas);
        Apariencia::actual().guardar();
    });
    QGuiApplication::restoreOverrideCursor();
    mostrar();
    avisoBreve(this, aviso);
}

// Al entrar al apartado se parte del diseño actual.
void PantallaApariencia::showEvent(QShowEvent *e)
{
    FondoAcceso::showEvent(e);
    if (e->spontaneous()) return; // Solo se restauró la ventana: se conserva lo elegido.
    elegidas = Apariencia::actual().preferencias();
    mostrar();
}

void PantallaApariencia::resizeEvent(QResizeEvent *e)
{
    FondoAcceso::resizeEvent(e);
    ajustarVistaPrevia();
}

// El ancho depende de la ventana y también de la letra.
void PantallaApariencia::ajustarVistaPrevia()
{
    const int angosta = qMax(qMax(300, width() * 2 / 5), derecha->minimumSizeHint().width());
    derecha->setFixedWidth(width() < medida(820) ? angosta : 400);
}

void abrirApariencia(QWidget *padre)
{
    QDialog d(padre);
    d.setObjectName("aparienciaVentana");
    d.setWindowTitle("Apariencia");
    auto *l = new QVBoxLayout(&d);
    l->setContentsMargins(0, 0, 0, 0);
    l->setSpacing(0);
    l->addWidget(new PantallaApariencia, 1);
    auto *barra = new QFrame;
    barra->setObjectName("barraDialogo");
    auto *acciones = new QHBoxLayout(barra);
    acciones->setContentsMargins(Espacio::xl, Espacio::m, Espacio::xl, Espacio::m);
    acciones->addStretch();
    auto *cerrar = new QPushButton("Volver al inicio de sesión");
    cerrar->setCursor(Qt::PointingHandCursor);
    acciones->addWidget(cerrar);
    l->addWidget(barra);
    QObject::connect(cerrar, &QPushButton::clicked, &d, &QDialog::accept);
    ajustarVentana(&d, 1080, 760);
    d.exec();
}
