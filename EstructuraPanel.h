#pragma once
#include "Presentacion.h"
#include "IconosVisuales.h"
#include "AvatarUsuario.h"
#include "Animaciones.h"
#include <QAbstractButton>
#include <QButtonGroup>
#include <QLinearGradient>
#include <QPropertyAnimation>
#include <QScrollBar>
#include <QVariantAnimation>
#include <QFrame>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QPainter>
#include <QPixmap>
#include <QPushButton>
#include <QResizeEvent>
#include <QScrollArea>
#include <QVBoxLayout>
#include <functional>

// Piezas de la Fase 2 que ordenan la estructura de los paneles: navegación lateral con iconos,
// bloque del usuario, encabezado único de página, listas en filas y paginación.

// Icono de la barra lateral: el mismo dibujo vectorial en gris (normal) y en cobre (apartado
// activo). Se pinta a 3× para que siga nítido con cualquier escala de Windows. El lienzo es un
// poco más ancho que el dibujo (46 × 40) para dejar aire entre el icono y el texto.
inline QIcon iconoNavegacion(int tipo, const Apariencia &apariencia = Apariencia::actual())
{
    QIcon icono;
    const qreal escala = 3;
    for (bool activo : {false, true}) {
        QPixmap lienzo(QSize(46, 40) * escala);
        lienzo.setDevicePixelRatio(escala);
        lienzo.fill(Qt::transparent);
        QPainter p(&lienzo);
        p.setRenderHint(QPainter::Antialiasing);
        dibujarIcono(p, tipo, apariencia.color(activo ? "acento" : "tenue"), 2.4);
        p.end();
        icono.addPixmap(lienzo, QIcon::Normal, activo ? QIcon::On : QIcon::Off);
    }
    return icono;
}

// Botón de la barra lateral con icono. El texto no cambia: las pruebas buscan los apartados por él.
inline QPushButton *botonNavegacion(QBoxLayout *l, const QString &texto, int icono, bool marcable = true)
{
    auto *b = new QPushButton(texto);
    b->setAccessibleName(texto); // El menú solo con iconos esconde el texto, no el nombre.
    b->setCheckable(marcable);
    b->setCursor(Qt::PointingHandCursor);
    alCambiarApariencia(b, [b, icono] { b->setIcon(iconoNavegacion(icono)); });
    b->setIconSize(QSize(23, 20));
    l->addWidget(b);
    return b;
}

// Franja cobre del apartado activo. Es un widget aparte, encima de la barra lateral, para poder
// deslizarla de un botón al otro (220 ms) en lugar de que salte. Sin animaciones, solo se coloca.
class IndicadorNavegacion : public QWidget
{
public:
    IndicadorNavegacion(QButtonGroup *grupo, QWidget *lateral) : QWidget(lateral), grupo(grupo)
    {
        setObjectName("indicadorNavegacion");
        setAttribute(Qt::WA_TransparentForMouseEvents);
        for (auto *b : grupo->buttons()) b->installEventFilter(this);
        QObject::connect(grupo, &QButtonGroup::buttonToggled, this, [this](QAbstractButton *b, bool marcado) {
            if (marcado) colocar(b, true);
        });
        hide();
    }
protected:
    bool eventFilter(QObject *o, QEvent *e) override
    {
        // Al moverse o cambiar de tamaño el botón activo (ventana, escala), la franja lo sigue sin animar.
        auto *b = qobject_cast<QAbstractButton *>(o);
        if (b && b->isChecked() && (e->type() == QEvent::Move || e->type() == QEvent::Resize || e->type() == QEvent::Show))
            colocar(b, false);
        return false;
    }
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(Qt::NoPen);
        p.setBrush(colorTema("acento"));
        p.drawRoundedRect(QRectF(rect()), 1.5, 1.5);
    }
