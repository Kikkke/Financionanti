#pragma once
#include "EstructuraPanel.h"
#include <QWidget>
#include <QComboBox>
#include <QPushButton>
#include <QHBoxLayout>
#include <QMenu>
#include <QActionGroup>
#include <QPainter>
#include <QPainterPath>
#include <QStyle>
// Filtros de Clientes dentro de la tabla (06/12/2026), como el Historial: se ordena pulsando el
// encabezado («Cliente», «Último acceso», «Simulaciones»; flecha ↑/↓) y se filtra desde «Estado ▾»
// y el embudo de «Simulaciones». El estado vive en tres QComboBox ocultos (filtroEstadoClientes,
// ordenClientes, filtroSimulacionesClientes): las pruebas y la página los siguen usando igual.
// En ventana angosta «Último acceso» y «Simulaciones» se ocultan; entonces «Cliente ▾» abre un
// menú con todos los órdenes y el filtro de simulaciones, así no se pierde ninguna opción.
class FiltrosClientes : public QWidget {
public:
    QComboBox *estado=nullptr,*orden=nullptr,*simulaciones=nullptr;
    QPushButton *cliente=nullptr,*estadoBoton=nullptr,*acceso=nullptr,*simulacionesBoton=nullptr,*embudo=nullptr;

    explicit FiltrosClientes(QWidget *parent=nullptr):QWidget(parent){
        hide();
        estado=combo("filtroEstadoClientes",{"Todos","Activo","Inactivo","Deshabilitada"});
        orden=combo("ordenClientes",{"Nombre A–Z","Nombre Z–A","Acceso más reciente","Acceso más antiguo","Más simulaciones","Menos simulaciones"});
        simulaciones=combo("filtroSimulacionesClientes",{"Todos","Con simulaciones","Sin simulaciones"});
    }
    // Pone los encabezados interactivos en las columnas 0 a 3 de la lista.
    void instalar(ListaFilas *l){
        lista=l;
        cliente=encabezado("ordenarCliente");
        estadoBoton=encabezado("filtrarEstadoCliente");
        acceso=encabezado("ordenarAccesoCliente");
        simulacionesBoton=encabezado("ordenarSimulacionesCliente");
        embudo=new QPushButton;embudo->setCursor(Qt::PointingHandCursor);embudo->setAutoDefault(false);embudo->setFixedSize(22,22);embudo->setIconSize(QSize(14,14));
        embudo->setObjectName("filtrarSimulacionesCliente");embudo->setProperty("encabezado",true);embudo->setProperty("embudo",true);
        auto *celda=new QWidget;celda->setObjectName("celdaEncabezado");auto *h=new QHBoxLayout(celda);h->setContentsMargins(0,0,0,0);h->setSpacing(4);h->addWidget(embudo);h->addWidget(simulacionesBoton);
        lista->ponerEncabezado(0,cliente);lista->ponerEncabezado(1,estadoBoton);lista->ponerEncabezado(2,acceso);lista->ponerEncabezado(3,celda);
        QObject::connect(cliente,&QPushButton::clicked,this,[this]{if(lista->angosta())menuCompleto();else alternar(0,1);});
        QObject::connect(acceso,&QPushButton::clicked,this,[this]{alternar(2,3);});
        QObject::connect(simulacionesBoton,&QPushButton::clicked,this,[this]{alternar(4,5);});
        QObject::connect(estadoBoton,&QPushButton::clicked,this,[this]{elegir(estadoBoton,{{"Estado",estado}});});
        QObject::connect(embudo,&QPushButton::clicked,this,[this]{elegir(embudo,{{"Simulaciones",simulaciones}});});
        for(auto *c:{estado,orden,simulaciones})QObject::connect(c,&QComboBox::currentIndexChanged,this,[this]{actualizar();});
        lista->alCambiarAncho=[this](bool){actualizar();};
        alCambiarApariencia(this,[this]{actualizar();});
    }
    bool activos() const {return estado->currentIndex()!=0 || simulaciones->currentIndex()!=0;}
    // Texto para la fila «Filtros: …» bajo la búsqueda.
    QString resumen() const {
        QStringList partes;
        if(estado->currentIndex()!=0)partes<<"Estado "+estado->currentText();
        if(simulaciones->currentIndex()!=0)partes<<simulaciones->currentText();
        return partes.join(" · ");
    }
    void limpiar(){for(auto *c:{estado,simulaciones,orden})c->setCurrentIndex(0);}

private:
    ListaFilas *lista=nullptr;

