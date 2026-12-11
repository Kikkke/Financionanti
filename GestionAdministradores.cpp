#include "Presentacion.h"
#include "ComponentesVisuales.h"
#include "GestionAdministradores.h"
#include "TareaAcceso.h"
#include "FondoAcceso.h"
#include "FotoPerfil.h"
#include "FichaPersona.h"
#include "DialogoConfirmacion.h"
#include "ConfirmarCorreo.h"
#include "CampoContrasena.h"
#include "CampoNacimiento.h"
#include <QFormLayout>
#include <QGridLayout>
#include <QTimer>
#include <QFontMetrics>
#include <QRegularExpressionValidator>
#include <QResizeEvent>
#include <algorithm>

namespace {
QLabel *texto(const QString &s,const char *tipo=""){auto *l=new QLabel(s);l->setTextFormat(Qt::PlainText);l->setWordWrap(qstrcmp(tipo,"badge")!=0);l->setObjectName(tipo);if(qstrcmp(tipo,"badge")==0)l->setProperty("tono",tonoParaEstado(s));return l;}
QPushButton *boton(const QString &s,QBoxLayout *l,const char *nombre=""){auto *b=new QPushButton(s);b->setObjectName(nombre);b->setAutoDefault(false);l->addWidget(b);return b;}
QString normalizar(const QString &s){QString r;for(auto c:s.normalized(QString::NormalizationForm_D).toCaseFolded())if(c.category()!=QChar::Mark_NonSpacing && c.category()!=QChar::Mark_SpacingCombining)r+=c;return r.trimmed();}
using Trabajo=std::function<ResultadoAdministradores(ServicioAdministradores &)>;
void ejecutar(QWidget *w,Trabajo operacion,std::function<void(ResultadoAdministradores)> fin){
    w->setEnabled(false);auto *t=new QFutureWatcher<ResultadoAdministradores>(w);
    QObject::connect(t,&QFutureWatcher<ResultadoAdministradores>::finished,w,[=]{auto r=t->result();t->deleteLater();w->setEnabled(true);fin(r);});
    t->setFuture(QtConcurrent::run([operacion]{ConexionBD c;QString error;if(!c.abrir(error)){ResultadoAdministradores r;r.error=error;return r;}const auto correos=crearServicioCorreo();ServicioAdministradores servicio(c.base(),correos.get());return operacion(servicio);}));
}
// Lo que afecta a otra cuenta muestra qué hará y pide el folio en el mismo diálogo compacto.
bool autorizar(QWidget *padre,const Confirmacion &c,std::function<ResultadoAdministradores(ServicioAdministradores &,const QString &)> operacion,ResultadoAdministradores *salida=nullptr){
    DialogoGuardado d(padre);d.setObjectName("autorizacionAdmin");auto partes=armarConfirmacion(d,"Confirmación administrativa",c.icono,c.titulo,c.explicacion);if(!c.resumen.isEmpty())resumenConfirmacion(partes.contenido,c.resumen);
    auto *campo=campoFolio(partes.contenido,"folioGestionAdmin");auto *error=mensajeDialogo(partes,"errorAutorizacionAdmin");auto *aceptar=botonesConfirmacion(d,partes,"Confirmar",c.rol);
    confirmarConEnter(campo,aceptar);QObject::connect(aceptar,&QPushButton::clicked,&d,[&]{const auto codigo=campo->text().trimmed().toUpper();if(codigo.isEmpty()){error->setText("Ingresa el folio para continuar.");sacudir(campo);return;}error->setText("Verificando y procesando…");ejecutar(&d,[codigo,operacion](ServicioAdministradores &s){return operacion(s,codigo);},[&](ResultadoAdministradores r){if(!r.correcto()){error->setText(r.error);sacudir(campo);return;}if(salida)*salida=r;d.accept();});});ajustarConfirmacion(d);return d.exec()==QDialog::Accepted;
}
// Entrega del folio: grande, seleccionable y con la indicación de guardarlo en privado.
void mostrarFolio(QWidget *padre,const QString &folio,bool alta){
    DialogoGuardado d(padre);d.setObjectName("entregaFolio");auto partes=armarConfirmacion(d,alta?"Administrador creado":"Tu folio administrativo",15,alta?"La cuenta se guardó correctamente":"Este es tu folio",alta?"Entrega este folio al titular junto con el correo y la contraseña que estableciste.":"Es únicamente el folio de tu cuenta. Consérvalo en un lugar privado.");
    auto *valor=new QLineEdit(folio);valor->setObjectName("folioEntregado");valor->setReadOnly(true);valor->setAlignment(Qt::AlignCenter);partes.contenido->addWidget(valor);partes.contenido->addWidget(texto(alta?"Puede seleccionarse y copiarse. No aparecerá en el directorio de administradores.":"Puede seleccionarse y copiarse. No lo compartas con nadie.","caption"));
    auto *cerrar=boton("Cerrar",partes.acciones);usarRol(cerrar,"principal");QObject::connect(cerrar,&QPushButton::clicked,&d,&QDialog::accept);ajustarConfirmacion(d);d.exec();
}
bool editar(QWidget *padre,const Sesion &sesion,const AdministradorGestion &a,ResultadoAdministradores &salida){
    const bool alta=a.id==0,propio=a.id==sesion.usuarioId;DialogoGuardado d(padre);d.setObjectName("editorAdmin");auto partes=armarDialogoPersona(d,alta?"Nuevo administrador":propio?"Editar mi cuenta":"Editar administrador",640,780);auto *l=partes.contenido;
    if(alta)l->addWidget(texto("Mismos permisos que el resto del equipo. El folio se genera una sola vez al guardar. Nombres: mínimo tres letras normalizables a A–Z.","muted"));
    else encabezadoPersona(l,avatarPersona(a.foto,56,a.nombre,a.paterno),"EDITANDO",a.completo(),"El folio y la foto no se modifican desde este formulario.");
    auto *n=new QLineEdit(a.nombre),*p=new QLineEdit(a.paterno),*m=new QLineEdit(a.materno),*c=new QLineEdit(a.correo);n->setObjectName("nombreAdmin");p->setObjectName("paternoAdmin");m->setObjectName("maternoAdmin");c->setObjectName("correoAdmin");for(auto *e:{n,p,m}){e->setMaxLength(40);e->setValidator(new QRegularExpressionValidator(QRegularExpression("[\\p{L}\\p{M} ]*"),e));}c->setMaxLength(254);
    auto *fecha=crearCampoNacimiento();fecha->setObjectName("nacimientoAdmin");if(a.nacimiento.isValid())fecha->setDate(a.nacimiento);auto *clave=new QLineEdit,*repetir=new QLineEdit;clave->setObjectName("claveAdmin");repetir->setObjectName("confirmacionAdmin");
    auto *actual=propio?new QLineEdit:nullptr;if(actual){actual->setObjectName("claveActualAdmin");agregarVisibilidad(actual);actual->setMaxLength(15);actual->setPlaceholderText("Para cambiar el correo o la contraseña");}
    for(auto *e:{clave,repetir}){agregarVisibilidad(e);e->setMaxLength(15);}
    /* Dos secciones: datos personales y contraseña; el aviso de "vacía la conserva" aparece una sola vez. */
    auto *datos=formularioSeccion(l,11,"Datos personales",alta?"Nombre, apellidos, correo y fecha de nacimiento.":propio?"Si cambias el correo, escribe abajo tu contraseña actual; te enviaremos un código al nuevo.":"Si cambias el correo, se enviará un código al nuevo para confirmarlo.");datos->addRow("Nombre(s)",n);datos->addRow("Apellido paterno",p);datos->addRow("Apellido materno",m);datos->addRow("Correo electrónico",c);datos->addRow("Fecha de nacimiento",fecha);
    QVBoxLayout *cajaClave=nullptr;auto *claves=formularioSeccion(l,12,alta?"Contraseña":"Contraseña (opcional)",alta?"Obligatoria para la cuenta nueva.":propio?"Escribe la actual para cambiar el correo o la contraseña.":"Déjala vacía para conservar la actual.",&cajaClave);if(actual)claves->addRow("Contraseña actual",actual);claves->addRow(alta?"Contraseña":"Nueva contraseña",clave);claves->addRow("Confirmar contraseña",repetir);
    cajaClave->addWidget(texto("8–15 caracteres, con mayúscula, minúscula, número y carácter especial.","caption"));l->addStretch();
    auto *error=mensajeDialogo(partes,"errorEditorAdmin");auto *cancelar=boton("Cancelar",partes.acciones),*guardar=boton("Guardar cambios",partes.acciones,"guardarAdmin");usarRol(guardar,"principal");if(propio)ocupableAlPulsar(guardar);
    QObject::connect(cancelar,&QPushButton::clicked,&d,&QDialog::reject);QObject::connect(guardar,&QPushButton::clicked,&d,[&]{DatosRegistro datos{n->text(),p->text(),m->text(),c->text(),clave->text(),repetir->text(),fecha->date()};QString fallo=ServicioAdministradores::validarDatos(datos,alta);if(!fallo.isEmpty()){error->setText(fallo);return;}
        auto confirmar=[&,datos](const CodigoCorreo &codigo){
        // Los datos propios se guardan sin folio.
        if(propio){const QString claveActual=actual->text();error->setText("Guardando cambios…");ejecutar(&d,[sesion,a,datos,codigo,claveActual](ServicioAdministradores &s){return s.editar(sesion,{},a.id,a.revision,datos,codigo,claveActual);},[&](ResultadoAdministradores r){if(!r.correcto()){error->setText(r.error);return;}salida=r;d.accept();});return;}
        if(autorizar(&d,Confirmacion{alta?"Crear administrador":"Guardar cambios del administrador",alta?"Se creará la cuenta y se generará su folio administrativo.":"Los datos se actualizarán al confirmar.",FilasResumen{{"Administrador",(n->text().simplified()+" "+p->text().simplified()+" "+m->text().simplified()).simplified()},{"Correo electrónico",c->text().trimmed()}},alta?11:18},[sesion,a,datos,alta,codigo](ServicioAdministradores &s,const QString &folio){return alta?s.crear(sesion,folio,datos):s.editar(sesion,folio,a.id,a.revision,datos,codigo);},&salida))d.accept();};
        if(alta)confirmar({});else confirmarCorreoNuevo(&d,error,sesion,a.id,a.correo,datos.correo,propio?actual->text():QString(),confirmar);});return d.exec()==QDialog::Accepted;
}
}
GestionAdministradores::GestionAdministradores(const Sesion &s,QWidget *padre):QWidget(padre),sesion(s){
    auto *l=new QVBoxLayout(this);l->setContentsMargins(0,0,0,0);l->setSpacing(16);
    /* Encabezado propio (el panel no dibuja otro aquí) para que la acción principal quede junto al título. */
    auto *principal=encabezadoPagina(l,"ADMINISTRADORES","Administradores","Equipo de administración · Mismos permisos para todas las cuentas.",12);
    agregar=boton("+ Agregar administrador",principal,"agregarAdmin");usarRol(agregar,"principal");agregar->setFixedHeight(64); /* misma altura que el recuadro del icono */agregar->setCursor(Qt::PointingHandCursor);
    auto *barra=new QHBoxLayout;l->addLayout(barra);buscar=new QLineEdit;buscar->setObjectName("buscarAdmins");buscar->setPlaceholderText("Buscar administrador por nombre o correo…");buscar->setClearButtonEnabled(true);barra->addWidget(buscar,1);actualizar=boton("Actualizar",barra,"actualizarAdmins");usarIconoActualizar(actualizar);
    contador=texto("","contadorAdmins");estado=texto("","estadoAdmins");l->addWidget(contador);l->addWidget(estado);vacio=new MensajeVacio(19);vacio->setObjectName("vacioAdmins");vacio->setMensaje("No hay administradores que coincidan con la búsqueda.","Prueba con otro nombre o correo.");vacio->hide();l->addWidget(vacio);
    /* Lista en filas, 25 por página. El rol se oculta en ventanas angostas; tu fila se reconoce por «Revelar mi folio». */
    lista=new ListaFilas({{"Administrador"},{"Rol",150,true},{"",310,false,Qt::AlignRight}});lista->hide();l->addWidget(lista);pie=paginacion(l,"Admins");pie.fila->hide();
    avisoFolio=texto("Agregar, editar o eliminar a otro administrador se confirma con tu folio.","caption");avisoFolio->hide();l->addWidget(avisoFolio);l->addStretch();
    connect(pie.anterior,&QPushButton::clicked,this,[this]{--pagina;pintar();desplazarHasta(contador);});connect(pie.siguiente,&QPushButton::clicked,this,[this]{++pagina;pintar();desplazarHasta(contador);});
    connect(actualizar,&QPushButton::clicked,this,&GestionAdministradores::recargar);connect(agregar,&QPushButton::clicked,this,&GestionAdministradores::alta);connect(buscar,&QLineEdit::textChanged,this,[this]{filtrar();});QTimer::singleShot(0,this,&GestionAdministradores::recargar);
}
void GestionAdministradores::actualizarSesion(const AdministradorGestion &a){if(a.id!=sesion.usuarioId)return;sesion.nombre=a.nombre;sesion.paterno=a.paterno;sesion.materno=a.materno;sesion.correo=a.correo;sesion.nacimiento=a.nacimiento;sesion.fotoRuta=a.foto;emit perfilSesionActualizado(sesion);}
void GestionAdministradores::recargar(){if(!isEnabled())return;estado->setText("Consultando administradores…");estado->setVisible(cargado);/* Primera carga: filas «fantasma» mientras responde la base de datos. */if(!cargado){vacio->hide();pie.fila->hide();lista->mostrarCarga();lista->show();}auto identidad=sesion;ejecutar(this,[identidad](ServicioAdministradores &s){return s.listar(identidad);},[this](ResultadoAdministradores r){registros=r.registros;errorConsulta=r.error;cargado=true;agregar->setEnabled(r.correcto());for(const auto &a:registros)actualizarSesion(a);mostrar();});}
void GestionAdministradores::mostrar(){ordenar();/* Recién creado: se abre la página donde quedó. */if(porResaltar){for(int k=0;k<orden.size();++k)if(registros[orden[k]].id==porResaltar){pagina=k/filasPorPagina;break;}}pintar();}
void GestionAdministradores::filtrar(){pagina=0;ordenar();pintar();}
// Coincidencias con la búsqueda, en el orden del servicio, con tu propia cuenta al inicio.
void GestionAdministradores::ordenar(){
    orden.clear();for(int i=0;i<registros.size();++i)if(normalizar(registros[i].completo()+" "+registros[i].correo).contains(normalizar(buscar->text())))orden.append(i);
    std::stable_sort(orden.begin(),orden.end(),[this](int x,int y){return (registros[x].id==sesion.usuarioId)>(registros[y].id==sesion.usuarioId);});
}
// Solo se construyen las filas de la página visible.
void GestionAdministradores::pintar(){
    lista->limpiar();const int primero=actualizarPaginacion(pie,pagina,orden.size(),filasPorPagina);
    for(int k=primero;k<qMin(primero+filasPorPagina,int(orden.size()));++k){const auto a=registros[orden[k]];const bool propio=a.id==sesion.usuarioId;
        auto *acciones=new QWidget;acciones->setObjectName("accionesFila");auto *h=new QHBoxLayout(acciones);h->setContentsMargins(0,0,0,0);h->setSpacing(Espacio::s);
        auto *ver=boton("Ver información →",h,"verAdmin");ver->setProperty("adminId",a.id);ver->setCursor(Qt::PointingHandCursor);connect(ver,&QPushButton::clicked,this,[this,id=a.id]{ficha(id);});
        // Segundo botón del mismo ancho en todas las filas («Revelar mi folio» o «Eliminar»): «Ver información» queda alineado.
        auto igualar=[](QPushButton *b){b->ensurePolished();b->setMinimumWidth(QFontMetrics(b->font()).horizontalAdvance(QStringLiteral("Revelar mi folio"))+40);};
        if(propio){auto *revelar=boton("Revelar mi folio",h,"revelarMiFolio");usarRol(revelar,"principal");igualar(revelar);revelar->setToolTip("Te enviaremos un código a tu correo para confirmar que eres tú.");ocupableAlPulsar(revelar);revelar->setCursor(Qt::PointingHandCursor);connect(revelar,&QPushButton::clicked,this,&GestionAdministradores::revelar);}
        else{auto *quitar=boton("Eliminar",h,"eliminarAdmin");usarRol(quitar,"peligro");igualar(quitar);quitar->setProperty("adminId",a.id);quitar->setCursor(Qt::PointingHandCursor);quitar->setEnabled(registros.size()>1);connect(quitar,&QPushButton::clicked,this,[this,a]{eliminar(a.id,a.completo());});}
        // «TU SESIÓN» mide lo mismo que «ADMINISTRADOR»: las pastillas quedan iguales en la columna Rol.
        auto *rol=texto(propio?"TU SESIÓN":"ADMINISTRADOR","badge");rol->setAlignment(Qt::AlignCenter);
        {auto *referencia=texto("ADMINISTRADOR","badge");referencia->ensurePolished();rol->setFixedWidth(referencia->sizeHint().width());delete referencia;}
        lista->agregarFila({celdaPersona(a.foto,a.nombre,a.paterno,a.completo(),a.correo),rol,acciones});
    }
    const bool conFilas=cargado && !orden.isEmpty();contador->setText(textoContador(primero,orden.size(),registros.size(),"administradores"));lista->setVisible(conFilas);avisoFolio->setVisible(conFilas);if(!cargado)return;
    vacio->setVisible(errorConsulta.isEmpty() && orden.isEmpty());estado->setText(errorConsulta);estado->setVisible(!estado->text().isEmpty());
    // Entrega B: el administrador recién creado se resalta (y se lleva a la vista) cuando ya está dibujado.
    if(porResaltar && cargado){const int id=porResaltar;porResaltar=0;QTimer::singleShot(0,this,[this,id]{for(auto *b:findChildren<QPushButton*>("verAdmin"))if(b->property("adminId").toInt()==id){if(auto *f=filaDeLista(b)){desplazarHasta(f);resaltar(f);}return;}});}
}
void GestionAdministradores::alta(){ResultadoAdministradores r;if(editar(this,sesion,{},r)){mostrarFolio(this,r.folioEntregado,true);porResaltar=r.ficha.id;recargar();}}
void GestionAdministradores::eliminar(int id,const QString &nombre){auto identidad=sesion;if(autorizar(this,Confirmacion{"Eliminar administrador","Perderá el acceso administrativo. Su actividad se conserva en el registro.",{{"Administrador",nombre}},17,"peligroLleno"},[identidad,id](ServicioAdministradores &s,const QString &folio){return s.eliminar(identidad,folio,id);})){
    // Entrega B: la fila se desvanece y se cierra antes de recargar la lista.
    QWidget *fila=nullptr;for(auto *b:findChildren<QPushButton*>("eliminarAdmin"))if(b->property("adminId").toInt()==id)fila=filaDeLista(b);
    avisoBreve(this,"Administrador eliminado.");salidaSuave(fila,[this]{recargar();});}}
