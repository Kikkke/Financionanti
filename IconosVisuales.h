#pragma once
#include "Apariencia.h"
#include <QFrame>
#include <QPainter>
#include <QVBoxLayout>

// Dibujo de cada icono en una cuadrícula de 40 × 40 con trazo redondeado. Lo comparten el
// recuadro de icono (IconoTema), los encabezados de página y los iconos de la barra lateral.
inline void dibujarIcono(QPainter &p, int tipo, const QColor &color, qreal grosor = 1.8)
{
    p.setPen(QPen(color, grosor, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    switch (tipo) {
    case 0: // Información.
        p.drawEllipse(QRectF(5,5,30,30)); p.drawLine(20,18,20,28); p.drawPoint(20,12); break;
    case 1: // Recorrido.
        p.drawRoundedRect(QRectF(4,6,32,25),3,3); p.drawLine(4,13,36,13);
        p.drawLine(13,19,27,19); p.drawLine(23,16,27,19); p.drawLine(23,22,27,19); break;
    case 2: // Porcentaje.
        p.drawEllipse(QRectF(6,6,9,9)); p.drawEllipse(QRectF(25,25,9,9)); p.drawLine(9,32,31,8); break;
    case 3: // Calculadora.
        p.drawRoundedRect(QRectF(8,3,24,34),3,3); p.drawRect(QRectF(12,8,16,7));
        for(int y=21;y<=31;y+=10) for(int x=13;x<=27;x+=7) p.drawPoint(x,y); break;
    case 4: // Variación.
        p.drawLine(5,34,35,34); p.drawLine(5,34,5,6);
        p.drawPolyline(QPolygonF{QPointF(10,27),QPointF(18,22),QPointF(24,25),QPointF(34,10)});
        p.drawLine(27,10,34,10); p.drawLine(34,10,34,17); break;
    case 5: // Tabla.
        p.drawRoundedRect(QRectF(4,6,32,28),3,3); p.drawLine(4,15,36,15);
        p.drawLine(4,24,36,24); p.drawLine(15,6,15,34); p.drawLine(26,6,26,34); break;
    case 6: // Libro.
        p.drawPolyline(QPolygonF{QPointF(20,9),QPointF(5,5),QPointF(5,31),QPointF(20,35),QPointF(35,31),QPointF(35,5),QPointF(20,9),QPointF(20,35)});
        p.drawLine(9,14,15,16); p.drawLine(25,16,31,14); break;
    case 8: // Dinero.
        p.drawRoundedRect(QRectF(3,9,34,23),3,3); p.drawEllipse(QRectF(15,15,10,11));
        p.drawLine(8,20,10,20); p.drawLine(30,20,32,20); break;
    case 9: // Calendario.
        p.drawRoundedRect(QRectF(5,8,30,28),3,3); p.drawLine(5,17,35,17);
        p.drawLine(13,4,13,12); p.drawLine(27,4,27,12); p.drawLine(13,24,20,24); break;
    case 10: // Sobre de correo.
        p.drawRoundedRect(QRectF(4,9,32,23),3,3);
        p.drawPolyline(QPolygonF{QPointF(5,11),QPointF(20,22),QPointF(35,11)}); break;
    case 11: // Persona.
        p.drawEllipse(QRectF(13,5,14,14));
        p.drawArc(QRectF(6,22,28,24),0,180*16); break;
    case 12: // Escudo con marca.
        p.drawPolygon(QPolygonF{QPointF(20,4),QPointF(34,9),QPointF(34,19),QPointF(20,36),QPointF(6,19),QPointF(6,9)});
        p.drawPolyline(QPolygonF{QPointF(14,19),QPointF(19,24),QPointF(27,14)}); break;
    case 13: // Reloj de actividad.
        p.drawEllipse(QRectF(5,5,30,30)); p.drawPolyline(QPolygonF{QPointF(20,11),QPointF(20,20),QPointF(27,24)}); break;
    case 14: // Credencial (apellidos).
        p.drawRoundedRect(QRectF(3,8,34,25),3,3); p.drawEllipse(QRectF(8,14,8,8));
        p.drawLine(21,16,32,16); p.drawLine(21,22,29,22); p.drawLine(8,27,17,27); break;
    case 15: // Candado (folio reservado).
        p.drawRoundedRect(QRectF(8,18,24,18),3,3); p.drawArc(QRectF(12,5,16,22),0,180*16);
        p.drawLine(12,16,12,18); p.drawLine(28,16,28,18); p.drawLine(20,25,20,29); break;
    case 16: // Alerta (operaciones que no se deshacen).
        p.drawPolygon(QPolygonF{QPointF(20,5),QPointF(36,33),QPointF(4,33)});
        p.drawLine(20,15,20,24); p.drawPoint(QPointF(20,28.5)); break;
    case 17: // Papelera.
        p.drawLine(7,11,33,11); p.drawPolyline(QPolygonF{QPointF(16,11),QPointF(16,6),QPointF(24,6),QPointF(24,11)});
        p.drawPolyline(QPolygonF{QPointF(10,11),QPointF(12,35),QPointF(28,35),QPointF(30,11)});
        p.drawLine(17,17,17,29); p.drawLine(23,17,23,29); break;
    case 18: // Lápiz (edición).
        p.drawPolygon(QPolygonF{QPointF(9,26),QPointF(26,9),QPointF(31,14),QPointF(14,31),QPointF(8,32)});
        p.drawLine(23,12,28,17); break;
    case 19: // Lupa (búsqueda sin resultados).
        p.drawEllipse(QRectF(6,6,20,20)); p.drawLine(QPointF(23,23),QPointF(34,34)); break;
    case 20: // Clientes: dos personas.
        p.drawEllipse(QRectF(7,8,11,11)); p.drawArc(QRectF(3,22,19,16),0,180*16);
        p.drawEllipse(QRectF(22,10,9,9)); p.drawArc(QRectF(19,23,16,13),0,180*16); break;
    case 21: // Apelaciones: globo de diálogo.
        p.drawRoundedRect(QRectF(5,7,30,20),4,4); p.drawPolyline(QPolygonF{QPointF(12,27),QPointF(10,34),QPointF(19,27)});
        p.drawLine(11,14,29,14); p.drawLine(11,20,23,20); break;
    case 22: // Actividad: registro con renglones.
        p.drawRoundedRect(QRectF(8,4,24,32),3,3);
        for (int y : {13,20,27}) { p.drawPoint(QPointF(13,y)); p.drawLine(17,y,27,y); } break;
    case 23: // Cerrar sesión: puerta y flecha de salida.
        p.drawPolyline(QPolygonF{QPointF(18,6),QPointF(8,6),QPointF(8,34),QPointF(18,34)});
        p.drawLine(16,20,34,20); p.drawPolyline(QPolygonF{QPointF(28,14),QPointF(34,20),QPointF(28,26)}); break;
    case 24: // Balanza (comparador).
        p.drawLine(20,6,20,33); p.drawLine(12,34,28,34); p.drawLine(7,11,33,11);
        p.drawPolyline(QPolygonF{QPointF(3,23),QPointF(7,11),QPointF(11,23)}); p.drawArc(QRectF(3,19,8,8),180*16,180*16);
        p.drawPolyline(QPolygonF{QPointF(29,23),QPointF(33,11),QPointF(37,23)}); p.drawArc(QRectF(29,19,8,8),180*16,180*16); break;
    case 25: // Paleta de pintor (apariencia).
        p.drawEllipse(QRectF(4,6,32,28)); p.drawEllipse(QRectF(23,22,7,6));
        for (const QPointF &c : {QPointF(12,16),QPointF(20,12),QPointF(28,15),QPointF(12,24)}) p.drawEllipse(c,1.3,1.3); break;
    default: // Enlaces.
        p.drawRoundedRect(QRectF(4,15,20,15),6,6); p.drawRoundedRect(QRectF(16,6,20,15),6,6);
        p.drawLine(14,24,26,14); break;
    }
}

// Iconos vectoriales: mantienen su nitidez con cualquier escala de pantalla.
class IconoTema : public QWidget
{
public:
    explicit IconoTema(int tipo, QWidget *parent = nullptr) : QWidget(parent), tipo(tipo)
    { setObjectName("topicIcon"); setFixedSize(40, 40); setAttribute(Qt::WA_TransparentForMouseEvents); }
protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.scale(width()/40.0,height()/40.0);
        dibujarIcono(p, tipo, colorTema("acento"));
    }
private:
    int tipo;
};

// Icono cobre dentro de un recuadro redondeado (fichas de Mi cuenta y encabezados de Acerca de).
inline QFrame *marcoIcono(int tipo, int lado = 46, int icono = 28)
{
    auto *marco = new QFrame; marco->setObjectName("iconTile"); marco->setFixedSize(lado, lado);
    auto *l = new QVBoxLayout(marco); l->setContentsMargins(0,0,0,0);
    auto *dibujo = new IconoTema(tipo); dibujo->setFixedSize(icono, icono); l->addWidget(dibujo, 0, Qt::AlignCenter);
    return marco;
}
