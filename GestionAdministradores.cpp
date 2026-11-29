#include "Presentacion.h"
#include "GestionAdministradores.h"
#include "TareaAcceso.h"
#include "FondoAcceso.h"
#include "FotoPerfil.h"
#include "CampoContrasena.h"
#include "CampoNacimiento.h"
#include <QInputDialog>
#include <QFormLayout>
#include <QGridLayout>
#include <QTimer>
#include <QRegularExpressionValidator>
#include <QResizeEvent>
#include <QApplication>

namespace {
QLabel *texto(const QString &s,const char *tipo=""){auto *l=new QLabel(s);l->setTextFormat(Qt::PlainText);l->setWordWrap(true);l->setObjectName(tipo);return l;}
QPushButton *boton(const QString &s,QBoxLayout *l,const char *nombre=""){auto *b=new QPushButton(s);b->setObjectName(nombre);b->setAutoDefault(false);l->addWidget(b);return b;}
QString normalizar(const QString &s){QString r;for(auto c:s.normalized(QString::NormalizationForm_D).toCaseFolded())if(c.category()!=QChar::Mark_NonSpacing && c.category()!=QChar::Mark_SpacingCombining)r+=c;return r.trimmed();}
using Trabajo=std::function<ResultadoAdministradores(ServicioAdministradores &)>;
void ejecutar(QWidget *w,Trabajo operacion,std::function<void(ResultadoAdministradores)> fin){
    w->setEnabled(false);auto *t=new QFutureWatcher<ResultadoAdministradores>(w);
    QObject::connect(t,&QFutureWatcher<ResultadoAdministradores>::finished,w,[=]{auto r=t->result();t->deleteLater();w->setEnabled(true);fin(r);});
    t->setFuture(QtConcurrent::run([operacion]{ConexionBD c;QString error;if(!c.abrir(error)){ResultadoAdministradores r;r.error=error;return r;}ServicioAdministradores servicio(c.base());return operacion(servicio);}));
}
bool autorizar(QWidget *padre,const QString &titulo,std::function<ResultadoAdministradores(ServicioAdministradores &,const QString &)> operacion,ResultadoAdministradores *salida=nullptr,bool tercero=false){
    DialogoGuardado d(padre);d.setObjectName("autorizacionAdmin");d.setWindowTitle("Confirmación administrativa");d.setMinimumWidth(440);auto *l=new QVBoxLayout(&d);l->addWidget(texto(titulo,"section"));l->addWidget(texto(tercero?"Otro administrador vigente debe introducir su folio para autorizar que veas el tuyo.":"Introduce el folio del administrador de tu sesión para confirmar.","muted"));
    auto *campo=new QLineEdit;campo->setObjectName("folioGestionAdmin");campo->setMaxLength(13);agregarVisibilidad(campo);l->addWidget(campo);auto *error=texto("","errorAutorizacionAdmin");l->addWidget(error);auto *fila=new QHBoxLayout;l->addLayout(fila);auto *cancelar=boton("Cancelar",fila),*aceptar=boton("Confirmar",fila);cancelar->setDefault(false);
    confirmarConEnter(campo,aceptar);QObject::connect(cancelar,&QPushButton::clicked,&d,&QDialog::reject);QObject::connect(aceptar,&QPushButton::clicked,&d,[&]{const auto codigo=campo->text().trimmed().toUpper();if(codigo.isEmpty()){error->setText("Ingresa el folio para continuar.");return;}error->setText("Verificando y procesando…");ejecutar(&d,[codigo,operacion](ServicioAdministradores &s){return operacion(s,codigo);},[&](ResultadoAdministradores r){if(!r.correcto()){error->setText(r.error);return;}if(salida)*salida=r;d.accept();});});return d.exec()==QDialog::Accepted;
}
void mostrarFolio(QWidget *padre,const QString &folio,bool alta){
    QDialog d(padre);d.setObjectName("entregaFolio");d.setWindowTitle(alta?"Administrador creado":"Tu folio administrativo");auto *l=new QVBoxLayout(&d);l->addWidget(texto(alta?"La cuenta se guardó correctamente.":"Revelación autorizada.","section"));auto *valor=new QLineEdit(folio);valor->setObjectName("folioEntregado");valor->setReadOnly(true);l->addWidget(valor);l->addWidget(texto(alta?"Entrega este folio al titular junto con el correo y la contraseña que estableciste. Puede seleccionarse y copiarse; no aparecerá en el directorio.":"Este es únicamente el folio de tu cuenta. Consérvalo en un lugar privado.","muted"));QObject::connect(boton("Cerrar",l),&QPushButton::clicked,&d,&QDialog::accept);d.exec();
}
QVBoxLayout *contenido(DialogoGuardado &d,const QString &titulo){d.setWindowTitle(titulo);d.resize(620,700);d.setMinimumSize(460,440);auto *l=new QVBoxLayout(&d);auto *sc=new QScrollArea;sc->setWidgetResizable(true);auto *f=new FondoAcceso;sc->setWidget(f);l->addWidget(sc);auto *c=new QVBoxLayout(f);c->setContentsMargins(20,20,20,20);c->setSpacing(14);c->addWidget(texto(titulo,"title"));return c;}
bool editar(QWidget *padre,const Sesion &sesion,const AdministradorGestion &a,ResultadoAdministradores &salida){
    const bool alta=a.id==0;DialogoGuardado d(padre);d.setObjectName("editorAdmin");auto *l=contenido(d,alta?"Nuevo administrador":"Editar administrador");auto *f=new QFormLayout;f->setRowWrapPolicy(QFormLayout::WrapAllRows);f->setSpacing(10);l->addLayout(f);
    auto *n=new QLineEdit(a.nombre),*p=new QLineEdit(a.paterno),*m=new QLineEdit(a.materno),*c=new QLineEdit(a.correo);n->setObjectName("nombreAdmin");p->setObjectName("paternoAdmin");m->setObjectName("maternoAdmin");c->setObjectName("correoAdmin");for(auto *e:{n,p,m}){e->setMaxLength(40);e->setValidator(new QRegularExpressionValidator(QRegularExpression("[\\p{L}\\p{M} ]*"),e));}c->setMaxLength(254);
    auto *fecha=crearCampoNacimiento();fecha->setObjectName("nacimientoAdmin");if(a.nacimiento.isValid())fecha->setDate(a.nacimiento);auto *clave=new QLineEdit,*repetir=new QLineEdit;clave->setObjectName("claveAdmin");repetir->setObjectName("confirmacionAdmin");for(auto *e:{clave,repetir}){agregarVisibilidad(e);e->setMaxLength(15);if(!alta)e->setPlaceholderText("Vacío conserva la contraseña actual");}
    f->addRow("Nombre(s)",n);f->addRow("Apellido paterno",p);f->addRow("Apellido materno",m);f->addRow("Correo",c);f->addRow("Fecha de nacimiento",fecha);f->addRow(alta?"Contraseña":"Nueva contraseña",clave);f->addRow("Confirmar contraseña",repetir);
    l->addWidget(texto(alta?"Mismos permisos que el resto del equipo. El folio se genera una sola vez al guardar. Nombres: mínimo tres letras normalizables a A–Z.":"El folio y la foto no se modifican desde este formulario.","caption"));l->addWidget(texto("Contraseña: 8–15 caracteres, con mayúscula, minúscula, número y carácter especial.","caption"));auto *error=texto("","errorEditorAdmin");l->addWidget(error);auto *fila=new QHBoxLayout;l->addLayout(fila);auto *cancelar=boton("Cancelar",fila),*guardar=boton("Guardar cambios",fila,"guardarAdmin");
    QObject::connect(cancelar,&QPushButton::clicked,&d,&QDialog::reject);QObject::connect(guardar,&QPushButton::clicked,&d,[&]{DatosRegistro datos{n->text(),p->text(),m->text(),c->text(),clave->text(),repetir->text(),fecha->date()};QString fallo=ServicioAdministradores::validarDatos(datos,alta);if(!fallo.isEmpty()){error->setText(fallo);return;}
        if(autorizar(&d,(alta?"Crear administrador: ":"Guardar cambios de ")+n->text().trimmed(),[sesion,a,datos,alta](ServicioAdministradores &s,const QString &folio){return alta?s.crear(sesion,folio,datos):s.editar(sesion,folio,a.id,a.revision,datos);},&salida))d.accept();});return d.exec()==QDialog::Accepted;
}
}
GestionAdministradores::GestionAdministradores(const Sesion &s,QWidget *padre):QWidget(padre),sesion(s){
    auto *l=new QVBoxLayout(this);l->setContentsMargins(0,0,0,0);l->setSpacing(16);l->addWidget(texto("Equipo de administración · Mismos permisos para todas las cuentas","muted"));auto *barra=new QHBoxLayout;l->addLayout(barra);buscar=new QLineEdit;buscar->setObjectName("buscarAdmins");buscar->setPlaceholderText("Buscar administrador por nombre o correo…");buscar->setClearButtonEnabled(true);barra->addWidget(buscar,1);actualizar=boton("Actualizar",barra,"actualizarAdmins");usarIconoActualizar(actualizar);agregar=boton("+ Agregar administrador",barra,"agregarAdmin");
    contador=texto("","contadorAdmins");estado=texto("","estadoAdmins");l->addWidget(contador);l->addWidget(estado);rejilla=new QGridLayout;rejilla->setSpacing(16);l->addLayout(rejilla);l->addStretch();
    connect(actualizar,&QPushButton::clicked,this,&GestionAdministradores::recargar);connect(agregar,&QPushButton::clicked,this,&GestionAdministradores::alta);connect(buscar,&QLineEdit::textChanged,this,[this]{filtrar();});QTimer::singleShot(0,this,&GestionAdministradores::recargar);
}
void GestionAdministradores::actualizarSesion(const AdministradorGestion &a){if(a.id!=sesion.usuarioId)return;sesion.nombre=a.nombre;sesion.paterno=a.paterno;sesion.materno=a.materno;sesion.correo=a.correo;sesion.nacimiento=a.nacimiento;sesion.fotoRuta=a.foto;emit perfilSesionActualizado(sesion);}
void GestionAdministradores::recargar(){if(!isEnabled())return;estado->setText("Consultando administradores…");auto identidad=sesion;ejecutar(this,[identidad](ServicioAdministradores &s){return s.listar(identidad);},[this](ResultadoAdministradores r){registros=r.registros;errorConsulta=r.error;agregar->setEnabled(r.correcto());for(const auto &a:registros)actualizarSesion(a);mostrar();});}
void GestionAdministradores::mostrar(){
    for(auto *t:tarjetas){rejilla->removeWidget(t);t->deleteLater();}tarjetas.clear();
    for(const auto &a:registros){auto *f=new QFrame(this);f->setObjectName("card");f->setProperty("adminId",a.id);auto *l=new QVBoxLayout(f);l->setContentsMargins(20,20,20,20);l->setSpacing(12);auto *fila=new QHBoxLayout;auto *avatar=new AvatarCliente;avatar->setFixedSize(56,56);avatar->setFoto(QPixmap(a.foto));fila->addWidget(avatar);fila->addStretch();fila->addWidget(texto(a.id==sesion.usuarioId?"TU SESIÓN":"ADMINISTRADOR","badge"));l->addLayout(fila);l->addWidget(texto(a.completo(),"section"));l->addWidget(texto(a.correo,"muted"));l->addWidget(texto("Consulta protegida por el folio de tu sesión.","caption"));auto *acciones=new QHBoxLayout;l->addLayout(acciones);auto *ver=boton("Ver información →",acciones,"verAdmin"),*quitar=boton("Eliminar",acciones,"eliminarAdmin");for(auto *b:{ver,quitar})b->setProperty("adminId",a.id);quitar->setEnabled(a.id!=sesion.usuarioId && registros.size()>1);
        connect(ver,&QPushButton::clicked,this,[this,id=a.id]{ficha(id);});connect(quitar,&QPushButton::clicked,this,[this,a]{eliminar(a.id,a.completo());});
        if(a.id==sesion.usuarioId){auto *revelar=boton("Revelar mi folio",l,"revelarMiFolio");revelar->setEnabled(registros.size()>1);revelar->setToolTip("Requiere la autorización de otro administrador vigente.");connect(revelar,&QPushButton::clicked,this,&GestionAdministradores::revelar);}tarjetas.append(f);
    }filtrar();
}
void GestionAdministradores::filtrar(){int visibles=0;int columnas=width()<760?1:2;for(int i=0;i<registros.size();++i){rejilla->removeWidget(tarjetas[i]);bool ok=normalizar(registros[i].completo()+" "+registros[i].correo).contains(normalizar(buscar->text()));tarjetas[i]->setVisible(ok);if(ok){rejilla->addWidget(tarjetas[i],visibles/columnas,visibles%columnas);++visibles;}}for(int i=0;i<2;++i)rejilla->setColumnStretch(i,i<columnas?1:0);contador->setText(QString("Mostrando %1 de %2 administradores").arg(visibles).arg(registros.size()));estado->setText(!errorConsulta.isEmpty()?errorConsulta:!visibles?"No hay administradores que coincidan con la búsqueda.":registros.size()==1?"Solo queda un administrador vigente. Conserva tu folio: revelarlo requiere otro administrador.":"");}
void GestionAdministradores::resizeEvent(QResizeEvent *e){QWidget::resizeEvent(e);filtrar();}
void GestionAdministradores::alta(){ResultadoAdministradores r;if(editar(this,sesion,{},r)){mostrarFolio(this,r.folioEntregado,true);recargar();}}
void GestionAdministradores::eliminar(int id,const QString &nombre){auto identidad=sesion;if(autorizar(this,"Eliminar a "+nombre+". Perderá el acceso administrativo; su actividad se conservará.",[identidad,id](ServicioAdministradores &s,const QString &folio){return s.eliminar(identidad,folio,id);}))recargar();}
void GestionAdministradores::revelar(){auto identidad=sesion;ResultadoAdministradores r;if(autorizar(this,"Revelar únicamente mi folio",[identidad](ServicioAdministradores &s,const QString &folio){return s.revelarPropio(identidad,folio);},&r,true))mostrarFolio(this,r.folioEntregado,false);}
void GestionAdministradores::ficha(int id){
    auto identidad=sesion;ResultadoAdministradores r;if(!autorizar(this,"Consultar información del administrador",[identidad,id](ServicioAdministradores &s,const QString &folio){return s.consultar(identidad,folio,id);},&r))return;auto a=r.ficha;actualizarSesion(a);
    DialogoGuardado d(this);d.setObjectName("fichaAdmin");auto *l=contenido(d,"Información del administrador");auto *fila=new QHBoxLayout;l->addLayout(fila);auto *avatar=new AvatarCliente;avatar->setFixedSize(64,64);QPixmap foto(a.foto);avatar->setFoto(foto);
    if(id==sesion.usuarioId){auto *camara=botonFoto();camara->setObjectName("fotoAdminPropia");fila->addWidget(avatarEditable(avatar,camara));connect(camara,&QPushButton::clicked,&d,[&]{if(editarFoto(&d,foto,[]{return true;},&sesion,[&]{bool ok=false;const QString f=QInputDialog::getText(QApplication::activeModalWidget(),"Autorizar foto","Ingresa el folio de tu sesión",QLineEdit::Password,{},&ok);return ok?f.trimmed():QString();})){avatar->setFoto(foto);emit perfilSesionActualizado(sesion);}});}else fila->addWidget(avatar);
    fila->addWidget(texto(a.completo(),"section"),1);auto *form=new QFormLayout;form->setRowWrapPolicy(QFormLayout::WrapAllRows);form->setSpacing(12);l->addLayout(form);form->addRow("Nombre(s)",texto(a.nombre));form->addRow("Apellido paterno",texto(a.paterno));form->addRow("Apellido materno",texto(a.materno));form->addRow("Correo",texto(a.correo));form->addRow("Nacimiento",texto(a.nacimiento.toString("dd/MM/yyyy")));form->addRow("Contraseña",texto("Protegida · No se muestra"));form->addRow("Folio",texto("Reservado · No se muestra en la ficha"));
    connect(boton("Editar datos",l,"editarAdmin"),&QPushButton::clicked,&d,[&]{ResultadoAdministradores cambio;if(editar(&d,sesion,a,cambio)){actualizarSesion(cambio.ficha);d.accept();}});connect(boton("Cerrar ficha",l),&QPushButton::clicked,&d,&QDialog::reject);d.exec();recargar();
}
