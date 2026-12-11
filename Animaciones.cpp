#include "Animaciones.h"
#include <QApplication>
#include <QDialog>
#include <QEvent>
#include <QGraphicsOpacityEffect>
#include <QLayout>
#include <QPropertyAnimation>
#include <QScrollBar>
#include <QTableWidget>
#include <QLocale>
#include <QPainter>
#include <QRegularExpression>
#include <QStyle>
#include <QStyleOption>
#include <QTimer>
#include <QVariantAnimation>
#include <cmath>
#ifdef Q_OS_WIN
#include <windows.h>
#endif

bool animacionesActivas()
{
    if (!Apariencia::actual().preferencias().animaciones) return false;
    static const bool activas = [] {
        const QByteArray forzar = qgetenv("FINANCIONANTI_ANIMACIONES");
        if (forzar == "0") return false;
        if (forzar == "1") return true;
        // Las pruebas automáticas corren sin animaciones para que sus tiempos no varíen.
        if (QCoreApplication::applicationName().startsWith(QLatin1String("Pruebas"))) return false;
#ifdef Q_OS_WIN
        BOOL efectos = TRUE;
        if (SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &efectos, 0) && !efectos) return false;
#endif
        return true;
    }();
    return activas;
}

namespace {
// Repinta el botón con su estilo actualizado tras cambiar una propiedad usada por Tema.h.
void repulir(QWidget *w)
{
    w->style()->unpolish(w);
    w->style()->polish(w);
    w->update();
}

// Devuelve el widget a la posición que le da su layout (por si el diseño cambió durante la animación).
void reacomodar(QWidget *w)
{
    if (auto *padre = w->parentWidget(); padre && padre->layout()) {
        padre->layout()->invalidate();
        padre->layout()->activate();
    }
}

// Animación de 0 a 1 que se destruye sola al terminar.
QVariantAnimation *progreso(QObject *padre, int duracion, QEasingCurve curva = QEasingCurve::OutCubic)
{
    auto *a = new QVariantAnimation(padre);
    a->setDuration(duracion);
    a->setStartValue(0.0);
    a->setEndValue(1.0);
    a->setEasingCurve(curva);
    return a;
}

// Los diálogos aparecen con un fundido corto en lugar de surgir de golpe.
class AparicionDialogos : public QObject
{
public:
    using QObject::QObject;
protected:
    bool eventFilter(QObject *o, QEvent *e) override
    {
        if (e->type() == QEvent::Show && animacionesActivas()) {
            auto *d = qobject_cast<QDialog *>(o);
            if (d && d->isWindow() && !d->property("apareciendo").toBool()) {
                d->setProperty("apareciendo", true);
                d->setWindowOpacity(0.0);
                auto *a = progreso(d, 160);
                QObject::connect(a, &QVariantAnimation::valueChanged, d, [d](const QVariant &v) { d->setWindowOpacity(v.toReal()); });
                QObject::connect(a, &QVariantAnimation::finished, d, [d] { d->setWindowOpacity(1.0); d->setProperty("apareciendo", false); });
                a->start(QAbstractAnimation::DeleteWhenStopped);
            }
        }
        return QObject::eventFilter(o, e);
    }
};

// Círculo que gira dentro de un botón ocupado. Se coloca a la izquierda; Tema.h abre espacio
// con la propiedad ocupado=true. Se retira solo cuando el botón vuelve a estar habilitado.
class GiroOcupado : public QWidget
{
public:
    explicit GiroOcupado(QPushButton *b) : QWidget(b), boton(b)
    {
        setObjectName("giroOcupado");
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setFixedSize(16, 16);
        color = colorTema(b->property("rol").toString() == QLatin1String("principal") ? "acentoClaro" : "acento");
        b->installEventFilter(this);
        b->setProperty("ocupado", true);
        repulir(b);
        colocar();
        show();
        raise();
        if (animacionesActivas()) {
            auto *giro = new QVariantAnimation(this);
            giro->setDuration(900);
            giro->setStartValue(0.0);
            giro->setEndValue(360.0);
            giro->setLoopCount(-1);
            QObject::connect(giro, &QVariantAnimation::valueChanged, this, [this](const QVariant &v) { angulo = v.toReal(); update(); });
            giro->start();
        }
    }
protected:
    bool eventFilter(QObject *o, QEvent *e) override
    {
        if (o == boton) {
            if (e->type() == QEvent::EnabledChange && boton->isEnabled()) terminar();
            else if (e->type() == QEvent::Resize) colocar();
        }
        return false;
    }
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(color, 2, Qt::SolidLine, Qt::RoundCap));
        p.drawArc(QRectF(rect()).adjusted(2, 2, -2, -2), qRound(-angulo * 16), 270 * 16);
    }