private:
    void colocar(QAbstractButton *b, bool animar)
    {
        const QPoint origen = b->mapTo(parentWidget(), QPoint(0, 0));
        const QRect destino(origen.x() + 1, origen.y() + 10, 3, qMax(8, b->height() - 20));
        if (animacion) animacion->stop();
        if (!animar || !isVisible() || !animacionesActivas()) { setGeometry(destino); show(); raise(); return; }
        animacion = new QPropertyAnimation(this, "geometry", this);
        animacion->setDuration(220);
        animacion->setStartValue(geometry());
        animacion->setEndValue(destino);
        animacion->setEasingCurve(QEasingCurve::OutCubic);
        animacion->start(QAbstractAnimation::DeleteWhenStopped);
        raise();
    }
    QButtonGroup *grupo;
    QPointer<QPropertyAnimation> animacion;
};

// Menú lateral. Muestra solo los iconos si así se eligió en «Apariencia» o si la ventana es angosta;
// entonces el nombre de cada apartado aparece al pasar el puntero. Si la ventana es baja, se desplaza.
class MenuLateral : public QScrollArea
{
public:
    MenuLateral(QFrame *contenido, QWidget *panel) : contenido(contenido), panel(panel)
    {
        setWidget(contenido);
        setWidgetResizable(true);
        setFocusPolicy(Qt::NoFocus);
        setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        // Al aparecer la barra de desplazamiento, se suma su ancho para que no tape los botones.
        QObject::connect(verticalScrollBar(), &QScrollBar::rangeChanged, this, [this] { fijarAncho(); });
        alCambiarApariencia(this, [this] { medir(); acomodar(); });
        panel->installEventFilter(this);
    }
protected:
    bool eventFilter(QObject *o, QEvent *e) override
    {
        if (o == panel && e->type() == QEvent::Resize) {
            angosta = panel->width() - anchoCompleto < anchoMinimoPagina;
            acomodar();
        }
        return QScrollArea::eventFilter(o, e);
    }
private:
    static constexpr int anchoMinimoPagina = 640; // Lo que necesita la página para verse bien.

    void mostrarTextos(bool completo)
    {
        conTextos = completo;
        for (auto *l : contenido->findChildren<QLabel *>())
            if (!l->text().isEmpty()) l->setVisible(completo);
        for (auto *b : contenido->findChildren<QPushButton *>()) {
            b->setText(completo ? b->accessibleName() : QString());
            b->setToolTip(completo ? QString() : b->accessibleName());
            b->setStyleSheet(completo ? QString() : QStringLiteral("text-align: center;"));
        }
    }
    // Ancho del menú con textos: 206 o más, si la letra elegida lo necesita.
    void medir()
    {
        mostrarTextos(true);
        anchoCompleto = 206;
        for (auto *l : contenido->findChildren<QLabel *>())
            if (!l->text().isEmpty() && !l->wordWrap()) anchoCompleto = qMax(anchoCompleto, l->sizeHint().width() + 32);
        for (auto *b : contenido->findChildren<QPushButton *>()) anchoCompleto = qMax(anchoCompleto, b->sizeHint().width() + 32);
        if (panel->isVisible()) angosta = panel->width() - anchoCompleto < anchoMinimoPagina;
    }
    void acomodar()
    {
        const bool completo = Apariencia::actual().preferencias().menuCompleto && !angosta;
        if (completo != conTextos) mostrarTextos(completo);
        contenido->setFixedWidth(completo ? anchoCompleto : 88);
        fijarAncho();
    }
    void fijarAncho()
    {
        const bool desplaza = verticalScrollBar()->maximum() > 0;
        setFixedWidth(contenido->width() + (desplaza ? verticalScrollBar()->sizeHint().width() : 0));
    }
    QFrame *contenido;
    QWidget *panel;
    int anchoCompleto = 206;
    bool angosta = false, conTextos = true;
};

// Logotipo, nombre y eslogan pequeño de la parte alta de la barra lateral.
inline void marcaLateral(QVBoxLayout *menu, QWidget *logo)
{
    menu->addWidget(logo);
    auto *nombre = new QLabel(QStringLiteral("FinancionantiMex"));
    nombre->setObjectName("brandSidebar");
    menu->addWidget(nombre);
    auto *eslogan = new QLabel(QStringLiteral("Una forma impresionanti de obtener un préstamo"));
    eslogan->setObjectName("esloganLateral");
    eslogan->setWordWrap(true);
    menu->addWidget(eslogan);
}

