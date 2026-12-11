#include "Presentacion.h"
#include "ComponentesVisuales.h"
#include "ComparadorSimulaciones.h"
#include "SelectorDesplegable.h"
#include "ConexionBD.h"
#include <QtConcurrent>
#include <QFutureWatcher>
#include <QCompleter>
#include <QFrame>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QPainter>
#include <QPushButton>
#include <QResizeEvent>
#include <QSignalBlocker>
#include <QTableWidget>

#include <QVBoxLayout>

namespace {
QLabel *etiqueta(const QString &s,const char *tipo) {
    auto *l=new QLabel(s);l->setObjectName(tipo);l->setTextFormat(Qt::PlainText);l->setWordWrap(true);return l;
}
QVBoxLayout *tarjeta(QBoxLayout *fila) {
    auto *f=new QFrame;f->setObjectName("card");
    auto *l=new QVBoxLayout(f);l->setContentsMargins(20,16,20,16);l->setSpacing(8);fila->addWidget(f,1);return l;
}
QString dinero(qint64 v){return "$"+MotorPrestamo::dinero(v);}
QString tasa(int v){return QLocale(QLocale::Spanish,QLocale::Mexico).toString(v/10000.0,'f',v%100?4:2)+" %";}
QIcon icono(int tipo) {
    QPixmap pix(48,48);pix.fill(Qt::transparent);QPainter p(&pix);p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(colorTema("acento"),2.5,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));
    if(tipo==0){p.drawEllipse(QRectF(9,9,22,22));p.drawLine(28,28,39,39);}
    else if(tipo==4){p.drawRoundedRect(QRectF(7,10,34,31),4,4);p.drawLine(7,20,41,20);p.drawLine(16,6,16,14);p.drawLine(32,6,32,14);}
    else if(tipo==3){p.drawRoundedRect(QRectF(6,12,36,27),4,4);p.drawRect(QRectF(28,20,14,11));p.drawPoint(33,25);}
    else {p.drawEllipse(QRectF(6,6,36,36));p.drawLine(24,13,24,34);p.drawLine(17,27,24,34);p.drawLine(24,34,31,27);}
    return QIcon(pix);
}
}
ComparadorSimulaciones::ComparadorSimulaciones(QWidget *parent):QWidget(parent) {
    setObjectName("comparisonContent");auto *raiz=new QVBoxLayout(this);raiz->setContentsMargins(0,0,0,0);raiz->setSpacing(16);
    // Fase 3: «Actualizar» comparte renglón con el título de la sección, como en «Comparación al detalle».
    auto *barra=new QHBoxLayout;barra->addWidget(etiqueta("Elige dos simulaciones","section"),1);actualizar=new QPushButton;usarIconoActualizar(actualizar);actualizar->setObjectName("actualizarComparador");barra->addWidget(actualizar);raiz->addLayout(barra);
    opciones=new QHBoxLayout;opciones->setSpacing(16);raiz->addLayout(opciones);
    for(int i=0;i<2;++i) {
        auto *c=tarjeta(opciones);c->addWidget(etiqueta(i==0?"OPCIÓN A":"OPCIÓN B","eyebrow"));
        auto *titulo=etiqueta("Buscar y elegir simulación","caption");c->addWidget(titulo);
        auto *s=new SelectorDesplegable;selectores[i]=s;s->setObjectName(i==0?"opcionA":"opcionB");
        s->setEditable(true);s->setInsertPolicy(QComboBox::NoInsert);s->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Fixed);
        s->setAccessibleName(i==0?"Simulación de la opción A":"Simulación de la opción B");titulo->setBuddy(s);
        auto *lupa=s->lineEdit()->addAction(icono(0),QLineEdit::LeadingPosition);alCambiarApariencia(s,[lupa]{lupa->setIcon(icono(0));});
        s->lineEdit()->setPlaceholderText("Escribe un nombre…");
        s->completer()->setCompletionMode(QCompleter::PopupCompletion);s->completer()->setFilterMode(Qt::MatchContains);s->completer()->setCaseSensitivity(Qt::CaseInsensitive);
        c->addWidget(s);c->addSpacing(8);c->addWidget(etiqueta("Primer pago","muted"));
        cuotas[i]=etiqueta("—","metricAccent");c->addWidget(cuotas[i]);detalles[i]=etiqueta("","caption");c->addWidget(detalles[i]);
    }
    estado=etiqueta("","comparisonNotice");estado->setObjectName("estadoComparador");raiz->addWidget(estado);
    resumen=new QGridLayout;resumen->setSpacing(16);raiz->addLayout(resumen);
    const QStringList titulos={"Menor primer pago","Menores intereses","Menor total","Menor plazo"};
    for(int i=0;i<4;++i) {
        auto *f=new QFrame;f->setObjectName("card");tarjetasResumen[i]=f;resumen->addWidget(f,0,i);
        auto *c=new QVBoxLayout(f);c->setContentsMargins(20,16,20,16);c->setSpacing(8);
        auto *cabecera=new QHBoxLayout;auto *imagen=new QLabel;alCambiarApariencia(imagen,[imagen,i]{imagen->setPixmap(icono(i+1).pixmap(22,22));});imagen->setFixedSize(24,24);
        cabecera->addWidget(imagen);cabecera->addWidget(etiqueta(titulos[i],"muted"),1);c->addLayout(cabecera);
        ganadores[i]=etiqueta("Pendiente","section");ganadores[i]->setObjectName("resultadoComparador"+QString::number(i));c->addWidget(ganadores[i]);
        diferencias[i]=etiqueta("","caption");c->addWidget(diferencias[i]);
    }
    raiz->addWidget(etiqueta("Comparación al detalle","section"));tabla=new QTableWidget(7,3);tabla->setObjectName("tablaComparador");
    tabla->setAccessibleName("Detalle de las dos simulaciones seleccionadas");tabla->setHorizontalHeaderLabels({"Concepto","Opción A","Opción B"});
    tabla->verticalHeader()->hide();tabla->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);tabla->horizontalHeader()->setMinimumSectionSize(120);
    tabla->setEditTriggers(QAbstractItemView::NoEditTriggers);tabla->setSelectionMode(QAbstractItemView::NoSelection);tabla->setFocusPolicy(Qt::NoFocus);
    tabla->setShowGrid(false);tabla->setAlternatingRowColors(true);alCambiarApariencia(tabla,[this]{tabla->setMinimumHeight(medida(350));});pulirTabla(tabla,{1,2});altoTabla(tabla,42);
    const QStringList conceptos={"Monto solicitado","Tasa nominal anual","Plazo","Primer pago","Último pago","Intereses totales","Total por pagar"};
    for(int r=0;r<7;++r){tabla->setItem(r,0,new QTableWidgetItem(conceptos[r]));for(int c=1;c<3;++c){auto *item=new QTableWidgetItem("—");item->setTextAlignment(Qt::AlignRight|Qt::AlignVCenter);tabla->setItem(r,c,item);}}
    raiz->addWidget(tabla);raiz->addWidget(etiqueta("MXN · Importes de las cuotas guardadas. Sin comisiones, seguros ni impuestos. Los resultados son informativos; cada criterio se compara por separado.","caption"));
    for(auto *s:selectores){connect(s,&QComboBox::currentTextChanged,this,[this]{seleccionCambiada();});connect(s,qOverload<int>(&QComboBox::currentIndexChanged),this,[this]{seleccionCambiada();});}
    connect(actualizar,&QPushButton::clicked,this,[this]{recargar(sesion);});
    limpiar({}); // Sin aviso: la instrucción ya está en «Elige dos simulaciones».
}
void ComparadorSimulaciones::resizeEvent(QResizeEvent *e) {
    QWidget::resizeEvent(e);opciones->setDirection(width()<medida(580)?QBoxLayout::TopToBottom:QBoxLayout::LeftToRight);
    const int columnas=width()<medida(580)?1:width()<medida(1000)?2:4;
    for(auto *tarjeta:tarjetasResumen)resumen->removeWidget(tarjeta);
    for(int c=0;c<4;++c)resumen->setColumnStretch(c,c<columnas?1:0);
    for(int i=0;i<4;++i)resumen->addWidget(tarjetasResumen[i],i/columnas,i%columnas);
}
int ComparadorSimulaciones::seleccionado(int i) const {
    auto *s=selectores[i];return s->currentIndex()>=0 && s->currentText()==s->itemText(s->currentIndex())?s->currentData().toInt():0;
}
void ComparadorSimulaciones::limpiar(const QString &mensaje) {
    // Fase 3: el aviso solo aparece cuando informa algo (consulta, error, resultado); no repite la instrucción.
    estado->setText(mensaje);estado->setVisible(!mensaje.isEmpty());setProperty("comparacionValida",false);
    for(int i=0;i<2;++i){cuotas[i]->setText("—");detalles[i]->setText("Elige una simulación para consultar sus pagos.");}
    for(int r=0;r<7;++r)for(int c=1;c<3;++c)tabla->item(r,c)->setText("—");
    for(int i=0;i<4;++i){ganadores[i]->setText("Pendiente");diferencias[i]->setText("Elige las dos opciones.");}
}
void ComparadorSimulaciones::iniciar(const Sesion &identidad) {
    if(!sesion.valida() || sesion.usuarioId!=identidad.usuarioId || sesion.rol!=identidad.rol)recargar(identidad);
}
void ComparadorSimulaciones::recargar(const Sesion &identidad) {
    if(sesion.usuarioId!=identidad.usuarioId || sesion.rol!=identidad.rol){for(auto *s:selectores){QSignalBlocker b(s);s->clear();}}
    sesion=identidad;++revision;listarPendiente=true;limpiar("Consultando tus simulaciones guardadas…");procesar();
}
void ComparadorSimulaciones::seleccionCambiada() {
    ++revision;const int a=seleccionado(0);
    // Si las dos opciones son la misma se avisa al instante, aunque siga una consulta anterior; si no, sin aviso hasta que haya algo que informar.
    limpiar(a>0 && a==seleccionado(1)?QStringLiteral("Selecciona dos simulaciones distintas."):QString());procesar();
}
void ComparadorSimulaciones::poblar(const QVector<RegistroHistorial> &registros) {
    for(int i=0;i<2;++i) {
        auto *s=selectores[i];const int id=seleccionado(i);QSignalBlocker bloqueador(s);s->clear();
        for(const auto &r:registros){s->addItem(r.nombre,r.id);s->setItemData(s->count()-1,r.nombre+" · "+dinero(r.montoCentavos)+" MXN · "+QString::number(r.meses)+" meses · "+tasa(r.tasaDiezmilesimas),Qt::ToolTipRole);}
        s->setCurrentIndex(s->findData(id));if(s->currentIndex()<0)s->clearEditText();s->setEnabled(!registros.isEmpty());
    }
}
void ComparadorSimulaciones::procesar() {
    if(ocupado)return;
    const auto identidad=sesion;const auto solicitud=revision;
    if(listarPendiente) {
        ocupado=true;actualizar->setEnabled(false);for(auto *s:selectores)s->setEnabled(false);
        auto *tarea=new QFutureWatcher<ResultadoHistorial>(this);
        connect(tarea,&QFutureWatcher<ResultadoHistorial>::finished,this,[=]{
            const auto r=tarea->result();tarea->deleteLater();ocupado=false;
            if(solicitud!=revision){procesar();return;}
            listarPendiente=false;actualizar->setEnabled(true);
            if(!r.correcto()){poblar({});limpiar(r.error);return;}
            poblar(r.registros);procesar();
        });
        tarea->setFuture(QtConcurrent::run([identidad]{ConexionBD c;QString error;if(!c.abrir(error)){ResultadoHistorial r;r.error=error;return r;}return ServicioHistorial(c.base()).listar(identidad);}));return;
    }
    const int a=seleccionado(0),b=seleccionado(1);actualizar->setEnabled(true);
    if(selectores[0]->count()<2){limpiar(selectores[0]->count()==0?"Aún no tienes simulaciones guardadas. Crea y guarda dos desde Inicio.":"Tienes una simulación guardada. Guarda otra para poder comparar.");return;}
    if(a<=0 || b<=0){limpiar({});return;}
    if(a==b){limpiar("Selecciona dos simulaciones distintas.");return;}
    ocupado=true;actualizar->setEnabled(false);limpiar("Consultando las cuotas de ambas opciones…");
    auto *tarea=new QFutureWatcher<ResultadoComparacion>(this);
    connect(tarea,&QFutureWatcher<ResultadoComparacion>::finished,this,[=]{
        const auto r=tarea->result();tarea->deleteLater();ocupado=false;
        if(solicitud!=revision){procesar();return;}
        actualizar->setEnabled(true);if(!r.correcto()){limpiar(r.error);return;}mostrar(r);
    });
    tarea->setFuture(QtConcurrent::run([identidad,a,b]{ConexionBD c;QString error;if(!c.abrir(error)){ResultadoComparacion r;r.error=error;return r;}return ServicioComparador(c.base()).comparar(identidad,a,b);}));
}
void ComparadorSimulaciones::mostrar(const ResultadoComparacion &r) {
    estado->show();
    const DetalleAmortizacion *op[]={&r.a,&r.b};
    for(int i=0;i<2;++i) {
        const auto &d=*op[i];cuotas[i]->setText(dinero(d.cuotas.first().pago));
        detalles[i]->setText(QString("%1 meses · %2 anual\nÚltimo pago: %3 MXN.%4").arg(d.meses).arg(tasa(d.tasaDiezmilesimas),dinero(d.cuotas.last().pago),d.cuotas.first().pago!=d.cuotas.last().pago?" Difiere del primero.":""));
        const QStringList valores={dinero(d.monto),tasa(d.tasaDiezmilesimas),QString::number(d.meses)+" meses",dinero(d.cuotas.first().pago),dinero(d.cuotas.last().pago),dinero(d.intereses),dinero(d.total)};
        for(int fila=0;fila<7;++fila)tabla->item(fila,i+1)->setText(valores[fila]);
    }
    estado->setText(r.a.monto!=r.b.monto?"Estas opciones tienen montos diferentes. Un total menor no demuestra por sí solo que una opción sea más barata.":"Mismo monto solicitado. Revisa pagos, intereses, total y plazo en conjunto.");
    if(r.a.monto==r.b.monto && r.a.tasaDiezmilesimas==r.b.tasaDiezmilesimas && r.a.meses==r.b.meses && r.a.cuotas.first().pago==r.b.cuotas.first().pago && r.a.cuotas.last().pago==r.b.cuotas.last().pago && r.a.intereses==r.b.intereses && r.a.total==r.b.total)
        estado->setText("Las dos opciones tienen los mismos valores en todos los conceptos comparados.");
    const qint64 a[]={r.a.cuotas.first().pago,r.a.intereses,r.a.total,r.a.meses},b[]={r.b.cuotas.first().pago,r.b.intereses,r.b.total,r.b.meses};
    for(int i=0;i<4;++i){const qint64 diferencia=qAbs(a[i]-b[i]);ganadores[i]->setText(!diferencia?(i==3?"Mismo plazo":"Mismo importe"):a[i]<b[i]?"Opción A":"Opción B");diferencias[i]->setText(!diferencia?"Sin diferencia entre opciones.":i==3?QString("%1 meses menos").arg(diferencia):dinero(diferencia)+(i==0?" menos en el primer pago":" menos en total"));}
    setProperty("comparacionValida",true);
}