    QComboBox *combo(const char *nombre,const QStringList &opciones){auto *c=new QComboBox(this);c->setObjectName(nombre);c->addItems(opciones);return c;}
    static QPushButton *encabezado(const char *nombre){
        auto *b=new QPushButton;b->setObjectName(nombre);b->setProperty("encabezado",true);b->setCursor(Qt::PointingHandCursor);b->setAutoDefault(false);
        b->setAccessibleName(nombre);return b;
    }
    // Primer clic: orden «a»; si ya estaba en «a», cambia a «b» (como la flecha del Historial).
    void alternar(int a,int b){orden->setCurrentIndex(orden->currentIndex()==a?b:a);}
    static void marcar(QPushButton *b,const char *propiedad,bool valor){
        if(b->property(propiedad).toBool()==valor)return;
        b->setProperty(propiedad,valor);b->style()->unpolish(b);b->style()->polish(b);b->update();
    }
    static QIcon iconoEmbudo(const QColor &color,bool lleno){
        QPixmap px(42,42);px.fill(Qt::transparent);QPainter p(&px);p.setRenderHint(QPainter::Antialiasing);p.scale(3,3);
        QPainterPath ruta;ruta.moveTo(1.5,2.5);ruta.lineTo(12.5,2.5);ruta.lineTo(8.3,7.6);ruta.lineTo(8.3,12);ruta.lineTo(5.7,10.6);ruta.lineTo(5.7,7.6);ruta.closeSubpath();
        p.setPen(QPen(color,1.3,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));p.setBrush(lleno?QBrush(color):QBrush(Qt::NoBrush));p.drawPath(ruta);p.end();
        QIcon i(px);return i;
    }
    void actualizar(){
        if(!lista)return;
        const int o=orden->currentIndex();const bool angosta=lista->angosta();
        const QString arriba=QStringLiteral(" ↑"),abajo=QStringLiteral(" ↓"),menu=QStringLiteral(" ▾");
        if(angosta){
            cliente->setText("Cliente · "+orden->currentText()+menu);
            cliente->setAccessibleName("Ordenar y filtrar clientes. Orden actual: "+orden->currentText());
        }else{
            cliente->setText("Cliente"+(o==0?arriba:o==1?abajo:QString()));
            cliente->setAccessibleName(QString("Ordenar por nombre del cliente")+(o<2?QString(". Orden actual: ")+orden->currentText():QString()));
        }
        acceso->setText("Último acceso"+(o==2?abajo:o==3?arriba:QString()));
        acceso->setAccessibleName(QString("Ordenar por último acceso")+(o==2||o==3?". Orden actual: "+orden->currentText():QString()));
        simulacionesBoton->setText("Simulaciones"+(o==4?abajo:o==5?arriba:QString()));
        simulacionesBoton->setAccessibleName(QString("Ordenar por número de simulaciones")+(o>=4?". Orden actual: "+orden->currentText():QString()));
        cliente->setToolTip(angosta?"Ordenar y filtrar":"Ordenar por nombre (A–Z / Z–A)");
        acceso->setToolTip("Ordenar por último acceso");simulacionesBoton->setToolTip("Ordenar por número de simulaciones");
        estadoBoton->setText(estado->currentIndex()?"Estado: "+estado->currentText()+menu:"Estado"+menu);
        estadoBoton->setAccessibleName("Filtrar por estado. Actual: "+estado->currentText());estadoBoton->setToolTip("Filtrar por estado");
        const bool filtroSim=simulaciones->currentIndex()!=0;
        embudo->setIcon(iconoEmbudo(colorTema(filtroSim?"acento":"tenue"),filtroSim));
        embudo->setAccessibleName("Filtrar por simulaciones. Actual: "+simulaciones->currentText());
        embudo->setToolTip(filtroSim?"Filtro: "+simulaciones->currentText():"Filtrar por simulaciones");
        marcar(cliente,"activo",angosta||o<2);marcar(acceso,"activo",o==2||o==3);marcar(simulacionesBoton,"activo",o>=4);
        marcar(estadoBoton,"filtro",estado->currentIndex()!=0);marcar(simulacionesBoton,"filtro",filtroSim);marcar(cliente,"filtro",angosta&&filtroSim);
    }
    // Menú con las opciones de uno o varios selectores; la opción vigente aparece marcada.
    void elegir(QPushButton *origen,const QList<QPair<QString,QComboBox*>> &grupos){
        QMenu menu(origen);menu.setObjectName("menuEncabezado");
        for(const auto &[titulo,c]:grupos){
            if(grupos.size()>1){if(!menu.isEmpty())menu.addSeparator();auto *t=menu.addAction(titulo.toUpper());t->setEnabled(false);}
            auto *grupo=new QActionGroup(&menu);
            for(int i=0;i<c->count();++i){auto *a=menu.addAction(c->itemText(i));a->setCheckable(true);a->setChecked(i==c->currentIndex());grupo->addAction(a);
                QObject::connect(a,&QAction::triggered,c,[c,i]{c->setCurrentIndex(i);});}
        }
        menu.exec(origen->mapToGlobal(QPoint(0,origen->height()+4)));
    }
    void menuCompleto(){elegir(cliente,{{"Ordenar por",orden},{"Simulaciones",simulaciones}});}
};