public:
    void terminar()
    {
        boton->removeEventFilter(this);
        boton->setProperty("ocupado", false);
        repulir(boton);
        hide();
        deleteLater();
    }
private:
    void colocar() { move(14, (boton->height() - height()) / 2); }
    QPushButton *boton;
    QColor color;
    qreal angulo = 0;
};
}

void activarAnimaciones(QApplication &app)
{
    app.installEventFilter(new AparicionDialogos(&app));
    // Entrega B: efectos que Qt ya trae para desplegables y descripciones emergentes.
    if (animacionesActivas()) {
        QApplication::setEffectEnabled(Qt::UI_AnimateCombo);
        QApplication::setEffectEnabled(Qt::UI_AnimateTooltip);
        QApplication::setEffectEnabled(Qt::UI_FadeTooltip);
    }
}

namespace {
// Entrada común: fundido de 0 a 1 y un desplazamiento que se reduce a cero.
void entrada(QWidget *w, QPoint desplazamiento, int duracion)
{
    if (!w || !animacionesActivas() || w->property("entrando").toBool()) return;
    w->setProperty("entrando", true);
    // Se oculta ya (opacidad 0) para que no se vea un instante completo antes del fundido.
    auto *efecto = new QGraphicsOpacityEffect(w);
    efecto->setOpacity(0.0);
    w->setGraphicsEffect(efecto);
    QPointer<QGraphicsOpacityEffect> opacidad(efecto);
    const bool mover = !desplazamiento.isNull();
    // Se espera un ciclo: una página recién creada aún no está visible ni colocada por su layout.
    QTimer::singleShot(0, w, [w, opacidad, desplazamiento, mover, duracion] {
        const QPoint destino = w->pos();
        // Al terminar se retira el efecto: un QGraphicsOpacityEffect permanente haría más lento el dibujo.
        auto terminar = [w, destino, mover] {
            if (mover) { w->move(destino); reacomodar(w); }
            w->setGraphicsEffect(nullptr);
            w->setProperty("entrando", false);
        };
        if (!opacidad || !w->isVisible()) { terminar(); return; }
        auto *a = progreso(w, duracion);
        QObject::connect(a, &QVariantAnimation::valueChanged, w, [w, opacidad, destino, desplazamiento, mover](const QVariant &v) {
            const qreal t = v.toReal();
            if (opacidad) opacidad->setOpacity(t);
            if (mover) w->move(destino + desplazamiento * (1.0 - t));
        });
        QObject::connect(a, &QVariantAnimation::finished, w, terminar);
        a->start(QAbstractAnimation::DeleteWhenStopped);
    });
}

// Velo cobre sobre un widget o una zona: transparente al ratón y se borra solo.
class Velo : public QWidget
{
public:
    Velo(QWidget *padre, const QRect &zona) : QWidget(padre)
    {
        setObjectName("veloResalte");
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setGeometry(zona);
        show();
        raise();
        // Se mantiene un momento y luego se apaga: unos 2 s en total.
        auto *a = new QVariantAnimation(this);
        a->setDuration(2000);
        a->setStartValue(1.0);
        a->setEndValue(0.0);
        a->setKeyValueAt(0.3, 1.0);
        a->setEasingCurve(QEasingCurve::InOutQuad);
        QObject::connect(a, &QVariantAnimation::valueChanged, this, [this](const QVariant &v) { intensidad = v.toReal(); update(); });
        QObject::connect(a, &QVariantAnimation::finished, this, &QObject::deleteLater);
        a->start(QAbstractAnimation::DeleteWhenStopped);
    }
protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QColor relleno = colorTema("acento", qRound(51 * intensidad));
        const QColor borde = colorTema("acento", qRound(191 * intensidad));
        p.setPen(QPen(borde, 1.5));
        p.setBrush(relleno);
        p.drawRoundedRect(QRectF(rect()).adjusted(1, 1, -1, -1), 8, 8);
    }
private:
    qreal intensidad = 1.0;
};

