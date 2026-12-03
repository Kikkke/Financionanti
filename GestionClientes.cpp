#include "Presentacion.h"
#include "GestionClientes.h"
#include "FiltrosClientes.h"
#include "AvatarUsuario.h"
#include "FondoAcceso.h"
#include "CampoNacimiento.h"
#include "CampoContrasena.h"
#include "TareaAcceso.h"
#include "FichaPersona.h"
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QScrollArea>
#include <QRegularExpressionValidator>
#include <QTimer>
#include <QResizeEvent>
#include <algorithm>

namespace {
QLabel *texto(const QString &s,const char *tipo="") {auto *l=new QLabel(s);l->setTextFormat(Qt::PlainText);l->setWordWrap(qstrcmp(tipo,"badge")!=0);l->setObjectName(tipo);return l;}
QPushButton *boton(const QString &s,QBoxLayout *l,const char *nombre="") {auto *b=new QPushButton(s);b->setObjectName(nombre);b->setAutoDefault(false);l->addWidget(b);return b;}
// Concordancia en singular y plural: «1 simulación», «2 simulaciones».
QString cantidadSimulaciones(qsizetype n){return n==1?QString("1 simulación"):QString("%1 simulaciones").arg(n);}
QString normalizar(QString s){QString r;for(auto c:s.normalized(QString::NormalizationForm_D).toCaseFolded())if(c.category()!=QChar::Mark_NonSpacing && c.category()!=QChar::Mark_SpacingCombining)r+=c;return r.trimmed();}
QString acceso(const ClienteAdministrado &c){return c.ultimo.isValid()?c.ultimo.toString("dd/MM/yyyy HH:mm"):"Sin acceso";}
using Trabajo=std::function<ResultadoClientes(ServicioClientes &)>;
void ejecutar(QWidget *w,Trabajo trabajo,std::function<void(ResultadoClientes)> fin){
    w->setEnabled(false);auto *tarea=new QFutureWatcher<ResultadoClientes>(w);
    QObject::connect(tarea,&QFutureWatcher<ResultadoClientes>::finished,w,[=]{auto r=tarea->result();tarea->deleteLater();w->setEnabled(true);fin(r);});
    tarea->setFuture(QtConcurrent::run([trabajo]{ConexionBD c;QString error;if(!c.abrir(error)){ResultadoClientes r;r.error=error;return r;}ServicioClientes servicio(c.base());return trabajo(servicio);}));
}
// La autorización viaja con UNA operación, nunca se conserva en la ficha.
bool conFolio(QWidget *padre,const QString &titulo,std::function<ResultadoClientes(ServicioClientes &,const QString &)> operacion,ResultadoClientes *salida=nullptr){
    DialogoGuardado d(padre);d.setObjectName("autorizacionCliente");d.setWindowTitle("Confirmación administrativa");d.setMinimumWidth(430);auto *l=new QVBoxLayout(&d);
    l->addWidget(texto(titulo,"section"));l->addWidget(texto("Ingresa el folio del administrador de tu sesión para confirmar esta operación.","muted"));
    auto *folio=new QLineEdit;folio->setObjectName("folioGestionCliente");folio->setMaxLength(13);agregarVisibilidad(folio);l->addWidget(folio);
    auto *error=texto("","errorAutorizacionCliente");l->addWidget(error);auto *acciones=filaAcciones(l);
    auto *cancelar=boton("Cancelar",acciones),*aceptar=boton("Confirmar",acciones);cancelar->setDefault(false);usarRol(aceptar,"principal");
    confirmarConEnter(folio,aceptar);QObject::connect(cancelar,&QPushButton::clicked,&d,&QDialog::reject);
    QObject::connect(aceptar,&QPushButton::clicked,&d,[&]{const auto codigo=folio->text().trimmed().toUpper();if(codigo.isEmpty()){error->setText("Ingresa tu folio.");return;}
        error->setText("Verificando y procesando…");ejecutar(&d,[operacion,codigo](ServicioClientes &s){return operacion(s,codigo);},[&](ResultadoClientes r){if(!r.correcto()){error->setText(r.error);return;}if(salida)*salida=r;d.accept();});});
    return d.exec()==QDialog::Accepted;
}
QVBoxLayout *contenidoDialogo(DialogoGuardado &d,const QString &titulo){
    d.setWindowTitle(titulo);d.resize(620,680);d.setMinimumSize(460,440);auto *l=new QVBoxLayout(&d);auto *sc=new QScrollArea;sc->setWidgetResizable(true);l->addWidget(sc);auto *f=new FondoAcceso;sc->setWidget(f);auto *c=new QVBoxLayout(f);c->setContentsMargins(20,20,20,20);c->setSpacing(14);c->addWidget(texto(titulo,"title"));return c;
}
bool editarCliente(QWidget *padre,const Sesion &s,const ClienteAdministrado &c){
    DialogoGuardado d(padre);d.setObjectName("editorCliente");auto partes=armarDialogoPersona(d,"Editar datos del cliente",640,780);auto *l=partes.contenido;encabezadoPersona(l,avatarPersona(c.foto,56),"EDITANDO",c.completo(),c.correo);
    auto *n=new QLineEdit(c.nombre),*p=new QLineEdit(c.paterno),*m=new QLineEdit(c.materno),*correo=new QLineEdit(c.correo);n->setObjectName("nombreCliente");p->setObjectName("paternoCliente");m->setObjectName("maternoCliente");correo->setObjectName("correoCliente");
    for(auto *e:{n,p,m}){e->setMaxLength(40);e->setValidator(new QRegularExpressionValidator(QRegularExpression("[\\p{L}\\p{M} ]*"),e));}correo->setMaxLength(254);
    auto *fecha=crearCampoNacimiento();fecha->setDate(c.nacimiento);fecha->setObjectName("nacimientoCliente");auto *clave=new QLineEdit,*repetir=new QLineEdit;clave->setObjectName("claveCliente");repetir->setObjectName("confirmacionCliente");for(auto *e:{clave,repetir}){agregarVisibilidad(e);e->setMaxLength(15);}
    /* Dos secciones como en el editor de administradores y en Editar mi cuenta. */
    auto *personales=formularioSeccion(l,11,"Datos personales","Nombre, apellidos, correo y fecha de nacimiento.");personales->addRow("Nombre(s)",n);personales->addRow("Apellido paterno",p);personales->addRow("Apellido materno",m);personales->addRow("Correo electrónico",correo);personales->addRow("Fecha de nacimiento",fecha);
    QVBoxLayout *cajaClave=nullptr;auto *claves=formularioSeccion(l,12,"Contraseña (opcional)","Déjala vacía para conservar la actual.",&cajaClave);claves->addRow("Nueva contraseña",clave);claves->addRow("Confirmar contraseña",repetir);cajaClave->addWidget(texto("8–15 caracteres, con mayúscula, minúscula, número y carácter especial.","caption"));l->addStretch();
    auto *error=mensajeDialogo(partes,"errorEditorCliente");auto *cancelar=boton("Cancelar",partes.acciones),*guardar=boton("Guardar cambios",partes.acciones,"guardarCliente");usarRol(guardar,"principal");
    QObject::connect(cancelar,&QPushButton::clicked,&d,&QDialog::reject);
    QObject::connect(guardar,&QPushButton::clicked,&d,[&]{DatosRegistro datos{n->text(),p->text(),m->text(),correo->text(),clave->text(),repetir->text(),fecha->date()};QString fallo=Validaciones::perfil(datos);if(fallo.isEmpty() && (!datos.clave.isEmpty() || !datos.confirmacion.isEmpty())){fallo=Validaciones::clave(datos.clave);if(fallo.isEmpty() && datos.clave!=datos.confirmacion)fallo="Las contraseñas no coinciden.";}if(!fallo.isEmpty()){error->setText(fallo);return;}
        if(conFolio(&d,"Guardar cambios en "+c.completo(),[s,c,datos](ServicioClientes &servicio,const QString &folio){return servicio.editarPerfil(s,folio,c.id,c.revision,datos);}))d.accept();});
    return d.exec()==QDialog::Accepted;
}
bool editarSimulacion(QWidget *padre,const Sesion &s,int cliente,const SimulacionAdministrada &sim){
    DialogoGuardado d(padre);d.setObjectName("editorSimulacionCliente");auto *l=contenidoDialogo(d,"Editar simulación");auto *f=new QFormLayout;f->setRowWrapPolicy(QFormLayout::WrapAllRows);l->addLayout(f);const auto &anterior=sim.detalle;
    auto *n=new QLineEdit(anterior.nombre),*m=new QLineEdit(MotorPrestamo::decimal(anterior.monto)),*t=new QLineEdit(QString::number(anterior.tasaDiezmilesimas/10000.0,'f',anterior.tasaDiezmilesimas%100?4:2)),*p=new QLineEdit(QString::number(anterior.meses));
    n->setObjectName("nombreSimCliente");m->setObjectName("montoSimCliente");t->setObjectName("tasaSimCliente");p->setObjectName("plazoSimCliente");n->setMaxLength(50);n->setValidator(new QRegularExpressionValidator(QRegularExpression("[\\p{L}\\p{M}0-9 _]*"),n));m->setMaxLength(11);t->setMaxLength(8);p->setMaxLength(3);
    f->addRow("Nombre",n);f->addRow("Monto MXN",m);f->addRow("Tasa nominal anual %",t);f->addRow("Plazo en meses",p);l->addWidget(texto("Monto: 1.00–10,000,000.00 · Tasa: 0.00–200.00 % · Plazo: 1–480 meses. Usa punto decimal, sin separadores de miles. Al guardar se recalculan todas las cuotas.","caption"));
    auto *error=texto("","errorSimCliente");l->addWidget(error);auto *acciones=filaAcciones(l);auto *cancelar=boton("Cancelar",acciones),*guardar=boton("Guardar cambios",acciones,"guardarSimCliente");usarRol(guardar,"principal");
    QObject::connect(cancelar,&QPushButton::clicked,&d,&QDialog::reject);QObject::connect(guardar,&QPushButton::clicked,&d,[&]{auto calculo=MotorPrestamo::calcular(EntradaPrestamo{n->text(),m->text(),t->text(),p->text()});if(!calculo.valido()){error->setText(calculo.error);return;}
        const auto condiciones=calculo.condiciones;const QString resumen=QString("Guardar %1\nMonto: $%2 MXN · %3 meses\nIntereses: $%4 · Total: $%5").arg(condiciones.nombre,MotorPrestamo::dinero(condiciones.monto)).arg(condiciones.meses).arg(MotorPrestamo::dinero(calculo.intereses),MotorPrestamo::dinero(calculo.total));
        if(conFolio(&d,resumen,[s,cliente,sim,condiciones](ServicioClientes &servicio,const QString &folio){return servicio.editarSimulacion(s,folio,cliente,sim.detalle.id,sim.revision,condiciones);}))d.accept();});return d.exec()==QDialog::Accepted;
}
}
GestionClientes::GestionClientes(const Sesion &s,QWidget *padre):QWidget(padre),sesion(s){
    auto *l=new QVBoxLayout(this);l->setContentsMargins(0,0,0,0);l->setSpacing(16);auto *barra=new QHBoxLayout;buscar=new QLineEdit;buscar->setObjectName("buscarClientes");buscar->setPlaceholderText("Buscar cliente por nombre o correo…");buscar->setClearButtonEnabled(true);barra->addWidget(buscar,1);actualizar=boton("Actualizar",barra,"actualizarClientes");usarIconoActualizar(actualizar);l->addLayout(barra);
    filtros=new FiltrosClientes;l->addWidget(filtros);contador=texto("","contadorClientes");estado=texto("","estadoClientes");l->addWidget(contador);l->addWidget(estado);rejilla=new QGridLayout;rejilla->setSpacing(16);l->addLayout(rejilla);l->addStretch();
    connect(actualizar,&QPushButton::clicked,this,&GestionClientes::recargar);connect(buscar,&QLineEdit::textChanged,this,[this]{filtrar();});for(auto *c:{filtros->estado,filtros->orden,filtros->simulaciones})connect(c,&QComboBox::currentIndexChanged,this,[this]{filtrar();});
    connect(filtros->limpiar,&QPushButton::clicked,this,[this]{buscar->clear();for(auto *c:{filtros->estado,filtros->orden,filtros->simulaciones})c->setCurrentIndex(0);});QTimer::singleShot(0,this,&GestionClientes::recargar);
}
void GestionClientes::recargar(){
    if(!isEnabled())return;estado->show();estado->setText("Consultando clientes…");const auto identidad=sesion;
    ejecutar(this,[identidad](ServicioClientes &s){return s.listar(identidad);},[this](ResultadoClientes r){registros=r.clientes;errorConsulta=r.error;mostrar();});
}
void GestionClientes::mostrar(){
    for(auto *t:tarjetas){rejilla->removeWidget(t);t->deleteLater();}tarjetas.clear();
    for(const auto &c:registros){auto *f=new QFrame(this);f->setObjectName("card");f->setProperty("clienteId",c.id);auto *l=new QVBoxLayout(f);l->setContentsMargins(20,20,20,20);l->setSpacing(12);auto *cabecera=new QHBoxLayout;auto *avatar=new AvatarCliente;avatar->setFixedSize(56,56);avatar->setFoto(QPixmap(c.foto));cabecera->addWidget(avatar);cabecera->addStretch();cabecera->addWidget(texto(c.estado().toUpper(),"badge"),0,Qt::AlignTop);l->addLayout(cabecera);
        l->addWidget(texto(c.completo(),"section"));l->addWidget(texto(c.correo,"muted"));l->addWidget(texto("Nacimiento: "+c.nacimiento.toString("dd/MM/yyyy"),"caption"));l->addWidget(texto("Último acceso: "+acceso(c)+" · "+cantidadSimulaciones(c.simulaciones),"caption"));auto *ver=boton("Ver información →",l,"verCliente");l->setAlignment(ver,Qt::AlignRight);ver->setProperty("clienteId",c.id);connect(ver,&QPushButton::clicked,this,[this,id=c.id]{abrirFicha(id);});tarjetas.append(f);
    }filtrar();
}
void GestionClientes::filtrar(){
    QList<int> indices;for(int i=0;i<registros.size();++i){const auto &c=registros[i];rejilla->removeWidget(tarjetas[i]);bool ok=normalizar(c.completo()+" "+c.correo).contains(normalizar(buscar->text())) && (filtros->estado->currentIndex()==0 || filtros->estado->currentText()==c.estado()) && (filtros->simulaciones->currentIndex()==0 || (filtros->simulaciones->currentIndex()==1?c.simulaciones>0:c.simulaciones==0));tarjetas[i]->setVisible(ok);if(ok)indices.append(i);}
    std::sort(indices.begin(),indices.end(),[&](int x,int y){const auto &a=registros[x],&b=registros[y];int orden=filtros->orden->currentIndex();if(orden==2 || orden==3){if(a.ultimo.isValid()!=b.ultimo.isValid())return a.ultimo.isValid();if(a.ultimo!=b.ultimo)return orden==2?a.ultimo>b.ultimo:a.ultimo<b.ultimo;}if((orden==4 || orden==5) && a.simulaciones!=b.simulaciones)return orden==4?a.simulaciones>b.simulaciones:a.simulaciones<b.simulaciones;auto na=normalizar(a.completo()),nb=normalizar(b.completo());if(na!=nb)return orden==1?na>nb:na<nb;return a.id<b.id;});
    const int columnas=width()<760?1:width()<1180?2:3;for(int i=0;i<indices.size();++i)rejilla->addWidget(tarjetas[indices[i]],i/columnas,i%columnas);for(int c=0;c<3;++c)rejilla->setColumnStretch(c,c<columnas?1:0);
    contador->setText(QString("Mostrando %1 de %2 clientes").arg(indices.size()).arg(registros.size()));estado->setText(!errorConsulta.isEmpty()?errorConsulta:indices.isEmpty()?"No hay clientes que coincidan con estos filtros.":"");estado->setVisible(!estado->text().isEmpty());
}
void GestionClientes::resizeEvent(QResizeEvent *e){QWidget::resizeEvent(e);filtrar();}
void GestionClientes::abrirFicha(int id){
    const auto identidad=sesion;ResultadoClientes datos;
    if(!conFolio(this,"Consultar información del cliente",[identidad,id](ServicioClientes &s,const QString &folio){return s.consultar(identidad,folio,id);},&datos))return;
    const auto cliente=datos.ficha;DialogoGuardado d(this);d.setObjectName("fichaCliente");auto partes=armarDialogoPersona(d,"Ficha del cliente",820,800);auto *l=partes.contenido;
    encabezadoPersona(l,avatarPersona(cliente.foto,80),cliente.estado().toUpper(),cliente.completo(),cliente.correo);
    if(cliente.suspendidoEn.isValid())l->addWidget(avisoPersona("CUENTA DESHABILITADA","Desde el "+cliente.suspendidoEn.toString("dd/MM/yyyy HH:mm")+" · Motivo: "+cliente.motivo));
    tituloSeccion(l,"Datos personales");auto *personales=rejillaDatos(l);agregarDato(personales,10,"Correo electrónico",cliente.correo,true);agregarDato(personales,11,"Nombre(s)",cliente.nombre);agregarDato(personales,9,"Fecha de nacimiento",fechaLarga(cliente.nacimiento));agregarDato(personales,14,"Apellido paterno",cliente.paterno);agregarDato(personales,14,"Apellido materno",cliente.materno);
    tituloSeccion(l,"Actividad");auto *actividad=rejillaDatos(l);agregarDato(actividad,13,"Último acceso",acceso(cliente));agregarDato(actividad,3,"Simulaciones guardadas",QString::number(datos.simulaciones.size()));
    /* Barra fija: Deshabilitar (peligro) a la izquierda, separado de Cerrar y Editar a la derecha. */
    auto *suspender=new QPushButton("Deshabilitar cuenta");suspender->setObjectName("deshabilitarCliente");suspender->setAutoDefault(false);partes.acciones->insertWidget(0,suspender);
    auto *cerrar=boton("Cerrar ficha",partes.acciones),*editar=boton("Editar datos",partes.acciones,"editarCliente");usarRol(editar,"principal");suspender->setEnabled(!cliente.suspendidoEn.isValid());usarRol(suspender,"peligro");bool cambio=false;
    connect(editar,&QPushButton::clicked,&d,[&]{if(editarCliente(&d,identidad,cliente)){cambio=true;d.accept();}});
    connect(suspender,&QPushButton::clicked,&d,[&]{DialogoGuardado motivo(&d);motivo.setWindowTitle("Deshabilitar cuenta");auto *ml=new QVBoxLayout(&motivo);ml->addWidget(texto("Selecciona el motivo para "+cliente.completo(),"section"));auto *opcion=new SelectorDesplegable;opcion->addItems({"Inactividad","Uso inapropiado"});ml->addWidget(opcion);auto *fila=filaAcciones(ml);auto *cancelar=boton("Cancelar",fila),*confirmar=boton("Continuar",fila);usarRol(confirmar,"peligro");connect(cancelar,&QPushButton::clicked,&motivo,&QDialog::reject);connect(confirmar,&QPushButton::clicked,&motivo,&QDialog::accept);if(motivo.exec()!=QDialog::Accepted)return;const auto razon=opcion->currentText();
        if(conFolio(&d,"Deshabilitar a "+cliente.completo()+"\nMotivo: "+razon,[identidad,id,razon](ServicioClientes &s,const QString &f){return s.deshabilitar(identidad,f,id,razon);})){cambio=true;d.accept();}});
    tituloSeccion(l,cantidadSimulaciones(datos.simulaciones.size())+(datos.simulaciones.size()==1?" guardada":" guardadas"),"Condiciones guardadas por el cliente.");
    for(const auto &sim:datos.simulaciones){const auto &s=sim.detalle;QVBoxLayout *c=nullptr;l->addWidget(crearSeccion(8,s.nombre,QString("Monto: $%1 MXN · Tasa anual: %2 % · %3 meses").arg(MotorPrestamo::dinero(s.monto)).arg(s.tasaDiezmilesimas/10000.0,0,'f',s.tasaDiezmilesimas%100?4:2).arg(s.meses),&c));c->addWidget(texto("Intereses: $"+MotorPrestamo::dinero(s.intereses)+" · Total: $"+MotorPrestamo::dinero(s.total),"caption"));auto *fila=filaAcciones(c);auto *editar=boton("Editar condiciones",fila,"editarSimCliente"),*eliminar=boton("Eliminar simulación",fila,"eliminarSimCliente");usarRol(eliminar,"peligro");for(auto *b:{editar,eliminar})b->setProperty("simulacionId",s.id);
        connect(editar,&QPushButton::clicked,&d,[&,sim]{if(editarSimulacion(&d,identidad,id,sim)){cambio=true;d.accept();}});
        connect(eliminar,&QPushButton::clicked,&d,[&,sim]{if(conFolio(&d,"Eliminar la simulación «"+sim.detalle.nombre+"» de "+cliente.completo()+". Dejará de estar disponible; sus cuotas se conservarán.",[identidad,id,sim](ServicioClientes &s,const QString &f){return s.eliminarSimulacion(identidad,f,id,sim.detalle.id,sim.revision);})){cambio=true;d.accept();}});
    }
    if(datos.simulaciones.isEmpty())l->addWidget(texto("Este cliente no tiene simulaciones guardadas.","muted"));l->addStretch();connect(cerrar,&QPushButton::clicked,&d,&QDialog::reject);d.exec();if(cambio){recargar();}
}