// Bloque del usuario al pie de la barra lateral: avatar, saludo, rol y «Cerrar sesión».
struct BloqueUsuario {
    AvatarCliente *avatar;
    QLabel *saludo;
    QPushButton *salir;
};
inline BloqueUsuario bloqueUsuario(QVBoxLayout *menu, const QString &rol)
{
    auto *marco = new QFrame;
    marco->setObjectName("bloqueUsuario");
    auto *v = new QVBoxLayout(marco);
    v->setContentsMargins(0, Espacio::l, 0, 0);
    v->setSpacing(Espacio::m);
    auto *fila = new QHBoxLayout;
    fila->setSpacing(Espacio::m);
    auto *avatar = new AvatarCliente;
    avatar->setFixedSize(40, 40);
    fila->addWidget(avatar, 0, Qt::AlignVCenter);
    auto *textos = new QVBoxLayout;
    textos->setSpacing(2);
    auto *saludo = new QLabel;
    saludo->setObjectName("usuarioLateral");
    saludo->setTextFormat(Qt::PlainText);
    saludo->setWordWrap(true);
    textos->addWidget(saludo);
    auto *papel = new QLabel(rol);
    papel->setObjectName("rolLateral");
    textos->addWidget(papel);
    fila->addLayout(textos, 1);
    v->addLayout(fila);
    auto *salir = botonNavegacion(v, QStringLiteral("Cerrar sesión"), 23, false);
    menu->addWidget(marco);
    return {avatar, saludo, salir};
}

// ¿La categoría solo repite el inicio del título? («CLIENTES» sobre «Clientes»). Entonces sobra.
inline bool categoriaRepetida(const QString &categoria, const QString &titulo)
{
    const auto sinAcentos = [](const QString &s) {
        QString r;
        for (const QChar c : s.normalized(QString::NormalizationForm_D))
            if (c.category() != QChar::Mark_NonSpacing) r += c;
        return r.toCaseFolded().simplified();
    };
    const QString c = sinAcentos(categoria), t = sinAcentos(titulo);
    return !c.isEmpty() && (t == c || t.startsWith(c + QLatin1Char(' ')));
}

// Encabezado único de página: categoría (solo si aporta algo distinto del título), título con la
// acción principal a su altura, descripción e icono en recuadro. Devuelve la fila de acciones.
inline QHBoxLayout *encabezadoPagina(QVBoxLayout *l, const QString &categoria, const QString &titulo,
                                     const QString &descripcion, int icono)
{
    auto *cabecera = new QHBoxLayout;
    cabecera->setSpacing(Espacio::l);
    auto *titulos = new QVBoxLayout;
    titulos->setSpacing(Espacio::m);
    if (!categoriaRepetida(categoria, titulo)) {
        auto *eyebrow = new QLabel(categoria);
        eyebrow->setObjectName("eyebrow");
        titulos->addWidget(eyebrow);
    }
    auto *filaTitulo = new FilaAdaptable(440, Espacio::l);
    auto *nombre = new QLabel(titulo);
    nombre->setObjectName("title");
    nombre->setWordWrap(true);
    filaTitulo->caja->addWidget(nombre, 1);
    auto *acciones = new QHBoxLayout;
    acciones->setSpacing(Espacio::s);
    filaTitulo->caja->addLayout(acciones);
    titulos->addWidget(filaTitulo);
    auto *detalle = new QLabel(descripcion);
    detalle->setObjectName("muted");
    detalle->setWordWrap(true);
    titulos->addWidget(detalle);
    cabecera->addLayout(titulos, 1);
    cabecera->addWidget(marcoIcono(icono, 64, 36), 0, Qt::AlignTop);
    l->addLayout(cabecera);
    return acciones;
}