// El folio propio se muestra después de escribir el código que llega al correo de la cuenta.
void GestionAdministradores::revelar(){
    const auto identidad=sesion;PeticionCodigo peticion;
    peticion.explicacion="Para ver tu folio, escribe el código de 6 dígitos que enviamos a:";
    peticion.reenviar=[identidad](ServicioAcceso &s){return s.iniciarRevelarFolio(identidad);};
    peticion.confirmar=[identidad](ServicioAcceso &s,int id,const QString &codigo){return s.comprobarRevelarFolio(identidad,id,codigo);};
    avisar({});
    ejecutarAcceso(this,peticion.reenviar,[=](ResultadoAcceso r) mutable{
        avisar(r.error);if(!r.requiereCodigo)return;
        peticion.correo=r.sesion.correo;peticion.codigo=r.codigo;
        const auto codigo=pedirCodigo(this,"revelarFolio","Revelar mi folio",peticion);if(!codigo.id)return;
        ejecutar(this,[identidad,codigo](ServicioAdministradores &s){return s.revelarPropio(identidad,codigo);},[this](ResultadoAdministradores revelado){
            avisar(revelado.error);if(revelado.correcto())mostrarFolio(this,revelado.folioEntregado,false);
        });
    });
}
// Mensaje sobre la lista; vacío lo oculta. Si hay un error, se lleva a la vista.
void GestionAdministradores::avisar(const QString &mensaje){estado->setText(mensaje);estado->setVisible(!mensaje.isEmpty());if(!mensaje.isEmpty())desplazarHasta(estado);}
void GestionAdministradores::ficha(int id){
    const auto identidad=sesion;avisar({});
    ejecutar(this,[identidad,id](ServicioAdministradores &s){return s.consultar(identidad,id);},[this](ResultadoAdministradores r){if(r.correcto())mostrarFicha(r.ficha);else avisar(r.error);});
}
void GestionAdministradores::mostrarFicha(const AdministradorGestion &a){
    const int id=a.id;actualizarSesion(a);
    DialogoGuardado d(this);d.setObjectName("fichaAdmin");auto partes=armarDialogoPersona(d,"Información del administrador",680,780);auto *l=partes.contenido;
    auto *avatar=avatarPersona(a.foto,80,a.nombre,a.paterno);QPixmap foto(a.foto);QWidget *imagen=avatar;
    if(id==sesion.usuarioId){auto *camara=botonFoto();camara->setObjectName("fotoAdminPropia");usarRol(camara,"principal");imagen=avatarEditable(avatar,camara);connect(camara,&QPushButton::clicked,&d,[&]{if(editarFoto(&d,foto,[]{return true;},&sesion)){avatar->cambiarFoto(foto);emit perfilSesionActualizado(sesion);avisoBreve(&d,"Foto de perfil actualizada.");}});}
    encabezadoPersona(l,imagen,id==sesion.usuarioId?"TU SESIÓN":"ADMINISTRADOR",a.completo(),a.correo);
    tituloSeccion(l,"Datos personales");auto *datos=rejillaDatos(l);agregarDato(datos,10,"Correo electrónico",a.correo,true);agregarDato(datos,11,"Nombre(s)",a.nombre);agregarDato(datos,9,"Fecha de nacimiento",fechaLarga(a.nacimiento));agregarDato(datos,14,"Apellido paterno",a.paterno);agregarDato(datos,14,"Apellido materno",a.materno);
    tituloSeccion(l,"Seguridad","La contraseña y el folio nunca se muestran en la ficha.");auto *seguridad=rejillaDatos(l);agregarDato(seguridad,12,"Contraseña","Protegida");agregarDato(seguridad,15,"Folio","Reservado");l->addStretch();
    auto *cerrar=boton("Cerrar ficha",partes.acciones),*editarDatos=boton("Editar datos",partes.acciones,"editarAdmin");usarRol(editarDatos,"principal");
    connect(editarDatos,&QPushButton::clicked,&d,[&]{ResultadoAdministradores cambio;if(editar(&d,sesion,a,cambio)){actualizarSesion(cambio.ficha);d.accept();}});connect(cerrar,&QPushButton::clicked,&d,&QDialog::reject);const bool editado=d.exec()==QDialog::Accepted;recargar();if(editado)avisoBreve(this,"Datos del administrador actualizados.");
}
