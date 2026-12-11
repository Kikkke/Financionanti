#pragma once
#include "Presentacion.h"
#include "IconosVisuales.h"
#include "Animaciones.h"
#include <QAbstractButton>
#include <QApplication>
#include <QEvent>
#include <QFocusEvent>
#include <QFrame>
#include <QGraphicsOpacityEffect>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QTableWidget>
#include <QTimer>
#include <QVariantAnimation>

// Piezas comunes de la Fase 1: aviso breve de éxito, estado vacío, tablas uniformes y foco de teclado.
// Todas usan nombres de objeto propios para no alterar los estilos ni las pruebas existentes.

// Aviso breve («toast»): aparece abajo al centro de la ventana, no roba el foco ni bloquea
// clics y desaparece solo. Confirma que una operación terminó bien sin abrir otro diálogo.
class AvisoBreve : public QFrame
{
public:
    AvisoBreve(QWidget *ventana, const QString &texto, const char *tono) : QFrame(ventana)
    {
        setObjectName("avisoBreve");
        setProperty("tono", tono);
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setAccessibleName(texto);
        auto *l = new QHBoxLayout(this);
        l->setContentsMargins(Espacio::m, Espacio::m, Espacio::xl, Espacio::m);
        l->setSpacing(Espacio::m);
        auto *marca = new QLabel(qstrcmp(tono, "peligro") == 0 ? QStringLiteral("!") : QStringLiteral("✓"));
        marca->setObjectName("marcaAviso");
        marca->setAlignment(Qt::AlignCenter);
        marca->setFixedSize(26, 26);
        l->addWidget(marca);
        auto *t = new QLabel(texto);
        t->setObjectName("textoAviso");
        t->setTextFormat(Qt::PlainText);
        l->addWidget(t);
        adjustSize();
        colocar();
        ventana->installEventFilter(this);
        raise();
        show();
        auto *efecto = new QGraphicsOpacityEffect(this);
        setGraphicsEffect(efecto);
        auto *entrada = new QPropertyAnimation(efecto, "opacity", this);
        entrada->setDuration(180);
        entrada->setStartValue(0.0);
        entrada->setEndValue(1.0);
        entrada->start(QAbstractAnimation::DeleteWhenStopped);
        // Entrega B: además del fundido, sube 14 px desde abajo hasta su lugar.
        if (animacionesActivas()) {
            auto *subida = new QVariantAnimation(this);
            subida->setDuration(220);
            subida->setStartValue(14.0);
            subida->setEndValue(0.0);
            subida->setEasingCurve(QEasingCurve::OutCubic);
            QObject::connect(subida, &QVariantAnimation::valueChanged, this, [this](const QVariant &v) { desfase = qRound(v.toReal()); colocar(); });
            subida->start(QAbstractAnimation::DeleteWhenStopped);
        }
        QTimer::singleShot(3200, this, [this, efecto] {
            auto *salida = new QPropertyAnimation(efecto, "opacity", this);
            salida->setDuration(260);
            salida->setStartValue(1.0);
            salida->setEndValue(0.0);
            QObject::connect(salida, &QPropertyAnimation::finished, this, &QObject::deleteLater);
            salida->start(QAbstractAnimation::DeleteWhenStopped);
        });
    }
protected:
    bool eventFilter(QObject *o, QEvent *e) override
    {
        if (o == parentWidget() && e->type() == QEvent::Resize) colocar();
        return QFrame::eventFilter(o, e);
    }
private:
    void colocar()
    {
        if (auto *v = parentWidget()) move((v->width() - width()) / 2, v->height() - height() - Espacio::xxl + desfase);
    }
    int desfase = 0;
};

// Foco visible solo con teclado (como «:focus-visible» en la web). Al llegar con Tab, Mayús+Tab
// o un atajo, el botón o la casilla recibe focoTeclado=true y Tema.h le dibuja un borde claro.
// Con el ratón o al abrir una ventana no se marca, así nada parece seleccionado por error.
class FocoTeclado : public QObject
{
public:
    using QObject::QObject;
protected:
    bool eventFilter(QObject *o, QEvent *e) override
    {
        if (e->type() == QEvent::FocusIn || e->type() == QEvent::FocusOut) {
            if (auto *b = qobject_cast<QAbstractButton *>(o)) {
                const Qt::FocusReason razon = static_cast<QFocusEvent *>(e)->reason();
                const bool teclado = e->type() == QEvent::FocusIn
                    && (razon == Qt::TabFocusReason || razon == Qt::BacktabFocusReason || razon == Qt::ShortcutFocusReason);
                if (b->property("focoTeclado").toBool() != teclado) {
                    b->setProperty("focoTeclado", teclado);
                    b->style()->unpolish(b);
                    b->style()->polish(b);
                    b->update();
                }
            }
        }
        return QObject::eventFilter(o, e);
    }
};