// Gira el icono de un botón «Actualizar». Da al menos una vuelta y sigue mientras esté deshabilitado.
class GiroIcono : public QObject
{
public:
    explicit GiroIcono(QPushButton *b) : QObject(b), boton(b), original(b->icon())
    {
        const qreal escala = b->devicePixelRatioF();
        base = original.pixmap(b->iconSize(), escala);
        auto *a = new QVariantAnimation(this);
        a->setDuration(650);
        a->setStartValue(0.0);
        a->setEndValue(360.0);
        a->setEasingCurve(QEasingCurve::InOutSine);
        QObject::connect(a, &QVariantAnimation::valueChanged, this, [this](const QVariant &v) { dibujar(v.toReal()); });
        // Al completar una vuelta: si la consulta sigue (botón deshabilitado), otra vuelta; si no, se termina.
        QObject::connect(a, &QVariantAnimation::finished, this, [this, a] {
            if (!boton->isEnabled()) { a->start(); return; }
            boton->setIcon(original);
            deleteLater();
        });
        a->start();
    }
private:
    void dibujar(qreal angulo)
    {
        QPixmap girado(base.size());
        girado.setDevicePixelRatio(base.devicePixelRatio());
        girado.fill(Qt::transparent);
        QPainter p(&girado);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        p.setRenderHint(QPainter::Antialiasing);
        const QSizeF tam = QSizeF(base.size()) / base.devicePixelRatio();
        p.translate(tam.width() / 2, tam.height() / 2);
        p.rotate(angulo);
        p.translate(-tam.width() / 2, -tam.height() / 2);
        p.drawPixmap(0, 0, base);
        p.end();
        QIcon icono;
        // El mismo dibujo para habilitado y deshabilitado: así no se ve gris mientras consulta.
        icono.addPixmap(girado, QIcon::Normal);
        icono.addPixmap(girado, QIcon::Disabled);
        boton->setIcon(icono);
    }
    QPushButton *boton;
    QIcon original;
    QPixmap base;
};
}

void entradaSuave(QWidget *w, int desplazamiento, int duracion)
{
    entrada(w, QPoint(0, desplazamiento), duracion);
}

void entradaLateral(QWidget *w, int dx, int duracion)
{
    entrada(w, QPoint(dx, 0), duracion);
}

void salidaSuave(QWidget *fila, std::function<void()> despues, int duracion)
{
    if (!fila || !animacionesActivas() || !fila->isVisible() || fila->property("saliendo").toBool()) {
        if (despues) despues();
        return;
    }
    fila->setProperty("saliendo", true);
    auto *efecto = new QGraphicsOpacityEffect(fila);
    fila->setGraphicsEffect(efecto);
    const int alto = fila->height();
    auto *a = progreso(fila, duracion, QEasingCurve::InCubic);
    QPointer<QGraphicsOpacityEffect> opacidad(efecto);
    QObject::connect(a, &QVariantAnimation::valueChanged, fila, [fila, opacidad, alto](const QVariant &v) {
        const qreal t = v.toReal();
        if (opacidad) opacidad->setOpacity(1.0 - t);
        // La segunda mitad también cierra el hueco.
        fila->setMaximumHeight(qMax(0, qRound(alto * qMin(1.0, 2.0 * (1.0 - t)))));
    });
    // «despues» puede destruir la fila (recargar la lista); se llama al final, una sola vez.
    QObject::connect(a, &QVariantAnimation::finished, fila, [despues] { if (despues) despues(); });
    a->start(QAbstractAnimation::DeleteWhenStopped);
}