// Texto de una sola línea que, si no cabe, termina en «…» en lugar de empujar la fila.
class TextoRecortado : public QLabel
{
public:
    explicit TextoRecortado(const QString &texto, const char *nombre = "") : QLabel(texto)
    {
        setObjectName(nombre);
        setTextFormat(Qt::PlainText);
        setToolTip(texto);
    }
    QSize minimumSizeHint() const override { return QSize(0, QLabel::minimumSizeHint().height()); }
protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        const QRect r = contentsRect();
        p.setPen(palette().color(foregroundRole()));
        p.drawText(r, alignment(), fontMetrics().elidedText(text(), Qt::ElideRight, r.width()));
    }
};

// Barra gris de una fila «fantasma» mientras se consulta. El reflejo lo mueve la lista (una sola
// animación para todas las barras) y se calcula en coordenadas de la lista, así cruza la fila entera.
class BarraFantasma : public QWidget
{
public:
    BarraFantasma(int ancho, int alto, bool circulo = false) : circulo(circulo)
    {
        setObjectName("barraFantasma");
        setFixedSize(ancho, alto);
    }
    void setBrillo(qreal posicion, QWidget *lista) { brillo = posicion; referencia = lista; update(); }
protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(Qt::NoPen);
        const QColor base = colorTema("realceFuerte");
        QBrush relleno(base);
        if (referencia && brillo >= 0) {
            // Banda clara de 160 px que recorre la lista de izquierda a derecha.
            const int x = mapTo(referencia, QPoint(0, 0)).x();
            const qreal centro = -160 + brillo * (referencia->width() + 320) - x;
            QLinearGradient g(centro - 160, 0, centro + 160, 0);
            g.setColorAt(0, base);
            g.setColorAt(0.5, colorTema("lineaFuerte"));
            g.setColorAt(1, base);
            relleno = QBrush(g);
        }
        p.setBrush(relleno);
        if (circulo) p.drawEllipse(rect());
        else p.drawRoundedRect(QRectF(rect()), height() / 2.0, height() / 2.0);
    }
private:
    bool circulo;
    qreal brillo = -1;
    QPointer<QWidget> referencia;
};

