#include "DibujoFondo.h"
#include <QLinearGradient>
#include <QPainterPath>
#include <QRadialGradient>

namespace {
// Lo que necesita cada dibujo: dónde pintar, el tamaño y los colores del tema.
struct Lienzo {
    QPainter &p;
    int w, h;
    const Apariencia &apariencia;

    // En los temas claros y en los oscuros hace falta distinta intensidad para que se note igual.
    QColor color(const char *nombre, int enClaro, int enOscuro) const
    {
        QColor c = apariencia.color(nombre);
        c.setAlpha(apariencia.temaClaro() ? enClaro : enOscuro);
        return c;
    }
};

// El diseño original: una cinta diagonal con un halo de luz.
void cinta(const Lienzo &l)
{
    l.p.scale(l.w / 1180.0, l.h / 820.0);
    QRadialGradient halo(420, 380, 540);
    halo.setColorAt(0, l.color("cinta", 46, 46));
    halo.setColorAt(1, l.color("fondo", 0, 0));
    l.p.fillRect(QRectF(0, 0, 1180, 820), halo);
    QPainterPath forma;
    forma.moveTo(300, -100);
    forma.cubicTo(350, 250, 620, 420, 750, 920);
    forma.lineTo(1040, 920);
    forma.cubicTo(780, 410, 530, 180, 610, -100);
    forma.closeSubpath();
    QLinearGradient luz(280, 200, 820, 500);
    luz.setColorAt(0, l.color("cinta", 15, 15));
    luz.setColorAt(0.45, l.color("cinta", 65, 65));
    luz.setColorAt(1, l.color("fondo", 0, 0));
    l.p.fillPath(forma, luz);
}

void degradado(const Lienzo &l)
{
    QLinearGradient luz(0, 0, l.w, l.h);
    luz.setColorAt(0, l.color("cinta", 85, 75));
    luz.setColorAt(0.5, l.color("cinta", 0, 0));
    luz.setColorAt(1, l.color("acento", 28, 26));
    l.p.fillRect(0, 0, l.w, l.h, luz);
}

// Cuatro olas abajo, una sobre otra, y una más pequeña arriba.
void ondas(const Lienzo &l)
{
    const QColor color = l.color("cinta", 34, 24);
    for (int i = 0; i < 4; ++i) {
        const qreal y = l.h * (0.60 + 0.11 * i);
        const qreal alto = l.h * (i % 2 ? -0.10 : 0.10);
        QPainterPath ola;
        ola.moveTo(0, y);
        ola.cubicTo(l.w * 0.25, y - alto * 1.6, l.w * 0.35, y + alto * 1.6, l.w * 0.55, y + alto * 0.2);
        ola.cubicTo(l.w * 0.72, y - alto, l.w * 0.85, y - alto * 0.8, l.w, y + alto * 0.6);
        ola.lineTo(l.w, l.h);
        ola.lineTo(0, l.h);
        l.p.fillPath(ola, color);
    }
    QPainterPath arriba;
    arriba.moveTo(l.w * 0.45, 0);
    arriba.cubicTo(l.w * 0.6, l.h * 0.22, l.w * 0.8, l.h * 0.02, l.w, l.h * 0.2);
    arriba.lineTo(l.w, 0);
    l.p.fillPath(arriba, color);
}

void puntos(const Lienzo &l)
{
    l.p.setPen(Qt::NoPen);
    l.p.setBrush(l.color("cinta", 120, 190));
    for (int y = 14; y < l.h; y += 26)
        for (int x = 14; x < l.w; x += 26) l.p.drawEllipse(QPointF(x, y), 1.7, 1.7);
}

void cuadricula(const Lienzo &l)
{
    l.p.setPen(l.color("cinta", 62, 95));
    for (int x = 0; x < l.w; x += 36) l.p.drawLine(x, 0, x, l.h);
    for (int y = 0; y < l.h; y += 36) l.p.drawLine(0, y, l.w, y);
}

void circulos(const Lienzo &l)
{
    l.p.setPen(Qt::NoPen);
    l.p.setBrush(l.color("cinta", 30, 28));
    for (int radio : {430, 310, 190}) l.p.drawEllipse(QPointF(l.w * 0.96, l.h * 0.06), radio, radio);
    for (int radio : {360, 250, 140}) l.p.drawEllipse(QPointF(l.w * 0.10, l.h * 0.98), radio, radio);
}

void luces(const Lienzo &l)
{
    auto luz = [&](qreal x, qreal y, qreal radio, const QColor &color) {
        QColor final = color;
        final.setAlpha(0);
        QRadialGradient mancha(l.w * x, l.h * y, l.w * radio);
        mancha.setColorAt(0, color);
        mancha.setColorAt(1, final);
        l.p.fillRect(0, 0, l.w, l.h, mancha);
    };
    luz(0.15, 0.1, 0.5, l.color("cinta", 90, 85));
    luz(0.95, 0.9, 0.5, l.color("cinta", 100, 90));
    luz(0.8, 0.1, 0.35, l.color("acento", 34, 30));
}
}

void dibujarFondo(QPainter &p, const QSize &tamano, const Apariencia &apariencia)
{
    const Lienzo l{p, tamano.width(), tamano.height(), apariencia};
    switch (apariencia.preferencias().fondo) {
    case 0: cinta(l); break;
    case 2: degradado(l); break;
    case 3: ondas(l); break;
    case 4: puntos(l); break;
    case 5: cuadricula(l); break;
    case 6: circulos(l); break;
    case 7: luces(l); break;
    default: break; // 1: liso.
    }
}

// Varias capas muy transparentes, cada una más grande que la anterior, forman un borde difuminado.
void dibujarSombra(QPainter &p, const QRect &tarjeta, const QRegion &zona, const Apariencia &apariencia)
{
    QColor color = apariencia.temaClaro() ? apariencia.color("titulo") : QColor(Qt::black);
    color.setAlpha(apariencia.temaClaro() ? 3 : 22);
    p.save();
    // El centro lo tapa la tarjeta: no hace falta dibujarlo.
    p.setClipRegion(zona & QRegion(tarjeta.adjusted(-20, -20, 20, 24)).subtracted(tarjeta.adjusted(20, 20, -20, -20)));
    p.setPen(Qt::NoPen);
    p.setBrush(color);
    for (int capa = 14; capa >= 1; --capa)
        p.drawRoundedRect(QRectF(tarjeta).adjusted(1 - capa, 7 - capa, capa - 1, capa + 6), 16 + capa, 16 + capa);
    p.restore();
}
