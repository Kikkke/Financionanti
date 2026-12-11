#include "SelectorIconos.h"
#include "Apariencia.h"
#include "Presentacion.h"
#include <QButtonGroup>
#include <QLabel>
#include <QStyleOptionButton>
#include <QStylePainter>

namespace {
constexpr int arribaIcono = 9, arribaNombre = 41, orilla = 9;
}

BotonIcono::BotonIcono(const QString &nombre, DibujoIcono dibujo) : QPushButton(nombre), dibujo(dibujo)
{
    setProperty("opcionIcono", true);
    setCheckable(true);
    setCursor(Qt::PointingHandCursor);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
}

// Su ancho mínimo es el de la palabra más larga.
QSize BotonIcono::minimumSizeHint() const
{
    ensurePolished(); // Aplica antes la letra de la hoja de estilo.
    int ancho = 58;
    for (const QString &palabra : text().split(' ')) ancho = qMax(ancho, fontMetrics().horizontalAdvance(palabra) + 14);
    return QSize(ancho, minimumHeight());
}

void BotonIcono::ajustarAltura()
{
    ensurePolished();
    const QRect nombre = fontMetrics().boundingRect(QRect(0, 0, qMax(1, width() - 8), 1000), Qt::AlignHCenter | Qt::TextWordWrap, text());
    setMinimumHeight(arribaNombre + nombre.height() + orilla);
}

void BotonIcono::resizeEvent(QResizeEvent *e)
{
    QPushButton::resizeEvent(e);
    ajustarAltura();
}

void BotonIcono::changeEvent(QEvent *e)
{
    QPushButton::changeEvent(e);
    if (e->type() == QEvent::FontChange) ajustarAltura();
}

void BotonIcono::paintEvent(QPaintEvent *)
{
    // El fondo y el borde son los de cualquier botón; el contenido se dibuja aquí.
    QStylePainter p(this);
    QStyleOptionButton caja;
    initStyleOption(&caja);
    caja.text.clear();
    p.drawControl(QStyle::CE_PushButton, caja);

    const QColor color = colorTema(isChecked() ? "acentoClaro" : "texto");
    p.setPen(color);
    p.drawText(QRect(4, arribaNombre, width() - 8, height() - arribaNombre), Qt::AlignHCenter | Qt::AlignTop | Qt::TextWordWrap, text());
    p.setRenderHint(QPainter::Antialiasing);
    p.translate((width() - 34) / 2.0, arribaIcono);
    p.setPen(QPen(color, 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    dibujo(p, color);
}

SelectorIconos::SelectorIconos(const QString &titulo, const QList<QPair<QString, DibujoIcono>> &opciones,
                               std::function<void(int)> elegir)
{
    setProperty("selectorIconos", true);
    setAccessibleName(titulo);
    auto *l = new QVBoxLayout(this);
    l->setContentsMargins(0, 0, 0, 0);
    l->setSpacing(Espacio::s);
    auto *nombre = new QLabel(titulo);
    nombre->setObjectName("caption");
    l->addWidget(nombre);
    rejilla = new QGridLayout;
    rejilla->setSpacing(Espacio::s);
    l->addLayout(rejilla);
    botones = new QButtonGroup(this); // Solo uno puede quedar marcado.
    for (const auto &opcion : opciones) {
        auto *b = new BotonIcono(opcion.first, opcion.second);
        b->setAccessibleDescription(titulo);
        b->setParent(this);
        botones->addButton(b, botones->buttons().size());
    }
    connect(botones, &QButtonGroup::idClicked, this, elegir);
    connect(&Apariencia::actual(), &Apariencia::cambiada, this, [this] { distribuir(); });
    distribuir();
}

void SelectorIconos::poner(int indice)
{
    if (auto *b = botones->button(indice)) b->setChecked(true);
}

void SelectorIconos::permitir(int indice, bool visible)
{
    botones->button(indice)->setVisible(visible);
    distribuir();
}

// Puede estrecharse hasta que su botón más ancho quede solo en la fila.
QSize SelectorIconos::minimumSizeHint() const
{
    int ancho = 0;
    for (auto *b : botones->buttons()) ancho = qMax(ancho, b->minimumSizeHint().width());
    return QSize(ancho, layout()->minimumSize().height());
}

void SelectorIconos::distribuir()
{
    QList<QAbstractButton *> visibles;
    for (auto *b : botones->buttons())
        if (!b->isHidden()) visibles << b;
    const int n = visibles.size();
    int c = qBound(1, (width() + Espacio::s) / (minimumSizeHint().width() + Espacio::s), n);
    const int filas = (n + c - 1) / c;
    c = (n + filas - 1) / filas; // Filas parejas: ocho botones quedan de cuatro en cuatro.
    if (c == columnas && n == cantidad) return;
    columnas = c;
    cantidad = n;
    for (auto *b : botones->buttons()) rejilla->removeWidget(b);
    for (int i = 0; i < n; ++i) rejilla->addWidget(visibles[i], i / c, i % c);
    for (int i = 0; i < rejilla->columnCount(); ++i) rejilla->setColumnStretch(i, i < c ? 1 : 0);
}

void SelectorIconos::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    distribuir();
}