// Lista en filas con encabezado, como una tabla, pero cada celda es un widget (avatar, pastilla,
// botones). Las columnas «secundarias» se ocultan cuando la lista es angosta; su dato sigue en la ficha.
struct ColumnaLista {
    QString titulo;
    int ancho = 0;              // 0: la columna ocupa el espacio libre.
    bool secundaria = false;
    Qt::Alignment alineacion = Qt::AlignLeft;
};
class ListaFilas : public QFrame
{
public:
    explicit ListaFilas(const QList<ColumnaLista> &columnas, int corte = 820, QWidget *parent = nullptr)
        : QFrame(parent), columnas(columnas), corte(corte)
    {
        setObjectName("listaFilas");
        raiz = new QVBoxLayout(this);
        raiz->setContentsMargins(0, 0, 0, 0);
        raiz->setSpacing(0);
        QList<QWidget *> titulos;
        for (const auto &c : columnas) {
            auto *t = new QLabel(c.titulo);
            t->setObjectName("encabezadoLista");
            titulos << t;
        }
        cabecera = fila(titulos, "cabeceraLista");
        raiz->addWidget(cabecera);
        QObject::connect(&Apariencia::actual(), &Apariencia::cambiada, this, [this] { adaptar(); });
    }
    // Sustituye el título de una columna por un control (por ejemplo, un encabezado que ordena
    // o filtra, como en Clientes). Conserva el ancho y la alineación de la columna.
    void ponerEncabezado(int columna, QWidget *control)
    {
        auto celdas = cabecera->findChildren<QWidget *>("celdaLista", Qt::FindDirectChildrenOnly);
        if (columna < 0 || columna >= celdas.size() || columna >= columnas.size()) return;
        auto *cl = static_cast<QHBoxLayout *>(celdas[columna]->layout());
        while (auto *item = cl->takeAt(0)) { if (auto *w = item->widget()) w->deleteLater(); delete item; }
        if (columnas[columna].ancho > 0) cl->addWidget(control, 0, columnas[columna].alineacion | Qt::AlignVCenter);
        else cl->addWidget(control, 1);
    }
    // Angosta: las columnas secundarias (y sus encabezados) están ocultas.
    bool angosta() const { return width() < medida(corte); }
    // Puede estrecharse: si hace falta, cada fila se acomoda en dos renglones.
    QSize minimumSizeHint() const override { return QSize(0, QFrame::minimumSizeHint().height()); }
    // Aviso al cruzar el corte, para que la página ajuste sus encabezados.
    std::function<void(bool)> alCambiarAncho;
    void agregarFila(const QList<QWidget *> &celdas)
    {
        auto *f = fila(celdas, "filaLista");
        f->setAttribute(Qt::WA_Hover);
        filas << f;
        raiz->addWidget(f);
        adaptar();
    }
    // Las filas salen del árbol de widgets al instante (las pruebas no ven botones viejos)
    // y se destruyen después, por si alguna señal suya sigue en curso.
    void limpiar()
    {
        if (brillo) brillo->stop();
        for (auto *f : filas) { f->hide(); f->setParent(nullptr); f->deleteLater(); }
        filas.clear();
    }
    // Filas grises con la forma de la tabla mientras llega la consulta; limpiar() las retira.
    void mostrarCarga(int cuantas = 6)
    {
        limpiar();
        for (int i = 0; i < cuantas; ++i) {
            QList<QWidget *> celdas;
            for (const auto &c : columnas) {
                if (c.ancho == 0) {
                    auto *persona = new QWidget;
                    persona->setObjectName("personaFila");
                    auto *h = new QHBoxLayout(persona);
                    h->setContentsMargins(0, 0, 0, 0);
                    h->setSpacing(Espacio::m);
                    h->addWidget(new BarraFantasma(36, 36, true));
                    auto *v = new QVBoxLayout;
                    v->setSpacing(8);
                    v->addWidget(new BarraFantasma(150 + (i % 3) * 30, 12));
                    v->addWidget(new BarraFantasma(110 + (i % 2) * 40, 10));
                    h->addLayout(v);
                    h->addStretch();
                    celdas << persona;
                } else {
                    celdas << new BarraFantasma(qMin(c.ancho - 20, c.titulo.isEmpty() ? 120 : 80), c.titulo.isEmpty() ? 30 : 12);
                }
            }
            agregarFila(celdas);
        }
        if (!animacionesActivas()) return;
        brillo = new QVariantAnimation(this);
        brillo->setDuration(1300);
        brillo->setStartValue(0.0);
        brillo->setEndValue(1.0);
        brillo->setLoopCount(-1);
        QObject::connect(brillo, &QVariantAnimation::valueChanged, this, [this](const QVariant &v) {
            // BarraFantasma no lleva Q_OBJECT: se busca por nombre y se convierte.
            for (auto *b : findChildren<QWidget *>(QStringLiteral("barraFantasma"))) static_cast<BarraFantasma *>(b)->setBrillo(v.toReal(), this);
        });
        brillo->start(QAbstractAnimation::DeleteWhenStopped);
    }
protected:
    void resizeEvent(QResizeEvent *e) override
    {
        QFrame::resizeEvent(e);
        adaptar();
    }
private:
    QFrame *fila(const QList<QWidget *> &celdas, const char *nombre)
    {
        auto *f = new QFrame;
        f->setObjectName(nombre);
        auto *h = new QBoxLayout(QBoxLayout::LeftToRight, f);
        // Filas compactas (unos 52 px): 8 px arriba y abajo; el encabezado conserva 12 px.
        const int vertical = qstrcmp(nombre, "filaLista") == 0 ? Espacio::s : Espacio::m;
        h->setContentsMargins(Espacio::l, vertical, Espacio::l, vertical);
        h->setSpacing(Espacio::l);
        // La primera columna ocupa el espacio libre; las demás van juntas para poder bajar de renglón.
        auto *resto = new QHBoxLayout;
        resto->setSpacing(Espacio::l);
        const int cuantas = qMin(celdas.size(), columnas.size());
        for (int i = 0; i < cuantas; ++i) {
            const auto &c = columnas[i];
            auto *celda = new QWidget;
            celda->setObjectName("celdaLista");
            celda->setProperty("secundaria", c.secundaria);
            celda->setProperty("vacia", qstrcmp(nombre, "cabeceraLista") == 0 && c.titulo.isEmpty() && c.ancho > 0);
            auto *cl = new QHBoxLayout(celda);
            cl->setContentsMargins(0, 0, 0, 0);
            if (c.ancho > 0) {
                celda->setProperty("ancho", c.ancho);
                celda->setFixedWidth(medida(c.ancho));
                cl->addWidget(celdas[i], 0, c.alineacion | Qt::AlignVCenter);
            } else {
                cl->addWidget(celdas[i], 1);
            }
            if (i == 0) { h->addWidget(celda, 1); h->addLayout(resto); continue; }
            if (i == cuantas - 1) resto->addStretch(); // En dos renglones, la última queda a la derecha.
            resto->addWidget(celda);
        }
        return f;
    }
    void adaptar()
    {
        const bool estrecha = angosta();
        int ocupado = 2 * Espacio::l; // Márgenes y columnas de ancho fijo.
        for (const auto &c : columnas)
            if (c.ancho > 0 && !(estrecha && c.secundaria)) ocupado += medida(c.ancho) + Espacio::l;
        const bool dosRenglones = width() - ocupado < medida(200);
        for (auto *celda : findChildren<QWidget *>("celdaLista")) {
            if (const int ancho = celda->property("ancho").toInt()) celda->setFixedWidth(medida(ancho));
            if (celda->property("secundaria").toBool()) celda->setVisible(!estrecha);
            if (celda->property("vacia").toBool()) celda->setVisible(!dosRenglones);
        }
        for (auto *f : filas)
            static_cast<QBoxLayout *>(f->layout())->setDirection(dosRenglones ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight);
        if (estrecha != ultimaAngosta) { ultimaAngosta = estrecha; if (alCambiarAncho) alCambiarAncho(estrecha); }
    }
    QList<ColumnaLista> columnas;
    int corte;
    QVBoxLayout *raiz;
    QFrame *cabecera = nullptr;
    bool ultimaAngosta = false;
    QList<QFrame *> filas;
    QPointer<QVariantAnimation> brillo;
};

