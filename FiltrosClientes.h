#pragma once
#include "SelectorDesplegable.h"
#include <QWidget>
#include <QGridLayout>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QResizeEvent>
#include <QVBoxLayout>
// Filtros de Clientes, compactos (Entrega A): sin etiquetas encima; el nombre del filtro va dentro
// del desplegable («Estado: Todos»). Con espacio, la búsqueda comparte la fila con los filtros.
class FiltrosClientes : public QWidget {
    QGridLayout *rejilla;QList<QWidget*> grupos;QWidget *busqueda=nullptr;int modo=-1;
    void adaptar(int ancho){
        // 0: todo en una fila · 1: búsqueda arriba y los filtros en una fila · 2: dos por fila · 3: uno por fila.
        // Los cortes salen del ancho que necesita el selector más largo para mostrar «Nombre: opción más larga»
        // (así no se recorta a 125 % o 150 %), no de cifras fijas.
        int selector=0;const QStringList prefijos={"Estado","Orden","Simulaciones"};const QList<QComboBox*> combos={estado,orden,simulaciones};
        for(int i=0;i<3;++i){int largo=0;for(int k=0;k<combos[i]->count();++k)largo=qMax(largo,combos[i]->fontMetrics().horizontalAdvance(prefijos[i]+": "+combos[i]->itemText(k)));selector=qMax(selector,largo+64);}
        const int boton=limpiar->sizeHint().width(),espacio=rejilla->spacing();
        const int unaFila=3*selector+boton+3*espacio,conBusqueda=boton+4*espacio+selector*9/2;
        const int n=busqueda && ancho>=conBusqueda?0:ancho>=unaFila?1:ancho>=2*selector+espacio?2:3;if(n==modo)return;modo=n;
        if(busqueda)rejilla->removeWidget(busqueda);for(auto *g:grupos)rejilla->removeWidget(g);
        for(int c=0;c<5;++c)rejilla->setColumnStretch(c,0);
        int fila=0;
        if(n==0){rejilla->addWidget(busqueda,0,0);rejilla->setColumnStretch(0,3);for(int i=0;i<grupos.size();++i){rejilla->addWidget(grupos[i],0,i+1);rejilla->setColumnStretch(i+1,i<3?2:0);}return;}
        const int columnas=n==1?4:n==2?2:1;
        if(busqueda)rejilla->addWidget(busqueda,fila++,0,1,columnas);
        for(int i=0;i<grupos.size();++i)rejilla->addWidget(grupos[i],fila+i/columnas,i%columnas);
        for(int c=0;c<columnas;++c)rejilla->setColumnStretch(c,n==1 && c==3?0:1);
    }
protected:
    void resizeEvent(QResizeEvent *e) override {QWidget::resizeEvent(e);adaptar(e->size().width());}
    // Con la escala o la fuente cambia lo que mide cada selector: se recalcula el acomodo.
    void changeEvent(QEvent *e) override {QWidget::changeEvent(e);if(limpiar && (e->type()==QEvent::FontChange||e->type()==QEvent::StyleChange)){modo=-1;adaptar(width());}}
public:
    QComboBox *estado=nullptr,*orden=nullptr,*simulaciones=nullptr;QPushButton *limpiar=nullptr;
    QSize minimumSizeHint() const override{return QSize(240,40);}
    FiltrosClientes(QWidget *parent=nullptr):QWidget(parent){
        setObjectName("page");rejilla=new QGridLayout(this);rejilla->setContentsMargins(0,0,0,0);rejilla->setSpacing(12);rejilla->setSizeConstraint(QLayout::SetNoConstraint);
        auto *e=new SelectorDesplegable;e->setObjectName("filtroEstadoClientes");e->addItems({"Todos","Activo","Inactivo","Deshabilitada"});e->setPrefijo("Estado");estado=e;
        auto *o=new SelectorDesplegable;o->setObjectName("ordenClientes");o->addItems({"Nombre A–Z","Nombre Z–A","Acceso más reciente","Acceso más antiguo","Más simulaciones","Menos simulaciones"});o->setPrefijo("Orden");orden=o;
        auto *s=new SelectorDesplegable;s->setObjectName("filtroSimulacionesClientes");s->addItems({"Todos","Con simulaciones","Sin simulaciones"});s->setPrefijo("Simulaciones");simulaciones=s;
        limpiar=new QPushButton("Limpiar filtros");limpiar->setCursor(Qt::PointingHandCursor);limpiar->setAccessibleName("Limpiar filtros");
        for(auto *c:{estado,orden,simulaciones}){c->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);c->setMinimumContentsLength(8);c->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);}
        QList<QWidget*> controles={estado,orden,simulaciones,limpiar};const QStringList titulos={"Estado","Ordenar por","Simulaciones","Limpiar filtros"};
        for(int i=0;i<4;++i){auto *g=new QWidget;g->setObjectName("activityFilterGroup");auto *col=new QVBoxLayout(g);col->setContentsMargins(0,0,0,0);
            controles[i]->setFixedHeight(40);controles[i]->setAccessibleName(titulos[i]);controles[i]->setToolTip(titulos[i]);col->addWidget(controles[i]);grupos.append(g);}
        adaptar(240);
    }
    // Recibe la fila de búsqueda (campo y Actualizar) para acomodarla junto a los filtros.
    void incorporarBusqueda(QWidget *fila){busqueda=fila;modo=-1;adaptar(width()>0?width():240);}
};
