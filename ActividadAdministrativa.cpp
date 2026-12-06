#include "DetalleActividad.h"
#include "ComponentesVisuales.h"
#include "Presentacion.h"
#include "ActividadAdministrativa.h"
#include "SelectorDesplegable.h"
#include "CampoNacimiento.h"
#include "TareaAcceso.h"
#include "FondoAcceso.h"
#include <QHeaderView>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QTextEdit>
#include <QGridLayout>
#include <QResizeEvent>
#include <QTimer>
#include <QSignalBlocker>

namespace {
QLabel *texto(QString s,const char *nombre=""){auto *x=new QLabel(s);x->setTextFormat(Qt::PlainText);x->setObjectName(nombre);x->setWordWrap(true);return x;}
ResultadoActividad consultarBD(const Sesion &s,const FiltroActividad &f,int id=0){ConexionBD c;QString e;if(!c.abrir(e)){ResultadoActividad r;r.error=e;return r;}ServicioActividad servicio(c.base());return id?servicio.detalle(s,id):servicio.consultar(s,f);}
}
void ActividadAdministrativa::adaptar(int ancho) {
        // Desde 1100 px los cuatro filtros y «Limpiar filtros» caben en una fila; entre 880 y 1100
        // los filtros ocupan una fila y el botón baja a la siguiente con su ancho natural.
        int columnas=ancho>=1100?5:ancho>=880?4:ancho>=600?2:1;
        if(columnas!=columnasFiltro){
            for(auto *campo:camposFiltro)filtros->removeWidget(campo);
            // En una fila, los selectores reciben más ancho que las fechas para no recortar su texto.
            const int pesos[5]={4,3,2,2,0};
            for(int c=0;c<5;++c)filtros->setColumnStretch(c,c>=columnas?0:columnas>=4?pesos[c]:1);
            for(int i=0;i<camposFiltro.size();++i)filtros->addWidget(camposFiltro[i],i/columnas,i%columnas);
            // La etiqueta vacía solo alinea el botón cuando comparte fila con los filtros.
            if(auto *vacia=camposFiltro.last()->findChild<QLabel*>())vacia->setVisible(columnas==5);
            columnasFiltro=columnas;
        }
        metricas->setDirection(ancho<600?QBoxLayout::TopToBottom:QBoxLayout::LeftToRight);
        pie->setDirection(ancho<600?QBoxLayout::TopToBottom:QBoxLayout::LeftToRight);
        tabla->setColumnHidden(4,ancho<950);
        tabla->setColumnHidden(3,ancho<650);
        tabla->resizeRowsToContents();
    }