// Celda principal de una fila de persona: avatar pequeño con foto o iniciales, nombre y correo.
// Ambos textos terminan en «…» si no caben; el texto completo queda en la descripción emergente.
inline QWidget *celdaPersona(const QString &foto, const QString &nombre, const QString &paterno,
                             const QString &completo, const QString &correo)
{
    auto *celda = new QWidget;
    celda->setObjectName("personaFila");
    auto *h = new QHBoxLayout(celda);
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(Espacio::m);
    auto *avatar = new AvatarCliente;
    avatar->setFixedSize(36, 36);
    avatar->setFoto(QPixmap(foto));
    avatar->setIniciales(nombre, paterno);
    h->addWidget(avatar, 0, Qt::AlignVCenter);
    auto *textos = new QVBoxLayout;
    textos->setSpacing(2);
    textos->addWidget(new TextoRecortado(completo, "nombreFila"));
    textos->addWidget(new TextoRecortado(correo, "detalleFila"));
    h->addLayout(textos, 1);
    return celda;
}

// Celda de dos renglones: dato principal y detalle en gris, recortados si no caben.
inline QWidget *celdaTextos(const QString &principal, const QString &detalle, Qt::Alignment alineacion = Qt::AlignLeft)
{
    auto *celda = new QWidget;
    celda->setObjectName("textosFila");
    auto *v = new QVBoxLayout(celda);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(2);
    for (auto *t : {new TextoRecortado(principal, "nombreFila"), new TextoRecortado(detalle, "detalleFila")}) {
        t->setAlignment(alineacion | Qt::AlignVCenter);
        v->addWidget(t);
    }
    return celda;
}

