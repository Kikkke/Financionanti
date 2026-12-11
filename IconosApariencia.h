#pragma once
#include "Apariencia.h"
#include "SelectorIconos.h"
#include <QPainter>
#include <QPainterPath>

// Iconos de las opciones de «Apariencia». Cada uno se dibuja en un espacio de 34 × 28; quien los
// llama ya puso el color y el grosor de la línea.
namespace IconosApariencia {

using Opciones = QList<QPair<QString, DibujoIcono>>;

// Figuras que comparten varios iconos.
inline void hoja(QPainter &p) { p.drawRoundedRect(QRectF(3, 3, 28, 22), 3, 3); }

inline void mancha(QPainter &p, QColor color, double opacidad, const QRectF &zona, double radio = 2)
{
    color.setAlphaF(opacidad);
    QPainterPath forma;
    forma.addRoundedRect(zona, radio, radio);
    p.fillPath(forma, color);
}

inline DibujoIcono letraA(int tamano, int grosor)
{
    return [=](QPainter &p, const QColor &) {
        QFont letra("Segoe UI");
        letra.setPixelSize(tamano);
        letra.setWeight(QFont::Weight(grosor));
        p.setFont(letra);
        p.drawText(QRectF(-6, -6, 46, 40), Qt::AlignCenter, "A");
    };
}

inline Opciones tamanos()
{
    return {{"Chica", letraA(13, 600)}, {"Normal", letraA(17, 600)}, {"Grande", letraA(22, 600)}, {"Muy grande", letraA(27, 600)}};
}

inline Opciones grosores()
{
    return {{"Delgada", letraA(24, 300)}, {"Normal", letraA(24, 400)}, {"Gruesa", letraA(24, 800)}};
}

inline DibujoIcono esquina(double radio)
{
    return [=](QPainter &p, const QColor &) {
        QPainterPath linea(QPointF(8, 24));
        linea.lineTo(8, 5 + radio);
        linea.quadTo(8, 5, 8 + radio, 5);
        linea.lineTo(28, 5);
        p.drawPath(linea);
    };
}

inline Opciones esquinas() { return {{"Rectas", esquina(0)}, {"Suaves", esquina(8)}, {"Redondas", esquina(19)}}; }

inline DibujoIcono menu(double ancho)
{
    return [=](QPainter &p, const QColor &c) { hoja(p); mancha(p, c, 1, QRectF(6, 6, ancho, 16)); };
}

inline Opciones menus() { return {{"Completo", menu(10)}, {"Solo iconos", menu(4)}}; }

inline Opciones animaciones()
{
    return {
        {"Completas", [](QPainter &p, const QColor &) {
            for (int y : {8, 14, 20}) p.drawLine(3, y, y == 14 ? 8 : 11, y);
            p.drawEllipse(QPointF(23, 14), 7, 7);
        }},
        {"Reducidas", [](QPainter &p, const QColor &) {
            p.drawEllipse(QPointF(17, 12), 7, 7);
            p.drawLine(9, 24, 25, 24);
        }},
    };
}

inline Opciones tarjetas()
{
    return {
        {"Con borde", [](QPainter &p, const QColor &) { p.drawRoundedRect(QRectF(5, 5, 24, 18), 4, 4); }},
        {"Con sombra", [](QPainter &p, const QColor &c) {
            mancha(p, c, 0.4, QRectF(8, 9, 24, 17), 4);
            mancha(p, c, 1, QRectF(4, 3, 24, 17), 4);
        }},
        {"Planas", [](QPainter &p, const QColor &c) { mancha(p, c, 0.75, QRectF(5, 5, 24, 18), 4); }},
    };
}

inline Opciones botones()
{
    const QRectF forma(3, 8, 28, 12);
    return {
        {"Contorno", [=](QPainter &p, const QColor &) { p.drawRoundedRect(forma, 4, 4); }},
        {"Rellenos", [=](QPainter &p, const QColor &c) { mancha(p, c, 1, forma, 4); }},
        {"Suaves", [=](QPainter &p, const QColor &c) { mancha(p, c, 0.4, forma, 4); }},
    };
}

inline Opciones fondos()
{
    return {
        {"Cinta", [](QPainter &p, const QColor &c) {
            hoja(p);
            QPainterPath cinta(QPointF(10, 3));
            cinta.lineTo(17, 3);
            cinta.lineTo(25, 25);
            cinta.lineTo(17, 25);
            QColor claro = c;
            claro.setAlphaF(0.6);
            p.fillPath(cinta, claro);
        }},
        {"Liso", [](QPainter &p, const QColor &) { hoja(p); }},
        {"Degradado", [](QPainter &p, const QColor &c) {
            hoja(p);
            QLinearGradient luz(4, 0, 30, 0);
            luz.setColorAt(0, c);
            luz.setColorAt(1, Qt::transparent);
            p.fillRect(QRectF(5, 5, 24, 18), luz);
        }},
        {"Ondas", [](QPainter &p, const QColor &) {
            hoja(p);
            for (int y : {11, 18}) {
                QPainterPath ola(QPointF(4, y));
                ola.cubicTo(9, y - 6, 12, y + 5, 17, y);
                ola.cubicTo(22, y - 5, 25, y + 4, 30, y);
                p.drawPath(ola);
            }
        }},
        {"Puntos", [](QPainter &p, const QColor &c) {
            hoja(p);
            for (int y : {8, 14, 20})
                for (int x : {8, 14, 20, 26}) mancha(p, c, 1, QRectF(x - 1.3, y - 1.3, 2.6, 2.6), 1.3);
        }},
        {"Cuadrícula", [](QPainter &p, const QColor &) {
            hoja(p);
            for (int x : {10, 17, 24}) p.drawLine(x, 3, x, 25);
            for (int y : {10, 18}) p.drawLine(3, y, 31, y);
        }},
        {"Círculos", [](QPainter &p, const QColor &) {
            hoja(p);
            p.setClipRect(QRectF(3, 3, 28, 22));
            for (int radio : {5, 10}) {
                p.drawEllipse(QPointF(31, 3), radio, radio);
                p.drawEllipse(QPointF(3, 25), radio, radio);
            }
        }},
        {"Luces", [](QPainter &p, const QColor &c) {
            hoja(p);
            mancha(p, c, 0.7, QRectF(7, 6, 8, 8), 4);
            mancha(p, c, 0.35, QRectF(18, 12, 10, 10), 5);
        }},
    };
}
}