// Se instala una vez en main.cpp para toda la aplicación.
inline void activarFocoTeclado(QApplication &app)
{
    app.installEventFilter(new FocoTeclado(&app));
}

// Muestra el aviso en la ventana del widget indicado; sustituye al anterior si seguía visible.
inline void avisoBreve(QWidget *origen, const QString &texto, const char *tono = "exito")
{
    if (!origen) return;
    QWidget *ventana = origen->window();
    for (auto *anterior : ventana->findChildren<QFrame *>("avisoBreve", Qt::FindDirectChildrenOnly)) anterior->deleteLater();
    new AvisoBreve(ventana, texto, tono);
}

// Estado vacío: el mismo QLabel de siempre (las pruebas lo buscan por nombre y leen su texto),
// ahora en una tarjeta punteada con icono arriba y, si se pide, un botón de acción abajo.
class MensajeVacio : public QLabel
{
public:
    explicit MensajeVacio(int icono, QWidget *parent = nullptr) : QLabel(parent)
    {
        setProperty("vacio", true);
        setTextFormat(Qt::PlainText);
        setWordWrap(true);
        setAlignment(Qt::AlignHCenter | Qt::AlignTop);
        marco = marcoIcono(icono, 56, 32);
        marco->setParent(this);
        ajustarMargenes();
        QObject::connect(&Apariencia::actual(), &Apariencia::cambiada, this, [this] { if (!titulo.isEmpty()) setMensaje(titulo, detalle); });
    }
    // Título en claro y explicación en gris debajo, como los estados vacíos de las apps grandes.
    // El texto sigue empezando por el título, así quien lo lea (o una prueba) encuentra lo mismo.
    void setMensaje(const QString &nuevoTitulo, const QString &nuevoDetalle = {})
    {
        titulo = nuevoTitulo;
        detalle = nuevoDetalle;
        setTextFormat(Qt::RichText);
        QString html = Apariencia::actual().aplicar(QStringLiteral("<div style='font-size:16px;font-weight:600;color:{titulo};'>%1</div>")).arg(titulo.toHtmlEscaped());
        if (!detalle.isEmpty()) html += QStringLiteral("<div style='margin-top:6px;'>%1</div>").arg(detalle.toHtmlEscaped());
        setText(html);
    }
    // Botón opcional bajo el texto, por ejemplo «Crear simulación».
    QPushButton *accion(const QString &texto)
    {
        boton = new QPushButton(texto, this);
        boton->setObjectName("accionVacio");
        boton->setAutoDefault(false);
        boton->setCursor(Qt::PointingHandCursor);
        usarRol(boton, "principal");
        boton->adjustSize();
        conAccion = true;
        ajustarMargenes();
        return boton;
    }
    // La acción solo tiene sentido en algunos casos (sin datos sí; sin coincidencias no).
    void mostrarAccion(bool visible)
    {
        conAccion = visible;
        if (boton) boton->setVisible(visible);
        ajustarMargenes();
    }
protected:
    void resizeEvent(QResizeEvent *e) override
    {
        QLabel::resizeEvent(e);
        marco->move((width() - marco->width()) / 2, Espacio::xl);
        if (boton) boton->move((width() - boton->width()) / 2, height() - boton->height() - Espacio::xl);
    }
private:
    void ajustarMargenes()
    {
        const int abajo = Espacio::xl + (boton && conAccion ? boton->sizeHint().height() + Espacio::l : 0);
        setContentsMargins(Espacio::xl, Espacio::xl + marco->height() + Espacio::l, Espacio::xl, abajo);
        updateGeometry();
    }
    QFrame *marco = nullptr;
    QPushButton *boton = nullptr;
    bool conAccion = false;
    QString titulo, detalle;
};

// Alto de los renglones y del encabezado de una tabla: crecen con la letra elegida.
inline void altoTabla(QTableWidget *t, int renglon, int encabezado = 44)
{
    alCambiarApariencia(t, [t, renglon, encabezado] {
        t->verticalHeader()->setDefaultSectionSize(medida(renglon));
        t->horizontalHeader()->setFixedHeight(medida(encabezado));
    });
}

// Tablas uniformes: sin rejilla, filas alternas y cada encabezado alineado como sus datos
// (texto a la izquierda, importes a la derecha). El relleno de celdas y encabezados es el
// mismo (Tema.h), así el título queda exactamente sobre su columna.
inline void pulirTabla(QTableWidget *t, const QList<int> &derecha, const QList<int> &centro = {})
{
    t->setShowGrid(false);
    t->setAlternatingRowColors(true);
    t->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    t->horizontalHeader()->setHighlightSections(false);
    for (int c = 0; c < t->columnCount(); ++c) {
        auto *h = t->horizontalHeaderItem(c);
        if (!h) continue;
        const Qt::Alignment horizontal = derecha.contains(c) ? Qt::AlignRight : centro.contains(c) ? Qt::AlignHCenter : Qt::AlignLeft;
        h->setTextAlignment(horizontal | Qt::AlignVCenter);
    }
}