// Registros por página en Clientes y Administradores (acordado con el dueño del proyecto).
constexpr int filasPorPagina = 25;

// «Mostrando 3 de 10 clientes» si todo cabe en una página; si no, el intervalo visible
// («Mostrando 26–50 de 80 clientes») y, con filtros, cuántos hay en total.
inline QString textoContador(int primero, int filtrados, int total, const QString &plural)
{
    if (filtrados <= filasPorPagina)
        return QStringLiteral("Mostrando %1 de %2 %3").arg(filtrados).arg(total).arg(plural);
    QString texto = QStringLiteral("Mostrando %1–%2 de %3 %4").arg(primero + 1)
                        .arg(qMin(primero + filasPorPagina, filtrados)).arg(filtrados).arg(plural);
    if (filtrados < total) texto += QStringLiteral(" · %1 en total").arg(total);
    return texto;
}

// Al cambiar de página, la vista sube hasta el contador para empezar a leer desde la primera fila.
// Entrega B: el área se desliza (desplazarSuave) en lugar de saltar; mismo criterio que ensureWidgetVisible.
inline void desplazarHasta(QWidget *w)
{
    for (QWidget *p = w ? w->parentWidget() : nullptr; p; p = p->parentWidget())
        if (auto *area = qobject_cast<QScrollArea *>(p)) {
            if (!area->widget()) return;
            const QRect zona(w->mapTo(area->widget(), QPoint(0, 0)), w->size());
            auto *barra = area->verticalScrollBar();
            const int alto = area->viewport()->height(), margen = Espacio::xl;
            int valor = barra->value();
            if (zona.top() - margen < valor) valor = zona.top() - margen;
            else if (zona.bottom() + margen > valor + alto) valor = qMin(zona.top() - margen, zona.bottom() + margen - alto);
            desplazarSuave(barra, valor);
            return;
        }
}

// Entrega B: la fila de una ListaFilas que contiene a «w» (p. ej. su botón Eliminar), o nullptr.
inline QWidget *filaDeLista(QWidget *w)
{
    for (QWidget *p = w; p; p = p->parentWidget())
        if (p->objectName() == QLatin1String("filaLista")) return p;
    return nullptr;
}

// Pie de paginación: «Página N de M» con Anterior y Siguiente. Se oculta si todo cabe en una página.
struct Paginacion {
    QWidget *fila;
    QLabel *texto;
    QPushButton *anterior, *siguiente;
};
inline Paginacion paginacion(QVBoxLayout *l, const QString &sufijo)
{
    auto *fila = new QWidget;
    fila->setObjectName("paginacionLista");
    auto *h = new QHBoxLayout(fila);
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(Espacio::s);
    auto *texto = new QLabel;
    texto->setObjectName("caption");
    h->addWidget(texto, 1);
    auto *anterior = new QPushButton(QStringLiteral("← Anterior"));
    anterior->setObjectName("anterior" + sufijo);
    auto *siguiente = new QPushButton(QStringLiteral("Siguiente →"));
    siguiente->setObjectName("siguiente" + sufijo);
    for (auto *b : {anterior, siguiente}) { b->setAutoDefault(false); b->setCursor(Qt::PointingHandCursor); h->addWidget(b); }
    l->addWidget(fila);
    return {fila, texto, anterior, siguiente};
}

// Ajusta el pie a la página vigente; devuelve el primer índice de la página.
inline int actualizarPaginacion(const Paginacion &p, int &pagina, int total, int porPagina)
{
    const int paginas = qMax(1, (total + porPagina - 1) / porPagina);
    pagina = qBound(0, pagina, paginas - 1);
    p.fila->setVisible(paginas > 1);
    p.texto->setText(QStringLiteral("Página %1 de %2").arg(pagina + 1).arg(paginas));
    p.anterior->setEnabled(pagina > 0);
    p.siguiente->setEnabled(pagina + 1 < paginas);
    return pagina * porPagina;
}