void colapsarFilaTabla(QTableWidget *tabla, int fila, std::function<void()> despues, int duracion)
{
    if (!tabla || fila < 0 || fila >= tabla->rowCount() || !animacionesActivas() || !tabla->isVisible()) {
        if (despues) despues();
        return;
    }
    const int alto = tabla->rowHeight(fila);
    QPointer<QWidget> celda = tabla->cellWidget(fila, tabla->columnCount() - 1);
    if (celda) celda->hide(); // los botones no se aplastan: desaparecen al empezar
    auto *a = progreso(tabla, duracion, QEasingCurve::InCubic);
    QObject::connect(a, &QVariantAnimation::valueChanged, tabla, [tabla, fila, alto](const QVariant &v) {
        if (fila < tabla->rowCount()) tabla->setRowHeight(fila, qMax(1, qRound(alto * (1.0 - v.toReal()))));
    });
    QObject::connect(a, &QVariantAnimation::finished, tabla, [despues] { if (despues) despues(); });
    a->start(QAbstractAnimation::DeleteWhenStopped);
}

void resaltar(QWidget *w)
{
    if (!w || !animacionesActivas() || !w->isVisible()) return;
    new Velo(w, w->rect());
}

void resaltarFilaTabla(QTableWidget *tabla, int fila)
{
    if (!tabla || fila < 0 || fila >= tabla->rowCount() || !animacionesActivas() || !tabla->isVisible()) return;
    auto *vista = tabla->viewport();
    const QRect zona(0, tabla->rowViewportPosition(fila), vista->width(), tabla->rowHeight(fila));
    if (zona.bottom() < 0 || zona.top() > vista->height()) return; // fuera de la vista
    new Velo(vista, zona);
}

void girarIconoAlPulsar(QPushButton *b)
{
    if (!b) return;
    QObject::connect(b, &QPushButton::clicked, b, [b] {
        if (!animacionesActivas() || b->findChild<QObject *>("giroIcono", Qt::FindDirectChildrenOnly)) return;
        (new GiroIcono(b))->setObjectName("giroIcono");
    });
}

void fundidoAlCambiar(QWidget *zona, std::function<void()> cambio, int duracion)
{
    if (!zona || !animacionesActivas() || !zona->isVisible()) {
        if (cambio) cambio();
        return;
    }
    const QPixmap antes = zona->grab();
    if (cambio) cambio();
    auto *capa = new QLabel(zona);
    capa->setObjectName("capaFundido");
    capa->setAttribute(Qt::WA_TransparentForMouseEvents);
    capa->setPixmap(antes);
    capa->setGeometry(zona->rect());
    capa->show();
    capa->raise();
    auto *efecto = new QGraphicsOpacityEffect(capa);
    capa->setGraphicsEffect(efecto);
    auto *a = new QPropertyAnimation(efecto, "opacity", capa);
    a->setDuration(duracion);
    a->setStartValue(1.0);
    a->setEndValue(0.0);
    a->setEasingCurve(QEasingCurve::InOutQuad);
    QObject::connect(a, &QPropertyAnimation::finished, capa, &QObject::deleteLater);
    a->start(QAbstractAnimation::DeleteWhenStopped);
}

void desplazarSuave(QScrollBar *barra, int valor, int duracion)
{
    if (!barra) return;
    valor = qBound(barra->minimum(), valor, barra->maximum());
    // Una animación anterior en curso se detiene: la nueva parte desde donde va.
    if (auto *anterior = barra->findChild<QPropertyAnimation *>("desplazamientoSuave", Qt::FindDirectChildrenOnly)) {
        anterior->stop();
        anterior->deleteLater();
    }
    if (!animacionesActivas() || !barra->isVisible() || qAbs(barra->value() - valor) < 4) { barra->setValue(valor); return; }
    auto *a = new QPropertyAnimation(barra, "value", barra);
    a->setObjectName("desplazamientoSuave");
    a->setDuration(duracion);
    a->setStartValue(barra->value());
    a->setEndValue(valor);
    a->setEasingCurve(QEasingCurve::OutCubic);
    a->start(QAbstractAnimation::DeleteWhenStopped);
}

