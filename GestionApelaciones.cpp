#include "Presentacion.h"
#include "ComponentesVisuales.h"
#include "GestionApelaciones.h"
#include "TareaAcceso.h"
#include "CampoContrasena.h"
#include "SelectorDesplegable.h"
#include "FondoAcceso.h"
#include "DialogoConfirmacion.h"
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>
#include <QScrollArea>
#include <QScrollBar>
#include <QVBoxLayout>
#include <QTimer>
#include <QTextCursor>

namespace {
QLabel *etiqueta(const QString &s,const char *nombre="") {auto *l=new QLabel(s);l->setWordWrap(qstrcmp(nombre,"badge")!=0);l->setTextFormat(Qt::PlainText);l->setObjectName(nombre);if(qstrcmp(nombre,"badge")==0)l->setProperty("tono",tonoParaEstado(s));return l;}
QPushButton *boton(const QString &s,QBoxLayout *l,const char *nombre){auto *b=new QPushButton(s);b->setObjectName(nombre);b->setAutoDefault(false);l->addWidget(b);return b;}
QString normalizar(const QString &s){QString r;for(auto c:s.normalized(QString::NormalizationForm_D).toCaseFolded())if(c.category()!=QChar::Mark_NonSpacing && c.category()!=QChar::Mark_SpacingCombining)r+=c;return r.trimmed();}
QString fecha(const QDateTime &d){return d.isValid()?d.toString("dd/MM/yyyy HH:mm"):"Sin fecha";}
QString estadoVisible(const QString &s){return s=="PENDIENTE"?"Pendiente":s=="APROBADA"?"Aprobada":s=="RECHAZADA"?"Rechazada":"Estado no reconocido";}
using Trabajo=std::function<ResultadoApelaciones(ServicioApelaciones &)>;
void ejecutar(QWidget *w,Trabajo trabajo,std::function<void(ResultadoApelaciones)> fin){
    w->setEnabled(false);auto *t=new QFutureWatcher<ResultadoApelaciones>(w);
    QObject::connect(t,&QFutureWatcher<ResultadoApelaciones>::finished,w,[=]{auto r=t->result();t->deleteLater();w->setEnabled(true);fin(r);});
    t->setFuture(QtConcurrent::run([trabajo]{ConexionBD c;QString error;if(!c.abrir(error)){ResultadoApelaciones r;r.error=error;return r;}ServicioApelaciones servicio(c.base());return trabajo(servicio);}));
}
// Para el cliente, la lista mide lo que su contenido (entre 140 y 340 px): con una sola
// solicitud no queda un hueco vacío antes del formulario. Recalcula al cambiar el contenido.
class AlturaLista:public QObject{
    QScrollArea *scroll;
public:
    explicit AlturaLista(QScrollArea *s):QObject(s),scroll(s){s->widget()->installEventFilter(this);}
    bool eventFilter(QObject *o,QEvent *e) override{
        if(e->type()==QEvent::LayoutRequest || e->type()==QEvent::Resize){
            const int limite=qBound(140,scroll->widget()->layout()->sizeHint().height()+2*scroll->frameWidth(),340);
            if(scroll->maximumHeight()!=limite)scroll->setMaximumHeight(limite);
        }
        return QObject::eventFilter(o,e);
    }
};
QTextEdit *campoMensaje(QVBoxLayout *l,const char *nombre){
    auto *e=new QTextEdit;e->setObjectName(nombre);e->setStyleSheet("QTextEdit{background:#1b1b20;border:1px solid #51464a;border-radius:8px;padding:12px;}QTextEdit:focus{border-color:#ed916f;}QTextEdit:disabled{color:#a89f9c;background:#19181b;}");e->setAcceptRichText(false);e->setMinimumHeight(90);e->setMaximumHeight(130);e->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);l->addWidget(e);
    auto *contador=etiqueta("0 / 2000 caracteres","caption");l->addWidget(contador);
    QObject::connect(e,&QTextEdit::textChanged,e,[e,contador]{
        if(e->toPlainText().size()>2000){QTextCursor c(e->document());c.setPosition(2000);c.movePosition(QTextCursor::End,QTextCursor::KeepAnchor);c.removeSelectedText();}
        contador->setText(QString("%1 / 2000 caracteres").arg(e->toPlainText().size()));
    });return e;
}
}
GestionApelaciones::GestionApelaciones(const Sesion &s,QWidget *padre):QWidget(padre),sesion(s){
    const bool admin=s.rol==Rol::Administrador;if(!admin)setMaximumWidth(1100);auto *l=new QVBoxLayout(this);l->setContentsMargins(0,0,0,0);l->setSpacing(18);
    if(!admin){auto *filaTitulo=new QHBoxLayout;filaTitulo->setSpacing(12);filaTitulo->addWidget(etiqueta("Cuenta deshabilitada","title"));/* Fase 3: el estado de la cuenta va junto al título, con los tonos del tema. */estadoCuenta=etiqueta("CONSULTANDO","badge");estadoCuenta->setAccessibleName("Estado de la cuenta");filaTitulo->addWidget(estadoCuenta,0,Qt::AlignVCenter);filaTitulo->addStretch();l->addLayout(filaTitulo);l->addWidget(etiqueta(QStringList{s.nombre,s.paterno,s.materno}.join(' '),"section"));suspension=etiqueta("Consultando suspensión…","suspensionApelaciones");suspension->setStyleSheet("background: #27201e; border: 1px solid #594033; border-radius: 10px; padding: 16px; color: #ebc5b5;");l->addWidget(suspension);}
    auto *barra=new QHBoxLayout;l->addLayout(barra);if(!admin){barra->addWidget(etiqueta("Tus solicitudes","section"));barra->addStretch();}
    if(admin){buscar=new QLineEdit;buscar->setObjectName("buscarApelaciones");buscar->setPlaceholderText("Buscar por nombre o correo…");buscar->setClearButtonEnabled(true);barra->addWidget(buscar,1);filtro=new SelectorDesplegable;filtro->setObjectName("filtroApelaciones");filtro->addItems({"Todas","Pendiente","Aprobada","Rechazada"});barra->addWidget(filtro);connect(buscar,&QLineEdit::textChanged,this,[this]{mostrar();});connect(filtro,&QComboBox::currentIndexChanged,this,[this]{mostrar();});}
    auto *actualizar=boton("Actualizar",barra,"actualizarApelaciones");usarIconoActualizar(actualizar);connect(actualizar,&QPushButton::clicked,this,&GestionApelaciones::recargar);
    resumen=etiqueta("","resumenApelaciones");estado=etiqueta("","estadoApelaciones");estado->setStyleSheet("color:#c7b8b1;background:#1c191b;border:1px dashed #514247;border-radius:10px;padding:18px;");resumen->hide();estado->hide();l->addWidget(resumen);
    // Fase 3: contadores como distintivos de color (mismos tonos que los estados) y «Mostrando» como texto discreto.
    conteos=new QWidget;conteos->setObjectName("contadoresApelaciones");conteos->setStyleSheet("QWidget#contadoresApelaciones{background:transparent;}");auto *filaConteos=new QHBoxLayout(conteos);filaConteos->setContentsMargins(0,0,0,0);filaConteos->setSpacing(8);
    const char *tonos[]={"aviso","exito","peligro"};
    for(int i=0;i<3;++i){contadores[i]=etiqueta("","badge");contadores[i]->setProperty("tono",tonos[i]);filaConteos->addWidget(contadores[i]);}
    contadores[3]=etiqueta("","caption");filaConteos->addSpacing(4);filaConteos->addWidget(contadores[3]);filaConteos->addStretch();conteos->hide();
    l->addWidget(conteos);l->addWidget(estado);vacio=new MensajeVacio(admin?19:10);vacio->setObjectName("vacioApelaciones");vacio->hide();l->addWidget(vacio);
    auto *scroll=new QScrollArea;scroll->setObjectName("historialApelaciones");scroll->setWidgetResizable(true);scroll->setMinimumHeight(140);if(!admin)scroll->setMaximumHeight(340);auto *contenido=new QWidget;contenido->setObjectName("page");lista=new QVBoxLayout(contenido);lista->setContentsMargins(0,0,8,0);lista->setSpacing(14);scroll->setWidget(contenido);l->addWidget(scroll,admin?1:0);
    // Mientras carga, la lista vacía no se muestra: el aviso de estado ocupa su lugar y no queda un bloque negro.
    scroll->setStyleSheet("QScrollArea#historialApelaciones, QScrollArea#historialApelaciones > QWidget#qt_scrollarea_viewport { background: transparent; }");scroll->hide();if(!admin)new AlturaLista(scroll);
    connect(scroll->verticalScrollBar(),&QScrollBar::rangeChanged,this,[this](int,int maximo){lista->setContentsMargins(0,0,maximo>0?8:0,0);});
    // Sin lista visible, el espacio sobrante queda abajo: el resumen y el estado vacío no se separan.
    if(admin)l->addStretch();
    if(!admin){auto *formulario=new QFrame(this);formulario->setObjectName("card");l->addWidget(formulario);auto *form=new QVBoxLayout(formulario);form->setContentsMargins(22,20,22,20);form->setSpacing(12);form->addWidget(etiqueta("Solicitar una revisión","section"));form->addWidget(etiqueta("Describe tu situación y la información que ayude a revisar tu suspensión.","muted"));mensaje=campoMensaje(form,"mensajeApelacion");mensaje->setPlaceholderText("Explica por qué solicitas la revisión de tu suspensión.");auto *acciones=new QHBoxLayout;form->addLayout(acciones);acciones->addStretch();enviar=boton("Enviar apelación",acciones,"enviarApelacion");enviar->setStyleSheet("QPushButton{background:#ed916f;color:#17100e;}QPushButton:disabled{background:#322825;color:#b9ada9;}");enviar->setEnabled(false);auto *salir=boton("Cerrar sesión",l,"salirApelaciones");l->setAlignment(salir,Qt::AlignLeft);l->addStretch();connect(salir,&QPushButton::clicked,this,&GestionApelaciones::salirSolicitado);
        connect(enviar,&QPushButton::clicked,this,[this]{const QString t=mensaje->toPlainText();const auto error=ServicioApelaciones::validarMensaje(t);if(!error.isEmpty()){estado->show();estado->setText(error);return;}const auto identidad=sesion;const int id=datos.suspensionId;ejecutar(this,[identidad,id,t](ServicioApelaciones &s){return s.enviar(identidad,id,t);},[this](ResultadoApelaciones r){if(!r.correcto()){estado->show();estado->setText(r.error);return;}mensaje->clear();recargar();avisoBreve(this,"Solicitud enviada. Su resolución aparecerá aquí.");});});ocupableAlPulsar(enviar);
    }
    QTimer::singleShot(0,this,&GestionApelaciones::recargar);
}
void GestionApelaciones::recargar(){
    if(!isEnabled())return;estado->show();estado->setText("Consultando apelaciones…");const auto identidad=sesion;
    ejecutar(this,[identidad](ServicioApelaciones &s){return s.listar(identidad);},[this](ResultadoApelaciones r){datos=r;mostrar();});
}
void GestionApelaciones::mostrar(){
    while(auto *item=lista->takeAt(0)){if(auto *w=item->widget()){w->hide();w->deleteLater();}delete item;}
    const bool admin=sesion.rol==Rol::Administrador;
    int pendientes=0,aprobadas=0,rechazadas=0,visibles=0;
    for(const auto &a:datos.registros){
        const bool coincide=!admin || normalizar(a.nombre+" "+a.correo).contains(normalizar(buscar->text()));if(!coincide)continue;
        pendientes+=a.estado=="PENDIENTE";aprobadas+=a.estado=="APROBADA";rechazadas+=a.estado=="RECHAZADA";
        if(admin && filtro->currentIndex()!=0 && filtro->currentText()!=estadoVisible(a.estado))continue;
        ++visibles;auto *tarjeta=new QFrame(this);tarjeta->setObjectName("card");auto *l=new QVBoxLayout(tarjeta);l->setContentsMargins(18,16,18,16);l->setSpacing(10);lista->addWidget(tarjeta);
        if(admin){l->addWidget(etiqueta(a.nombre,"section"));l->addWidget(etiqueta(a.correo,"muted"));}
        {auto *fila=new QHBoxLayout;fila->setSpacing(Espacio::m);fila->addWidget(etiqueta(estadoVisible(a.estado).toUpper(),"badge"));auto *creada=etiqueta("Solicitud del "+fecha(a.creadaEn),"caption");creada->setWordWrap(false);fila->addWidget(creada);fila->addStretch();l->addLayout(fila);}
        l->addWidget(etiqueta("Suspensión del "+fecha(a.suspendidaEn)+" · "+a.motivo,"caption"));
        l->addWidget(etiqueta("SOLICITUD","eyebrow"));
        auto *solicitud=new DocumentoLectura("<p>"+escaparTexto(a.mensaje)+"</p>");solicitud->setObjectName("textoSolicitudApelacion");solicitud->limitarAltura(160);solicitud->setAccessibleName("Mensaje de la solicitud; desplazable si es largo");solicitud->setOpenExternalLinks(false);l->addWidget(solicitud);
        if(!a.respuesta.isEmpty()){auto *respuestaMarco=new QFrame(tarjeta);respuestaMarco->setStyleSheet("QFrame{background:#241e1d;border-radius:8px;}QLabel{background:transparent;border:none;}");auto *respuestaLayout=new QVBoxLayout(respuestaMarco);respuestaLayout->setContentsMargins(14,12,14,12);respuestaLayout->addWidget(etiqueta("RESPUESTA · "+fecha(a.resueltaEn),"eyebrow"));auto *respuesta=new DocumentoLectura("<p>"+escaparTexto(a.respuesta)+"</p>");respuesta->setObjectName("textoRespuestaApelacion");respuesta->limitarAltura(160);respuesta->setAccessibleName("Respuesta; desplazable si es larga");respuesta->setOpenExternalLinks(false);respuestaLayout->addWidget(respuesta);if(admin)respuestaLayout->addWidget(etiqueta("Resolvió: "+a.responsable,"caption"));l->addWidget(respuestaMarco);}
        if(admin && a.estado=="PENDIENTE" && !a.reactivadaEn.isValid()){auto *acciones=filaAcciones(l);for(bool aprobar:{false,true}){auto *b=boton(aprobar?"Aprobar y reactivar":"Rechazar",acciones,aprobar?"aprobarApelacion":"rechazarApelacion");if(aprobar)usarRol(b,"principal"); /* 01: aprobar primario, rechazar secundario. */b->setProperty("apelacionId",a.id);connect(b,&QPushButton::clicked,this,[this,a,aprobar]{resolver(a,aprobar);});}}
    }
    findChild<QScrollArea*>("historialApelaciones")->setVisible(visibles>0);lista->addStretch();resumen->hide();resumen->setText(QString("Pendientes: %1 · Aprobadas: %2 · Rechazadas: %3 · Mostrando: %4").arg(pendientes).arg(aprobadas).arg(rechazadas).arg(visibles));
    const int cantidades[]={pendientes,aprobadas,rechazadas,visibles};const QStringList nombres={"PENDIENTES","APROBADAS","RECHAZADAS","Mostrando"};
    for(int i=0;i<4;++i)contadores[i]->setText(nombres[i]+(i<3?" · ":": ")+QString::number(cantidades[i]));conteos->setVisible(admin && datos.correcto()); // El cliente ya ve el estado en su tarjeta: los conteos solo ayudan al administrador
    if(estadoCuenta){const bool reactivada=datos.correcto()&&datos.suspensionId==0;estadoCuenta->setText(!datos.correcto()?"SIN CONEXIÓN":reactivada?"REACTIVADA":datos.pendiente?"REVISIÓN PENDIENTE":"SUSPENDIDA");estadoCuenta->setProperty("tono",!datos.correcto()?"neutro":reactivada?"exito":datos.pendiente?"aviso":"peligro");estadoCuenta->style()->unpolish(estadoCuenta);estadoCuenta->style()->polish(estadoCuenta);}
    estado->setText(!datos.correcto()?datos.error:QString());estado->setVisible(!estado->text().isEmpty());
    if(!admin)vacio->setMensaje("Todavía no tienes solicitudes registradas.","Puedes iniciar una revisión con el formulario de abajo.");else if(datos.registros.isEmpty())vacio->setMensaje("Aún no hay solicitudes de revisión.","Las apelaciones de las cuentas deshabilitadas aparecerán aquí.");else vacio->setMensaje("No hay solicitudes que coincidan con tus filtros.","Prueba con otro nombre, correo o estado.");vacio->setVisible(datos.correcto() && !visibles);
    if(!admin){const bool habilitar=datos.correcto() && datos.suspensionId>0 && !datos.pendiente;enviar->setEnabled(habilitar);mensaje->setEnabled(habilitar);
        suspension->setText(!datos.correcto()?"No se pudo consultar el estado de tu cuenta.":datos.suspensionId==0?"Tu cuenta fue reactivada. Cierra sesión e ingresa nuevamente para continuar.":"Motivo: "+datos.motivo+" · Fecha: "+fecha(datos.suspendidaEn)+(datos.pendiente?"\nYa tienes una apelación pendiente. Pulsa Actualizar para consultar su resolución.":"\nPuedes enviar una solicitud de revisión."));}
}
void GestionApelaciones::resolver(const ApelacionGuardada &a,bool aprobar){
    // Mismo diálogo compacto que las demás confirmaciones: qué se resuelve, para quién, la respuesta y el folio.
    DialogoGuardado d(this);d.setObjectName("resolverApelacion");
    auto partes=armarConfirmacion(d,aprobar?"Aprobar apelación":"Rechazar apelación",aprobar?12:16,aprobar?"Aprobar y reactivar cuenta":"Rechazar apelación",aprobar?"La cuenta se reactivará y el cliente verá tu respuesta.":"La cuenta seguirá deshabilitada y el cliente verá tu respuesta.",580);auto *l=partes.contenido;
    resumenConfirmacion(l,{{"Cliente",a.nombre},{"Correo electrónico",a.correo},{"Suspensión",fecha(a.suspendidaEn)+" · "+a.motivo}});
    auto *titulo=etiqueta(aprobar?"Respuesta para el cliente":"Motivo del rechazo");l->addWidget(titulo);
    auto *respuesta=campoMensaje(l,"respuestaApelacion");titulo->setBuddy(respuesta);if(aprobar)respuesta->setPlainText("Tu solicitud fue aprobada. Puedes volver a iniciar sesión para acceder a tu cuenta.");else respuesta->setPlaceholderText("Explica al cliente por qué se rechaza su solicitud.");
    auto *folio=campoFolio(l,"folioApelacion");if(!aprobar)QTimer::singleShot(0,respuesta,[respuesta]{respuesta->setFocus();});auto *error=mensajeDialogo(partes,"errorResolucionApelacion");
    auto *confirmar=botonesConfirmacion(d,partes,"Confirmar resolución","principal","confirmarResolucion","cancelarResolucion");confirmarConEnter(folio,confirmar);
    connect(confirmar,&QPushButton::clicked,&d,[&]{const auto t=respuesta->toPlainText();QString e=ServicioApelaciones::validarMensaje(t);if(e.isEmpty() && folio->text().trimmed().isEmpty())e="Ingresa tu folio para continuar.";if(!e.isEmpty()){error->setText(e);sacudir(folio->text().trimmed().isEmpty() && !t.trimmed().isEmpty()?static_cast<QWidget*>(folio):respuesta);return;}const auto identidad=sesion;const auto codigo=folio->text();error->setText("Guardando resolución…");ejecutar(&d,[identidad,codigo,a,aprobar,t](ServicioApelaciones &s){return s.resolver(identidad,codigo,a.id,a.revision,aprobar,t);},[&](ResultadoApelaciones r){if(!r.correcto()){error->setText(r.error);sacudir(folio);return;}d.accept();});});
    ajustarConfirmacion(d,580);if(d.exec()==QDialog::Accepted){recargar();avisoBreve(this,aprobar?"Apelación aprobada: la cuenta se reactivó.":"Apelación rechazada: el cliente verá tu respuesta.");}
}
