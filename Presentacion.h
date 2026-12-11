#pragma once
#include <QPushButton>
#include <QStyle>
#include <QBoxLayout>
#include <QLineEdit>
#include <QPainter>
#include <QKeyEvent>
#include <QTextBrowser>
#include <QTextDocument>
#include <QResizeEvent>
#include <QGridLayout>
#include <QScreen>
#include <QScrollArea>
#include "Animaciones.h"

// Mismo trazo que los iconos existentes; sin depender de fuentes de símbolos.
inline void usarIconoActualizar(QPushButton *b){
    alCambiarApariencia(b,[b]{
        QPixmap pix(48,48);pix.fill(Qt::transparent);QPainter p(&pix);p.setRenderHint(QPainter::Antialiasing);p.scale(2,2);p.setPen(QPen(colorTema("acento"),1.8,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));p.setBrush(Qt::NoBrush);
        p.drawArc(QRectF(5,5,14,14),40*16,280*16);p.drawPolyline(QPolygonF{QPointF(18,3),QPointF(18,8),QPointF(13,8)});p.end();
        b->setIcon(QIcon(pix));
    });
    b->setText({});b->setIconSize(QSize(22,22));b->setFixedSize(42,42);b->setToolTip("Actualizar");b->setAccessibleName("Actualizar");b->setCursor(Qt::PointingHandCursor);b->setAutoDefault(false);b->setStyleSheet("padding: 8px;");
    girarIconoAlPulsar(b); // Entrega B: el icono gira mientras recarga
}
class EnterConfirma final:public QObject {
    QPushButton *boton;
public:
    EnterConfirma(QLineEdit *campo,QPushButton *b):QObject(campo),boton(b){campo->installEventFilter(this);}
protected:
    bool eventFilter(QObject *,QEvent *e) override {
        if(e->type()==QEvent::KeyPress){auto *k=static_cast<QKeyEvent*>(e);if(k->key()==Qt::Key_Return || k->key()==Qt::Key_Enter){if(!k->isAutoRepeat() && boton->isEnabled())boton->click();return true;}}
        return false;
    }
};
inline void confirmarConEnter(QLineEdit *campo,QPushButton *boton){new EnterConfirma(campo,boton);}
// Jerarquía visual: "principal" (acento), "peligro" (contorno) o "peligroLleno" (rojo). Usa una
// propiedad y no el objectName, porque las pruebas localizan los botones por su nombre.
// Se vuelve a pulir el estilo: QMessageBox y QInputDialog ya lo aplicaron al crear sus botones.
inline void usarRol(QPushButton *b,const char *rol){if(!b)return;b->setProperty("rol",rol);b->style()->unpolish(b);b->style()->polish(b);}
// Escala de espacios (múltiplos de 4) para los componentes nuevos: separación uniforme.
namespace Espacio { constexpr int xs=4, s=8, m=12, l=16, xl=24, xxl=32; }
// Color semántico de un distintivo según su texto: verde (activo, aprobada), ámbar (inactivo,
// pendiente), rojo (deshabilitada, rechazada) o cobre relleno (tu sesión). El resto queda neutro.
inline const char *tonoParaEstado(const QString &texto){
    const QString t=texto.section(' ',0,0).toUpper();
    if(t=="ACTIVO"||t=="ACTIVA"||t=="APROBADA")return "exito";
    if(t=="INACTIVO"||t=="INACTIVA"||t=="PENDIENTE")return "aviso";
    if(t=="DESHABILITADA"||t=="DESHABILITADO"||t=="RECHAZADA")return "peligro";
    if(texto.toUpper()=="TU SESIÓN")return "exito"; // verde, como el estado activo
    return "neutro";
}
inline void tonoDistintivo(QWidget *w,const QString &texto){w->setProperty("tono",tonoParaEstado(texto));w->style()->unpolish(w);w->style()->polish(w);}
// Fila de acciones alineada a la derecha: los botones conservan su ancho natural.
inline QHBoxLayout *filaAcciones(QBoxLayout *padre){auto *f=new QHBoxLayout;f->setSpacing(10);f->addStretch();padre->addLayout(f);return f;}
inline QString escaparTexto(QString s){return s.toHtmlEscaped().replace("\n","<br>");}
inline QString documentoVisual(const QString &cuerpo){return Apariencia::actual().aplicar("<html><head><style>body{font-family:'{letra}';font-size:14px;color:{texto};}h2{font-size:20px;color:{titulo};margin-top:24px;margin-bottom:10px;}h3{font-size:15px;color:{acento};margin-top:20px;margin-bottom:8px;}p{line-height:145%;margin-top:8px;margin-bottom:16px;}td{padding:12px;}th{padding:12px;color:{textoSuave};font-weight:600;text-align:left;}a{color:{acento};}small{color:{tenue};}li{margin-bottom:8px;}</style></head><body>"+cuerpo+"</body></html>");}
// Lectura que sigue la altura de su documento; el desplazamiento pertenece a la página.
class DocumentoLectura:public QTextBrowser {
    int limiteAltura=0;
    void ajustar(){document()->setTextWidth(qMax(100,viewport()->width()));const int natural=qCeil(document()->size().height())+8;setFixedHeight(limiteAltura>0?qMin(natural,limiteAltura):natural);}
protected:
    void resizeEvent(QResizeEvent *e) override {QTextBrowser::resizeEvent(e);ajustar();}
public:
    void limitarAltura(int maximo){limiteAltura=qMax(0,maximo);setVerticalScrollBarPolicy(limiteAltura?Qt::ScrollBarAsNeeded:Qt::ScrollBarAlwaysOff);ajustar();}
    explicit DocumentoLectura(const QString &html,QWidget *parent=nullptr):QTextBrowser(parent){setFrameShape(QFrame::NoFrame);setStyleSheet("background: transparent; border: none;");setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);setOpenExternalLinks(true);alCambiarApariencia(this,[this,html]{setHtml(documentoVisual(html));ajustar();});setMinimumWidth(0);setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);}
};
// Rejilla de una, dos o tres columnas según el ancho real; un elemento "completo"
// ocupa toda la fila. Evita columnas aplastadas en 920 px y huecos en pantallas anchas.
class RejillaAdaptable:public QWidget {
public:
    explicit RejillaAdaptable(int corteDos,int corteTres=100000,int espacio=16,QWidget *parent=nullptr):QWidget(parent),dos(corteDos),tres(corteTres){
        setObjectName("rejillaAdaptable");grid=new QGridLayout(this);grid->setContentsMargins(0,0,0,0);grid->setSpacing(espacio);
        QObject::connect(&Apariencia::actual(),&Apariencia::cambiada,this,[this]{distribuir();});}
    // Puede estrecharse hasta que su elemento más ancho quede solo en la fila.
    QSize minimumSizeHint() const override {int ancho=0;for(const auto &e:elementos)ancho=qMax(ancho,e.first->minimumSizeHint().width());return QSize(ancho,grid->minimumSize().height());}
    void agregar(QWidget *w,bool completo=false){elementos.append({w,completo});columnas=0;distribuir();}
protected:
    void resizeEvent(QResizeEvent *e) override {QWidget::resizeEvent(e);distribuir();}
private:
    void distribuir(){
        const int c=width()>=medida(tres)?3:width()>=medida(dos)?2:1;if(c==columnas)return;columnas=c;
        for(const auto &e:elementos)grid->removeWidget(e.first);
        int fila=0,col=0;
        for(const auto &e:elementos){
            if(e.second){if(col){++fila;col=0;}grid->addWidget(e.first,fila++,0,1,c);continue;}
            grid->addWidget(e.first,fila,col);if(++col==c){++fila;col=0;}
        }
        for(int i=0;i<3;++i)grid->setColumnStretch(i,i<c?1:0);
    }
    QGridLayout *grid;int dos,tres,columnas=0;QList<QPair<QWidget*,bool>> elementos;
};
// Fila que se convierte en columna cuando es más angosta que el corte.
class FilaAdaptable:public QWidget {
public:
    QBoxLayout *caja; // Aquí se agregan los elementos.
    explicit FilaAdaptable(int corte,int espacio=16,QWidget *parent=nullptr):QWidget(parent),corte(corte){
        setObjectName("page");caja=new QBoxLayout(QBoxLayout::LeftToRight,this);caja->setContentsMargins(0,0,0,0);caja->setSpacing(espacio);
        QObject::connect(&Apariencia::actual(),&Apariencia::cambiada,this,[this]{acomodar();});
    }
    QSize minimumSizeHint() const override {int ancho=0;for(int i=0;i<caja->count();++i)ancho=qMax(ancho,caja->itemAt(i)->minimumSize().width());return QSize(ancho,caja->minimumSize().height());}
protected:
    void resizeEvent(QResizeEvent *e) override {QWidget::resizeEvent(e);acomodar();}
private:
    void acomodar(){caja->setDirection(width()<medida(corte)?QBoxLayout::TopToBottom:QBoxLayout::LeftToRight);}
    int corte;
};
// Contenido que se puede desplazar si no cabe en la ventana. Devuelve la columna donde se agrega.
inline QVBoxLayout *columnaDesplazable(QWidget *padre){
    auto *raiz=new QVBoxLayout(padre);raiz->setContentsMargins(0,0,0,0);
    auto *area=new QScrollArea;area->setWidgetResizable(true);area->setFrameShape(QFrame::NoFrame);area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    area->setObjectName("areaTransparente");area->setFocusPolicy(Qt::NoFocus);raiz->addWidget(area);
    auto *contenido=new QWidget;contenido->setObjectName("page");area->setWidget(contenido);
    return new QVBoxLayout(contenido);
}
// Abre una ventana con la medida pedida, sin pasarse de la pantalla.
inline void ajustarVentana(QWidget *ventana,int ancho,int alto){
    const QSize libre=ventana->screen()->availableSize()-QSize(40,80);
    ventana->resize(QSize(ancho,alto).boundedTo(libre));
}
