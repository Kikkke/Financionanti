#pragma once
#include <QPushButton>
#include <QLineEdit>
#include <QPainter>
#include <QKeyEvent>
#include <QTextBrowser>
#include <QTextDocument>
#include <QResizeEvent>

// Mismo trazo que los iconos existentes; sin depender de fuentes de símbolos.
inline void usarIconoActualizar(QPushButton *b){
    QPixmap pix(48,48);pix.fill(Qt::transparent);QPainter p(&pix);p.setRenderHint(QPainter::Antialiasing);p.scale(2,2);p.setPen(QPen(QColor("#ed916f"),1.8,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));p.setBrush(Qt::NoBrush);
    p.drawArc(QRectF(5,5,14,14),40*16,280*16);p.drawPolyline(QPolygonF{QPointF(18,3),QPointF(18,8),QPointF(13,8)});p.end();
    b->setText({});b->setIcon(QIcon(pix));b->setIconSize(QSize(22,22));b->setFixedSize(42,42);b->setToolTip("Actualizar");b->setAccessibleName("Actualizar");b->setCursor(Qt::PointingHandCursor);b->setAutoDefault(false);b->setStyleSheet("padding: 8px;");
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
inline QString escaparTexto(QString s){return s.toHtmlEscaped().replace("\n","<br>");}
inline QString documentoVisual(const QString &cuerpo){return "<html><head><style>body{font-family:'Segoe UI';font-size:14px;color:#eee8e5;}h2{font-size:20px;color:#f4f4f5;margin-top:24px;margin-bottom:10px;}h3{font-size:15px;color:#ed916f;margin-top:20px;margin-bottom:8px;}p{line-height:145%;margin-top:8px;margin-bottom:16px;}td{padding:12px;}th{padding:12px;color:#c9b9b0;font-weight:600;text-align:left;}a{color:#ed916f;}small{color:#b9ada9;}li{margin-bottom:8px;}</style></head><body>"+cuerpo+"</body></html>";}
// Lectura que sigue la altura de su documento; el desplazamiento pertenece a la página.
class DocumentoLectura:public QTextBrowser {
    void ajustar(){document()->setTextWidth(qMax(100,viewport()->width()));setFixedHeight(qCeil(document()->size().height())+8);}
protected:
    void resizeEvent(QResizeEvent *e) override {QTextBrowser::resizeEvent(e);ajustar();}
public:
    explicit DocumentoLectura(const QString &html,QWidget *parent=nullptr):QTextBrowser(parent){setFrameShape(QFrame::NoFrame);setStyleSheet("background: transparent; border: none;");setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);setOpenExternalLinks(true);setHtml(documentoVisual(html));setMinimumWidth(0);setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);}
};