void sacudir(QWidget *w)
{
    if (!w || !animacionesActivas() || !w->isVisible() || w->property("sacudiendo").toBool()) return;
    w->setProperty("sacudiendo", true);
    const QPoint origen = w->pos();
    auto *a = progreso(w, 320, QEasingCurve::Linear);
    QObject::connect(a, &QVariantAnimation::valueChanged, w, [w, origen](const QVariant &v) {
        const qreal t = v.toReal();
        w->move(origen.x() + qRound(8.0 * (1.0 - t) * std::sin(t * 3.14159265 * 6.0)), origen.y());
    });
    QObject::connect(a, &QVariantAnimation::finished, w, [w, origen] {
        w->move(origen);
        reacomodar(w);
        w->setProperty("sacudiendo", false);
    });
    a->start(QAbstractAnimation::DeleteWhenStopped);
}

void ocupableAlPulsar(QPushButton *b)
{
    if (!b) return;
    // Se revisa después del clic: si la operación deshabilitó el botón (o su diálogo), está trabajando.
    QObject::connect(b, &QPushButton::clicked, b, [b] {
        QTimer::singleShot(0, b, [b] {
            if (!b->isEnabled() && !b->findChild<QWidget *>("giroOcupado", Qt::FindDirectChildrenOnly)) new GiroOcupado(b);
        });
    });
}

void marcarOcupado(QPushButton *b, bool ocupado)
{
    if (!b) return;
    auto *giro = static_cast<GiroOcupado *>(b->findChild<QWidget *>("giroOcupado", Qt::FindDirectChildrenOnly));
    if (ocupado && !giro) new GiroOcupado(b);
    else if (!ocupado && giro) giro->terminar();
}

CifraAnimada::CifraAnimada(const QString &texto, QWidget *parent) : QLabel(texto, parent)
{
    setTextFormat(Qt::PlainText);
}

void CifraAnimada::animar(int duracion)
{
    if (animacion) animacion->stop();
    intermedio.clear();
    const QString final = text();
    static const QRegularExpression numero(QStringLiteral("[0-9][0-9,]*(\\.[0-9]+)?"));
    const auto m = numero.match(final);
    if (!animacionesActivas() || !m.hasMatch() || !isVisible()) { update(); return; }
    const QString antes = final.left(m.capturedStart()), despues = final.mid(m.capturedEnd());
    const int decimales = m.captured(1).isEmpty() ? 0 : int(m.captured(1).size()) - 1;
    const double valor = QString(m.captured(0)).remove(QLatin1Char(',')).toDouble();
    // Mismo formato que el valor final: con comas solo si él las trae (Actividad muestra «1466»).
    QLocale formato(QLocale::English, QLocale::UnitedStates);
    if (!m.captured(0).contains(QLatin1Char(','))) formato.setNumberOptions(QLocale::OmitGroupSeparator);
    auto *a = progreso(this, duracion);
    QObject::connect(a, &QVariantAnimation::valueChanged, this, [this, antes, despues, decimales, valor, final, formato](const QVariant &v) {
        // Si el texto cambió mientras contaba, se muestra el nuevo tal cual.
        if (text() != final) { intermedio.clear(); update(); return; }
        intermedio = antes + formato.toString(valor * v.toReal(), 'f', decimales) + despues;
        update();
    });
    QObject::connect(a, &QVariantAnimation::finished, this, [this] { intermedio.clear(); update(); });
    animacion = a;
    a->start(QAbstractAnimation::DeleteWhenStopped);
}

void CifraAnimada::paintEvent(QPaintEvent *e)
{
    if (intermedio.isEmpty()) { QLabel::paintEvent(e); return; }
    QPainter p(this);
    QStyleOption opcion;
    opcion.initFrom(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opcion, &p, this);
    style()->drawItemText(&p, contentsRect(), alignment(), palette(), isEnabled(), intermedio, foregroundRole());
}