ActividadAdministrativa::ActividadAdministrativa(const Sesion &s,QWidget *parent):QWidget(parent),sesion(s) {
        setObjectName("page");
        auto *l=new QVBoxLayout(this);l->setSizeConstraint(QLayout::SetNoConstraint);l->setContentsMargins(0,0,0,0);l->setSpacing(16);
        metricas=new QHBoxLayout;l->addLayout(metricas);
        QList<QLabel*> valores;
        for(auto titulo:QStringList{"Acciones del filtro","Administradores participantes","Apelaciones resueltas"}){auto *f=new QFrame;f->setObjectName("card");auto *c=new QVBoxLayout(f);c->setContentsMargins(16,10,16,10);c->setSpacing(4);f->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);c->addWidget(texto(titulo,"caption"));/* Opcional 16: la cifra cuenta hasta su valor al cargar. */auto *v=new CifraAnimada("0");v->setObjectName("metricAccent");v->setWordWrap(true);c->addWidget(v);valores.append(v);metricas->addWidget(f,1);}
        total=valores[0];participantes=valores[1];resueltas=valores[2];
        buscar=new QLineEdit;buscar->setPlaceholderText("Buscar administrador, cliente, simulación o descripción…");auto *barra=new QHBoxLayout;l->addLayout(barra);barra->addWidget(buscar,1);auto *recargar=new QPushButton;usarIconoActualizar(recargar);recargar->setObjectName("actualizarActividad");barra->addWidget(recargar);
        filtros=new QGridLayout;l->addLayout(filtros);
        admin=new SelectorDesplegable;admin->addItem("Todos los administradores",0);
        tipo=new SelectorDesplegable;tipo->addItem("Todas las acciones",QString());
        desde=crearCampoNacimiento();hasta=crearCampoNacimiento();desde->setDate(QDate::currentDate().addDays(-30));hasta->setDate(QDate::currentDate());desde->setAccessibleName("Desde");hasta->setAccessibleName("Hasta");
        auto *limpiar=new QPushButton("Limpiar filtros");
        for(auto *combo:{admin,tipo}){combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);combo->setMinimumContentsLength(10);combo->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);}
        QList<QWidget*> controles={admin,tipo,desde,hasta,limpiar};
        QStringList etiquetas={"Administrador","Acción","Desde","Hasta",""};
        for(int i=0;i<controles.size();++i){
            auto *grupo=new QWidget;grupo->setObjectName("activityFilterGroup");auto *col=new QVBoxLayout(grupo);col->setContentsMargins(0,0,0,0);col->setSpacing(6);
            auto *etiqueta=texto(etiquetas[i],"caption");etiqueta->setFixedHeight(20);
            controles[i]->setFixedHeight(40);
            col->addWidget(etiqueta);col->addWidget(controles[i],0,controles[i]==limpiar?Qt::AlignLeft:Qt::Alignment());
            camposFiltro.append(grupo);filtros->addWidget(grupo,i,0);
        }
        l->addWidget(texto("Selecciona una fila para consultar el detalle del evento.","caption"));
        tabla=new QTableWidget(0,5);tabla->setHorizontalHeaderLabels({"Fecha y hora","Responsable","Acción","Elemento afectado","Detalle"});
        tabla->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);tabla->horizontalHeader()->setMinimumSectionSize(70);tabla->setMinimumWidth(0);tabla->setWordWrap(true);tabla->verticalHeader()->setMinimumSectionSize(58);tabla->verticalHeader()->hide();tabla->verticalHeader()->setDefaultSectionSize(58);tabla->setMinimumHeight(300);tabla->setShowGrid(false);tabla->setAlternatingRowColors(true);pulirTabla(tabla,{});tabla->setEditTriggers(QAbstractItemView::NoEditTriggers);tabla->setSelectionBehavior(QAbstractItemView::SelectRows);tabla->setCursor(Qt::PointingHandCursor);l->addWidget(tabla,1);
        pie=new QHBoxLayout;l->addLayout(pie);contador=texto("","caption");pie->addWidget(contador,1);anterior=new QPushButton("← Anterior");siguiente=new QPushButton("Siguiente →");pie->addWidget(anterior);pie->addWidget(siguiente);
        buscar->setObjectName("buscarActividad");buscar->setMaxLength(200);buscar->setClearButtonEnabled(true);admin->setObjectName("actorActividad");tipo->setObjectName("accionActividad");desde->setObjectName("desdeActividad");hasta->setObjectName("hastaActividad");tabla->setObjectName("tablaActividad");contador->setObjectName("contadorActividad");total->setObjectName("totalActividad");participantes->setObjectName("participantesActividad");resueltas->setObjectName("resueltasActividad");anterior->setObjectName("anteriorActividad");siguiente->setObjectName("siguienteActividad");limpiar->setObjectName("limpiarActividad");
        for(auto *v:valores)v->setStyleSheet("font-size: 29px; font-weight: 600; color: #ed916f;");
        espera=new QTimer(this);espera->setSingleShot(true);connect(espera,&QTimer::timeout,this,&ActividadAdministrativa::consultar);
        connect(buscar,&QLineEdit::textChanged,this,[this]{actualizar();});for(auto *c:{admin,tipo})connect(c,&QComboBox::currentIndexChanged,this,[this]{actualizar();});for(auto *c:{desde,hasta})connect(c,&QDateEdit::dateChanged,this,[this]{actualizar();});
        connect(limpiar,&QPushButton::clicked,this,[this]{const QSignalBlocker a(buscar),b(admin),c(tipo),d(desde),e(hasta);buscar->clear();admin->setCurrentIndex(0);tipo->setCurrentIndex(0);desde->setDate(QDate::currentDate().addDays(-30));hasta->setDate(QDate::currentDate());actualizar();});
        connect(recargar,&QPushButton::clicked,this,[this]{actualizar(false);});connect(anterior,&QPushButton::clicked,this,[this]{if(pagina>0){--pagina;actualizar(false);}});connect(siguiente,&QPushButton::clicked,this,[this]{++pagina;actualizar(false);});
        connect(tabla,&QTableWidget::cellClicked,this,[this](int r,int){detalle(r);});connect(tabla,&QTableWidget::itemActivated,this,[this](QTableWidgetItem *item){detalle(item->row());});actualizar();adaptar(width());
}
void ActividadAdministrativa::resizeEvent(QResizeEvent *e){QWidget::resizeEvent(e);adaptar(e->size().width());}
void ActividadAdministrativa::actualizar(bool reiniciar){
    if(reiniciar)pagina=0;++version;eventos.clear();tabla->setRowCount(0);total->setText("0");participantes->setText("0");resueltas->setText("0");anterior->setEnabled(false);siguiente->setEnabled(false);contador->setText("Consultando actividad…");espera->start(200);
}
void ActividadAdministrativa::consultar(){
    if(ocupado)return;ocupado=true;espera->stop();const auto turno=version;const auto identidad=sesion;
    const FiltroActividad f{buscar->text(),tipo->currentData().toString(),admin->currentData().toInt(),pagina,desde->date(),hasta->date()};
    auto *t=new QFutureWatcher<ResultadoActividad>(this);connect(t,&QFutureWatcher<ResultadoActividad>::finished,this,[this,t,turno]{auto r=t->result();t->deleteLater();ocupado=false;if(turno!=version){consultar();return;}if(!r.correcto()){contador->setText(r.error);return;}
        const auto actor=admin->currentData();const auto accion=tipo->currentData();{QSignalBlocker a(admin),b(tipo);admin->clear();admin->addItem("Todos los administradores",0);for(auto x:r.actores)admin->addItem(x.nombre,x.id);int i=admin->findData(actor);if(i<0 && actor.toInt()){admin->addItem("Administrador sin eventos",actor);i=admin->count()-1;}admin->setCurrentIndex(qMax(0,i));tipo->clear();tipo->addItem("Todas las acciones",QString());for(auto x:r.acciones)tipo->addItem(ServicioActividad::nombreAccion(x),x);i=tipo->findData(accion);if(i<0 && !accion.toString().isEmpty()){tipo->addItem(ServicioActividad::nombreAccion(accion.toString()),accion);i=tipo->count()-1;}tipo->setCurrentIndex(qMax(0,i));}
        eventos=r.eventos;pagina=r.pagina;total->setText(QString::number(r.total));participantes->setText(QString::number(r.participantes));resueltas->setText(QString::number(r.resueltas));for(auto *cifra:{total,participantes,resueltas})static_cast<CifraAnimada*>(cifra)->animar();tabla->setRowCount(eventos.size());for(int fila=0;fila<eventos.size();++fila){const auto &e=eventos[fila];const QStringList campos={e.fecha.toString("dd/MM/yyyy · HH:mm"),e.responsable,ServicioActividad::nombreAccion(e.accion),e.objetivo,"Ver detalle →"};for(int c=0;c<campos.size();++c){auto *item=new QTableWidgetItem(campos[c]);item->setToolTip(campos[c]);tabla->setItem(fila,c,item);}}
        contador->setText(r.total?QString("%1 resultados · Página %2 de %3").arg(r.total).arg(pagina+1).arg((r.total+7)/8):"No hay acciones que coincidan con los filtros.");anterior->setEnabled(pagina>0);siguiente->setEnabled((pagina+1)*8<r.total);tabla->resizeRowsToContents();
    });t->setFuture(QtConcurrent::run([identidad,f]{return consultarBD(identidad,f);}));
}
void ActividadAdministrativa::detalle(int fila){
    if(fila<0 || fila>=eventos.size())return;const int id=eventos[fila].id;const auto identidad=sesion;
    DialogoGuardado d(this);d.setObjectName("detalleActividad");d.setWindowTitle("Detalle de actividad");d.resize(780,680);auto *raiz=new QVBoxLayout(&d);auto *fondo=new FondoAcceso;raiz->addWidget(fondo);auto *l=new QVBoxLayout(fondo);l->setContentsMargins(20,20,20,20);
    auto *titulo=texto("Consultando evento…","section");l->addWidget(titulo);auto *lectura=new QTextBrowser;/* Estilo con selector: sin él, el relleno también se aplicaba a la barra de desplazamiento y la ocultaba. */lectura->setObjectName("textoDetalleActividad");lectura->setStyleSheet("QTextBrowser#textoDetalleActividad { background: transparent; border: none; padding: 8px; }");lectura->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);lectura->setReadOnly(true);lectura->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);l->addWidget(lectura,1);l->addWidget(texto("Registro de solo lectura. Las instantáneas conservan los cambios guardados.","caption"));auto *cerrar=new QPushButton("Cerrar detalle");l->addWidget(cerrar,0,Qt::AlignRight);connect(cerrar,&QPushButton::clicked,&d,&QDialog::accept);d.setEnabled(false);
    auto *t=new QFutureWatcher<ResultadoActividad>(&d);connect(t,&QFutureWatcher<ResultadoActividad>::finished,&d,[&]{auto r=t->result();t->deleteLater();d.setEnabled(true);if(!r.correcto()){titulo->setText("No se pudo abrir el detalle");lectura->setPlainText(r.error);return;}const auto &e=r.detalle;titulo->setText(ServicioActividad::nombreAccion(e.accion));lectura->setHtml(contenidoDetalleActividad(e));});t->setFuture(QtConcurrent::run([identidad,id]{return consultarBD(identidad,{},id);}));d.exec();
}
