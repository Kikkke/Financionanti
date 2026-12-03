#pragma once
#include <QFrame>
#include <QPainter>
#include <QVBoxLayout>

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
        p.setPen(QPen(QColor("#ed916f"), 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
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
        default: // Enlaces.
            p.drawRoundedRect(QRectF(4,15,20,15),6,6); p.drawRoundedRect(QRectF(16,6,20,15),6,6);
            p.drawLine(14,24,26,14); break;
        }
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
