#pragma once
#include <QWidget>
#include <QPainter>
#include <QPainterPath>
#include <QPointer>
#include <QVariantAnimation>
#include "Animaciones.h"
// Avatar circular: foto si existe; si no, iniciales sobre un tono cálido fijo para cada persona
// (como en las apps de correo y mensajería); sin nombre, la silueta vectorial original.
class AvatarCliente : public QWidget {
    QPixmap foto,anterior;
    QString iniciales;
    int tono=0;
    qreal mezcla=1.0; // Opcional 17: 0 = solo la foto anterior, 1 = solo la nueva
    QPointer<QVariantAnimation> fundido;
public:
    void setFoto(const QPixmap &imagen){if(fundido)fundido->stop();foto=imagen;anterior=QPixmap();mezcla=1.0;update();}
    // Opcional 17: al cambiar la foto de perfil, la anterior se funde con la nueva (300 ms).
    // Sin animaciones, o si el avatar no está a la vista, equivale a setFoto.
    void cambiarFoto(const QPixmap &imagen){
        const bool distinta=imagen.cacheKey()!=foto.cacheKey() && !(imagen.isNull() && foto.isNull());
        if(!distinta || !animacionesActivas() || !isVisible()){setFoto(imagen);return;}
        if(fundido)fundido->stop();
        anterior=foto;foto=imagen;mezcla=0.0;
        auto *a=new QVariantAnimation(this);a->setDuration(300);a->setStartValue(0.0);a->setEndValue(1.0);a->setEasingCurve(QEasingCurve::InOutQuad);
        QObject::connect(a,&QVariantAnimation::valueChanged,this,[this](const QVariant &v){mezcla=v.toReal();update();});
        QObject::connect(a,&QVariantAnimation::finished,this,[this]{anterior=QPixmap();mezcla=1.0;update();});
        fundido=a;a->start(QAbstractAnimation::DeleteWhenStopped);
    }
    void setIniciales(const QString &nombre,const QString &paterno){
        const QString n=nombre.simplified(),a=paterno.simplified();
        iniciales=(n.isEmpty()?QString():n.left(1))+(a.isEmpty()?QString():a.left(1));iniciales=iniciales.toUpper();
        int suma=0;for(const QChar c:n+a)suma+=c.unicode();tono=suma%6;
        setAccessibleName(n.isEmpty()?QString("Icono de cliente"):"Avatar de "+(n+" "+a).simplified());update();
    }
    explicit AvatarCliente(QWidget *parent=nullptr):QWidget(parent) {
        setFixedSize(88,88); setObjectName("topicIcon");
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setAccessibleName("Icono de cliente");
    }
protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this); p.setRenderHint(QPainter::Antialiasing);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        // Durante el fundido se dibuja la foto anterior y encima la nueva con opacidad creciente.
        if(mezcla<1.0){p.setOpacity(1.0-mezcla);p.save();dibujar(p,anterior);p.restore();p.setOpacity(mezcla);}
        dibujar(p,foto);
    }
    // Dibuja el avatar con la foto indicada; sin foto, iniciales o la silueta.
    void dibujar(QPainter &p,const QPixmap &imagen) const {
        if(!imagen.isNull()){
            // Foto recortada en círculo, sin borde de color (mismo diámetro que el círculo de iniciales).
            QRectF r=QRectF(rect()).adjusted(2,2,-2,-2);QPainterPath recorte;recorte.addEllipse(r);
            p.setClipPath(recorte);p.drawPixmap(r.toRect(),imagen,imagen.rect());
            p.setClipping(false);return;
        }
        if(!iniciales.isEmpty()){
            // Fondo, borde y letra de la misma familia cálida que la paleta cobre.
            static const char *fondos[]={"#3b251d","#3a2f1c","#3d2229","#33263a","#3a2a22","#2f2a26"};
            static const char *letras[]={"#f2a48a","#efc583","#f2a3b3","#d2b1e6","#e8b394","#dcc8b8"};
            // En los temas claros es al revés: fondo claro y letra oscura.
            static const char *fondosClaros[]={"#f9dfd5","#f6e8cb","#f9dde4","#ebe1f6","#f4e2d6","#ece6df"};
            static const char *letrasOscuras[]={"#8f3b1f","#735010","#8e2f4a","#5f3a86","#7d4a26","#5a4a3c"};
            const bool claro=Apariencia::actual().temaClaro();
            const QColor fondo(claro?fondosClaros[tono]:fondos[tono]),letra(claro?letrasOscuras[tono]:letras[tono]);
            QRectF r=QRectF(rect()).adjusted(2,2,-2,-2);
            p.setPen(QPen(claro?letra.lighter(200):letra.darker(170),1.5));p.setBrush(fondo);p.drawEllipse(r);
            QFont f=font();f.setPixelSize(qMax(10,int(r.height()*0.36)));f.setWeight(QFont::DemiBold);f.setLetterSpacing(QFont::PercentageSpacing,104);p.setFont(f);
            p.setPen(letra);p.drawText(r,Qt::AlignCenter,iniciales);return;
        }
        p.scale(width()/100.0,height()/100.0);
        const QColor acento=colorTema("acento");
        p.setPen(QPen(acento,2.8)); p.setBrush(Qt::NoBrush);
        p.drawEllipse(QRectF(4,4,92,92));
        p.setPen(Qt::NoPen); p.setBrush(acento);
        p.drawEllipse(QRectF(33,23,34,34));
        QPainterPath cuerpo;
        cuerpo.moveTo(22,79); cuerpo.cubicTo(29,51,71,51,78,79);
        cuerpo.quadTo(50,102,22,79); cuerpo.closeSubpath();
        p.drawPath(cuerpo);
    }
};

