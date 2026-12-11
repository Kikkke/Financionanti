#include "Presentacion.h"
#include "ComponentesVisuales.h"
#include "GestionClientes.h"
#include "FiltrosClientes.h"
#include "SelectorDesplegable.h"
#include "CampoMonto.h"
#include "AvatarUsuario.h"
#include "FondoAcceso.h"
#include "CampoNacimiento.h"
#include "CampoContrasena.h"
#include "TareaAcceso.h"
#include "FichaPersona.h"
#include "DialogoConfirmacion.h"
#include "ConfirmarCorreo.h"
#include <QGridLayout>
#include <QStyle>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QScrollArea>
#include <QRegularExpressionValidator>
#include <QTimer>
#include <QResizeEvent>
#include <algorithm>

namespace {
QLabel *texto(const QString &s,const char *tipo="") {auto *l=new QLabel(s);l->setTextFormat(Qt::PlainText);l->setWordWrap(qstrcmp(tipo,"badge")!=0);l->setObjectName(tipo);if(qstrcmp(tipo,"badge")==0)l->setProperty("tono",tonoParaEstado(s));return l;}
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
// Cada confirmación dice qué se hará, sobre quién y con qué datos, antes de pedir el folio.
bool conFolio(QWidget *padre,const Confirmacion &c,std::function<ResultadoClientes(ServicioClientes &,const QString &)> operacion){
    DialogoGuardado d(padre);d.setObjectName("autorizacionCliente");auto partes=armarConfirmacion(d,"Confirmación administrativa",c.icono,c.titulo,c.explicacion);
    if(!c.resumen.isEmpty())resumenConfirmacion(partes.contenido,c.resumen);
    auto *folio=campoFolio(partes.contenido,"folioGestionCliente");auto *error=mensajeDialogo(partes,"errorAutorizacionCliente");auto *aceptar=botonesConfirmacion(d,partes,"Confirmar",c.rol);
    confirmarConEnter(folio,aceptar);
    QObject::connect(aceptar,&QPushButton::clicked,&d,[&]{const auto codigo=folio->text().trimmed().toUpper();if(codigo.isEmpty()){error->setText("Ingresa tu folio.");sacudir(folio);return;}
        error->setText("Verificando y procesando…");ejecutar(&d,[operacion,codigo](ServicioClientes &s){return operacion(s,codigo);},[&](ResultadoClientes r){if(!r.correcto()){error->setText(r.error);sacudir(folio);return;}d.accept();});});
    ajustarConfirmacion(d);return d.exec()==QDialog::Accepted;
}
bool editarCliente(QWidget *padre,const Sesion &s,const ClienteAdministrado &c){
    DialogoGuardado d(padre);d.setObjectName("editorCliente");auto partes=armarDialogoPersona(d,"Editar datos del cliente",640,780);auto *l=partes.contenido;encabezadoPersona(l,avatarPersona(c.foto,56,c.nombre,c.paterno),"EDITANDO",c.completo(),c.correo);
    auto *n=new QLineEdit(c.nombre),*p=new QLineEdit(c.paterno),*m=new QLineEdit(c.materno),*correo=new QLineEdit(c.correo);n->setObjectName("nombreCliente");p->setObjectName("paternoCliente");m->setObjectName("maternoCliente");correo->setObjectName("correoCliente");
    for(auto *e:{n,p,m}){e->setMaxLength(40);e->setValidator(new QRegularExpressionValidator(QRegularExpression("[\\p{L}\\p{M} ]*"),e));}correo->setMaxLength(254);
    auto *fecha=crearCampoNacimiento();fecha->setDate(c.nacimiento);fecha->setObjectName("nacimientoCliente");auto *clave=new QLineEdit,*repetir=new QLineEdit;clave->setObjectName("claveCliente");repetir->setObjectName("confirmacionCliente");for(auto *e:{clave,repetir}){agregarVisibilidad(e);e->setMaxLength(15);}
    /* Dos secciones como en el editor de administradores y en Editar mi cuenta. */
    auto *personales=formularioSeccion(l,11,"Datos personales","Si cambias el correo, se enviará un código al nuevo para confirmarlo.");personales->addRow("Nombre(s)",n);personales->addRow("Apellido paterno",p);personales->addRow("Apellido materno",m);personales->addRow("Correo electrónico",correo);personales->addRow("Fecha de nacimiento",fecha);
    QVBoxLayout *cajaClave=nullptr;auto *claves=formularioSeccion(l,12,"Contraseña (opcional)","Déjala vacía para conservar la actual.",&cajaClave);claves->addRow("Nueva contraseña",clave);claves->addRow("Confirmar contraseña",repetir);cajaClave->addWidget(texto("8–15 caracteres, con mayúscula, minúscula, número y carácter especial.","caption"));l->addStretch();
    auto *error=mensajeDialogo(partes,"errorEditorCliente");auto *cancelar=boton("Cancelar",partes.acciones),*guardar=boton("Guardar cambios",partes.acciones,"guardarCliente");usarRol(guardar,"principal");
    QObject::connect(cancelar,&QPushButton::clicked,&d,&QDialog::reject);
    QObject::connect(guardar,&QPushButton::clicked,&d,[&]{DatosRegistro datos{n->text(),p->text(),m->text(),correo->text(),clave->text(),repetir->text(),fecha->date()};QString fallo=Validaciones::perfil(datos);if(fallo.isEmpty() && (!datos.clave.isEmpty() || !datos.confirmacion.isEmpty())){fallo=Validaciones::clave(datos.clave);if(fallo.isEmpty() && datos.clave!=datos.confirmacion)fallo="Las contraseñas no coinciden.";}if(!fallo.isEmpty()){error->setText(fallo);return;}
        confirmarCorreoNuevo(&d,error,s,c.id,c.correo,datos.correo,{},[&,datos](const CodigoCorreo &codigo){
        if(conFolio(&d,Confirmacion{"Guardar cambios del cliente","Los datos se actualizarán al confirmar.",FilasResumen{{"Cliente",c.completo()},{"Correo electrónico",datos.correo.trimmed()},{"Contraseña",datos.clave.isEmpty()?QString("Sin cambios"):QString("Se asignará una nueva")}},18},[s,c,datos,codigo](ServicioClientes &servicio,const QString &folio){return servicio.editarPerfil(s,folio,c.id,c.revision,datos,codigo);}))d.accept();});});
    return d.exec()==QDialog::Accepted;
}
// Formato de presentación de una tasa en centésimas de punto (1550 → «15.50 %»).
QString tasaTexto(int centesimas){return QString::number(centesimas/100.0,'f',2)+" %";}
QString plazoTexto(int meses){return QString::number(meses)+(meses==1?" mes":" meses");}
bool editarSimulacion(QWidget *padre,const Sesion &s,int cliente,const QString &nombreCliente,const SimulacionAdministrada &sim){
    const auto &anterior=sim.detalle;
    DialogoGuardado d(padre);d.setObjectName("editorSimulacionCliente");auto partes=armarDialogoPersona(d,"Editar simulación",720,860);auto *l=partes.contenido;
    encabezadoPersona(l,marcoIcono(8,72,40),"EDITANDO",anterior.nombre,"Simulación de "+nombreCliente);
    auto *n=new QLineEdit(anterior.nombre),*m=new QLineEdit(MotorPrestamo::decimal(anterior.monto)),*t=new QLineEdit(QString::number(anterior.tasaDiezmilesimas/10000.0,'f',anterior.tasaDiezmilesimas%100?4:2)),*p=new QLineEdit(QString::number(anterior.meses));
    n->setObjectName("nombreSimCliente");m->setObjectName("montoSimCliente");t->setObjectName("tasaSimCliente");p->setObjectName("plazoSimCliente");n->setMaxLength(50);n->setValidator(new QRegularExpressionValidator(QRegularExpression("[\\p{L}\\p{M}0-9 _]*"),n));m->setMaxLength(11);t->setMaxLength(8);p->setMaxLength(3);
    m->setPlaceholderText("1.00 a 10,000,000.00");formatoMonto(m); /* comas automáticas: 24000.00 se muestra 24,000.00 */t->setPlaceholderText("0.00 a 200.00");p->setPlaceholderText("1 a 480");
    agregarUnidad(m,"$","MXN");agregarUnidad(t,{},"% anual");agregarUnidad(p,{},"meses");
    /* Condiciones: nombre arriba, monto y tasa lado a lado, plazo con atajos como en el simulador. */
    QVBoxLayout *condiciones=nullptr;l->addWidget(crearSeccion(3,"Condiciones del préstamo","Al guardar se recalculan todas las cuotas de la simulación.",&condiciones));
    campoConEtiqueta(condiciones,"Nombre de la simulación",n);
    auto *dinero=new QHBoxLayout;dinero->setSpacing(14);condiciones->addLayout(dinero);campoConEtiqueta(dinero,"Monto solicitado",m,1);campoConEtiqueta(dinero,"Tasa nominal anual",t,1);
    campoConEtiqueta(condiciones,"Plazo",p);
    auto *plazos=new QHBoxLayout;plazos->setSpacing(8);condiciones->addLayout(plazos);plazos->addWidget(texto("Atajos:","caption"));
    for(int plazo:{3,6,12,24,36,48}){auto *rapido=new QPushButton(plazoTexto(plazo));rapido->setObjectName("plazoRapido");rapido->setCheckable(true);rapido->setAutoDefault(false);rapido->setChecked(p->text()==QString::number(plazo));plazos->addWidget(rapido);
        QObject::connect(rapido,&QPushButton::clicked,p,[p,rapido,plazo]{p->setText(QString::number(plazo));rapido->setChecked(true);});
        QObject::connect(p,&QLineEdit::textChanged,rapido,[rapido,plazo](const QString &v){rapido->setChecked(v.trimmed()==QString::number(plazo));});}
    plazos->addStretch();
    condiciones->addWidget(texto("Monto: 1.00 a 10,000,000.00 · Tasa: 0.00 a 200.00 % · Plazo: 1 a 480 meses. Escribe solo números: las comas se ponen solas; usa punto para los centavos.","caption"));
    /* Vista previa: lo guardado frente a lo que resultará, recalculado al escribir. */
    QVBoxLayout *previa=nullptr;l->addWidget(crearSeccion(4,"Vista previa","Lo guardado frente a lo que resultará con los cambios.",&previa));
    auto *rejilla=new QGridLayout;rejilla->setHorizontalSpacing(24);rejilla->setVerticalSpacing(10);previa->addLayout(rejilla);
    const QStringList conceptos{"Primer pago","Intereses totales","Total por pagar","Plazo"};
    auto *cabActual=texto("GUARDADO","encabezadoResumen"),*cabNuevo=texto("CON LOS CAMBIOS","encabezadoResumen");cabActual->setAlignment(Qt::AlignRight);cabNuevo->setAlignment(Qt::AlignRight);
    rejilla->addWidget(cabActual,0,1);rejilla->addWidget(cabNuevo,0,2);auto *linea=new QFrame;linea->setObjectName("lineaResumen");rejilla->addWidget(linea,1,0,1,3);
    const QStringList actuales{anterior.cuotas.isEmpty()?QString("—"):"$"+MotorPrestamo::dinero(anterior.cuotas.first().pago),"$"+MotorPrestamo::dinero(anterior.intereses),"$"+MotorPrestamo::dinero(anterior.total),plazoTexto(anterior.meses)};
    QList<QLabel*> nuevos;
    for(int i=0;i<conceptos.size();++i){rejilla->addWidget(texto(conceptos[i],"caption"),i+2,0);auto *a=texto(actuales[i],"valorResumen");a->setAlignment(Qt::AlignRight);rejilla->addWidget(a,i+2,1);auto *b=texto("—","valorResumen");b->setAlignment(Qt::AlignRight);rejilla->addWidget(b,i+2,2);nuevos.append(b);}
    rejilla->setColumnStretch(0,1);rejilla->setColumnMinimumWidth(1,130);rejilla->setColumnMinimumWidth(2,150);
    auto *avisoPrevia=texto("","caption");previa->addWidget(avisoPrevia);l->addStretch();
    auto actualizar=[=]{const auto c=MotorPrestamo::calcular(EntradaPrestamo{n->text(),montoSinComas(m),t->text(),p->text()});
        const QStringList valores=c.valido()?QStringList{"$"+MotorPrestamo::dinero(c.cuotas.first().pago),"$"+MotorPrestamo::dinero(c.intereses),"$"+MotorPrestamo::dinero(c.total),plazoTexto(c.condiciones.meses)}:QStringList{"—","—","—","—"};
        for(int i=0;i<nuevos.size();++i){nuevos[i]->setText(valores[i]);nuevos[i]->setObjectName(c.valido() && valores[i]!=actuales[i]?"valorCambiado":"valorResumen");nuevos[i]->style()->unpolish(nuevos[i]);nuevos[i]->style()->polish(nuevos[i]);}
        avisoPrevia->setText(c.valido()?QString("Los valores en cobre cambian respecto a lo guardado."):"Completa las condiciones para ver el resultado: "+c.error);};
    for(auto *e:{n,m,t,p})QObject::connect(e,&QLineEdit::textChanged,&d,actualizar);actualizar();
    auto *error=mensajeDialogo(partes,"errorSimCliente");auto *cancelar=boton("Cancelar",partes.acciones),*guardar=boton("Guardar cambios",partes.acciones,"guardarSimCliente");usarRol(guardar,"principal");
    QObject::connect(cancelar,&QPushButton::clicked,&d,&QDialog::reject);QObject::connect(guardar,&QPushButton::clicked,&d,[&]{auto calculo=MotorPrestamo::calcular(EntradaPrestamo{n->text(),montoSinComas(m),t->text(),p->text()});if(!calculo.valido()){error->setText(calculo.error);return;}error->clear();
        const auto condiciones=calculo.condiciones;
        const Confirmacion confirmacion{"Guardar cambios de la simulación","Se recalcularán todas las cuotas con estas condiciones.",{{"Simulación",condiciones.nombre},{"Cliente",nombreCliente},{"Monto","$"+MotorPrestamo::dinero(condiciones.monto)+" MXN"},{"Tasa anual",tasaTexto(condiciones.tasa)},{"Plazo",plazoTexto(condiciones.meses)},{"Primer pago","$"+MotorPrestamo::dinero(calculo.cuotas.first().pago)},{"Intereses totales","$"+MotorPrestamo::dinero(calculo.intereses)},{"Total por pagar","$"+MotorPrestamo::dinero(calculo.total)}},18};
        if(conFolio(&d,confirmacion,[s,cliente,sim,condiciones](ServicioClientes &servicio,const QString &folio){return servicio.editarSimulacion(s,folio,cliente,sim.detalle.id,sim.revision,condiciones);}))d.accept();});return d.exec()==QDialog::Accepted;
}
}
GestionClientes::GestionClientes(const Sesion &s,QWidget *padre):QWidget(padre),sesion(s){
    auto *l=new QVBoxLayout(this);l->setContentsMargins(0,0,0,0);l->setSpacing(16);auto *filaBusqueda=new QWidget;filaBusqueda->setObjectName("page");auto *barra=new QHBoxLayout(filaBusqueda);barra->setContentsMargins(0,0,0,0);buscar=new QLineEdit;buscar->setObjectName("buscarClientes");buscar->setPlaceholderText("Buscar cliente por nombre o correo…");buscar->setClearButtonEnabled(true);barra->addWidget(buscar,1);
    /* Como en el Historial: búsqueda, «Mostrando…» y Actualizar en una sola fila. */
    contador=texto("","contadorClientes");contador->setWordWrap(false);barra->addWidget(contador);actualizar=boton("Actualizar",barra,"actualizarClientes");usarIconoActualizar(actualizar);l->addWidget(filaBusqueda);
    /* Fila de filtros activos: solo aparece si hay filtro o búsqueda; «Limpiar filtros» lo quita todo. */
    filaFiltros=new QWidget;filaFiltros->setObjectName("page");auto *activos=new QHBoxLayout(filaFiltros);activos->setContentsMargins(0,0,0,0);resumenFiltros=texto("","caption");resumenFiltros->setObjectName("resumenFiltrosClientes");activos->addWidget(resumenFiltros,1);limpiarFiltros=boton("Limpiar filtros",activos,"limpiarFiltrosClientes");limpiarFiltros->setCursor(Qt::PointingHandCursor);filaFiltros->hide();l->addWidget(filaFiltros);
    estado=texto("","estadoClientes");l->addWidget(estado);
    /* Lista en filas, 25 clientes por página. Último acceso y Simulaciones se ocultan en ventanas angostas; siguen en la ficha.
       Los encabezados ordenan y filtran (FiltrosClientes.h); los selectores que guardan el estado están ocultos. */
    lista=new ListaFilas({{"Cliente"},{"Estado",150},{"Último acceso",140,true},{"Simulaciones",130,true,Qt::AlignRight},{"",170,false,Qt::AlignRight}});lista->hide();l->addWidget(lista);
    filtros=new FiltrosClientes(this);filtros->instalar(lista);
    vacio=new MensajeVacio(19);vacio->setObjectName("vacioClientes");vacio->hide();l->addWidget(vacio);pie=paginacion(l,"Clientes");pie.fila->hide();l->addStretch();
    connect(pie.anterior,&QPushButton::clicked,this,[this]{--pagina;pintar();desplazarHasta(contador);});connect(pie.siguiente,&QPushButton::clicked,this,[this]{++pagina;pintar();desplazarHasta(contador);});
    connect(actualizar,&QPushButton::clicked,this,&GestionClientes::recargar);connect(buscar,&QLineEdit::textChanged,this,[this]{filtrar();});for(auto *c:{filtros->estado,filtros->orden,filtros->simulaciones})connect(c,&QComboBox::currentIndexChanged,this,[this]{filtrar();});
    connect(limpiarFiltros,&QPushButton::clicked,this,[this]{buscar->clear();filtros->limpiar();});QTimer::singleShot(0,this,&GestionClientes::recargar);
}
void GestionClientes::recargar(){
    if(!isEnabled())return;estado->setText("Consultando clientes…");estado->setVisible(cargado);const auto identidad=sesion;
    // Primera carga: filas «fantasma» en lugar de la lista vacía mientras responde la base de datos.
    if(!cargado){vacio->hide();pie.fila->hide();lista->mostrarCarga();lista->show();}
    ejecutar(this,[identidad](ServicioClientes &s){return s.listar(identidad);},[this](ResultadoClientes r){registros=r.clientes;errorConsulta=r.error;cargado=true;mostrar();});
}
void GestionClientes::mostrar(){ordenar();pintar();}
void GestionClientes::filtrar(){pagina=0;ordenar();pintar();}
void GestionClientes::ordenar(){
    orden.clear();for(int i=0;i<registros.size();++i){const auto &c=registros[i];if(normalizar(c.completo()+" "+c.correo).contains(normalizar(buscar->text())) && (filtros->estado->currentIndex()==0 || filtros->estado->currentText()==c.estado()) && (filtros->simulaciones->currentIndex()==0 || (filtros->simulaciones->currentIndex()==1?c.simulaciones>0:c.simulaciones==0)))orden.append(i);}
    std::sort(orden.begin(),orden.end(),[&](int x,int y){const auto &a=registros[x],&b=registros[y];int criterio=filtros->orden->currentIndex();if(criterio==2 || criterio==3){if(a.ultimo.isValid()!=b.ultimo.isValid())return a.ultimo.isValid();if(a.ultimo!=b.ultimo)return criterio==2?a.ultimo>b.ultimo:a.ultimo<b.ultimo;}if((criterio==4 || criterio==5) && a.simulaciones!=b.simulaciones)return criterio==4?a.simulaciones>b.simulaciones:a.simulaciones<b.simulaciones;auto na=normalizar(a.completo()),nb=normalizar(b.completo());if(na!=nb)return criterio==1?na>nb:na<nb;return a.id<b.id;});
}
// Solo se construyen las filas de la página visible.
void GestionClientes::pintar(){
    lista->limpiar();const int primero=actualizarPaginacion(pie,pagina,orden.size(),filasPorPagina);
    for(int k=primero;k<qMin(primero+filasPorPagina,int(orden.size()));++k){const auto &c=registros[orden[k]];
        auto *ver=new QPushButton("Ver información →");ver->setObjectName("verCliente");ver->setAutoDefault(false);ver->setCursor(Qt::PointingHandCursor);ver->setProperty("clienteId",c.id);connect(ver,&QPushButton::clicked,this,[this,id=c.id]{abrirFicha(id);});
        auto *ultimo=texto(acceso(c),"detalleFila"),*cuantas=texto(QString::number(c.simulaciones));ultimo->setWordWrap(false);cuantas->setWordWrap(false);
        lista->agregarFila({celdaPersona(c.foto,c.nombre,c.paterno,c.completo(),c.correo),texto(c.estado().toUpper(),"badge"),ultimo,cuantas,ver});
    }
    // Con filtros que no dejan a nadie, la lista conserva su encabezado para poder cambiarlos ahí mismo.
    contador->setText(textoContador(primero,orden.size(),registros.size(),"clientes"));lista->setVisible(cargado && !registros.isEmpty());
    QStringList activos;if(!buscar->text().trimmed().isEmpty())activos<<"Búsqueda «"+buscar->text().trimmed()+"»";if(filtros->activos())activos<<filtros->resumen();
    resumenFiltros->setText("Filtros: "+activos.join(" · "));filaFiltros->setVisible(!activos.isEmpty());if(!cargado)return;estado->setText(errorConsulta);estado->setVisible(!errorConsulta.isEmpty());
    if(registros.isEmpty())vacio->setMensaje("Aún no hay clientes registrados.","Las cuentas aparecerán aquí en cuanto alguien se registre.");else vacio->setMensaje("No hay clientes que coincidan con estos filtros.","Cambia el filtro desde el encabezado de la tabla o pulsa Limpiar filtros.");vacio->setVisible(errorConsulta.isEmpty() && orden.isEmpty());
}
void GestionClientes::abrirFicha(int id){
    const auto identidad=sesion;estado->hide();
    ejecutar(this,[identidad,id](ServicioClientes &s){return s.consultar(identidad,id);},[this](ResultadoClientes r){
        if(r.correcto()){mostrarFicha(r);return;}
        estado->setText(r.error);estado->show();desplazarHasta(estado);
    });
}
void GestionClientes::mostrarFicha(const ResultadoClientes &datos){
    const auto identidad=sesion;const auto cliente=datos.ficha;const int id=cliente.id;DialogoGuardado d(this);d.setObjectName("fichaCliente");auto partes=armarDialogoPersona(d,"Ficha del cliente",820,800);auto *l=partes.contenido;
    encabezadoPersona(l,avatarPersona(cliente.foto,80,cliente.nombre,cliente.paterno),cliente.estado().toUpper(),cliente.completo(),cliente.correo);
    if(cliente.suspendidoEn.isValid())l->addWidget(avisoPersona("CUENTA DESHABILITADA","Desde el "+cliente.suspendidoEn.toString("dd/MM/yyyy HH:mm")+" · Motivo: "+cliente.motivo));
    /* Ficha compacta: los datos en una sola tarjeta de pares (apellidos por separado) y las simulaciones en filas. */
    auto *cuenta=datosCompactos(l,11,"Datos de la cuenta");agregarPar(cuenta,"Correo electrónico",cliente.correo,true);agregarPar(cuenta,"Nombre(s)",cliente.nombre);agregarPar(cuenta,"Fecha de nacimiento",fechaLarga(cliente.nacimiento));agregarPar(cuenta,"Apellido paterno",cliente.paterno);agregarPar(cuenta,"Apellido materno",cliente.materno);agregarPar(cuenta,"Último acceso",acceso(cliente));agregarPar(cuenta,"Simulaciones guardadas",QString::number(datos.simulaciones.size()));
    /* Barra fija: Deshabilitar (peligro) a la izquierda, separado de Cerrar y Editar a la derecha. */
    auto *suspender=new QPushButton("Deshabilitar cuenta");suspender->setObjectName("deshabilitarCliente");suspender->setAutoDefault(false);partes.acciones->insertWidget(0,suspender);
    auto *cerrar=boton("Cerrar ficha",partes.acciones),*editar=boton("Editar datos",partes.acciones,"editarCliente");usarRol(editar,"principal");suspender->setEnabled(!cliente.suspendidoEn.isValid());usarRol(suspender,"peligro");bool cambio=false;QString avisoFinal;
    connect(editar,&QPushButton::clicked,&d,[&]{if(editarCliente(&d,identidad,cliente)){cambio=true;avisoFinal="Datos del cliente actualizados.";d.accept();}});
    connect(suspender,&QPushButton::clicked,&d,[&]{DialogoGuardado motivo(&d);motivo.setObjectName("motivoDeshabilitar");auto pm=armarConfirmacion(motivo,"Deshabilitar cuenta",16,"Deshabilitar cuenta",cliente.completo()+" no podrá iniciar sesión hasta que su cuenta se reactive.");auto *opcion=new SelectorDesplegable;opcion->setObjectName("motivoSuspension");opcion->addItems({"Inactividad","Uso inapropiado"});campoConEtiqueta(pm.contenido,"Motivo",opcion);pm.contenido->addWidget(texto("En el siguiente paso confirmarás con tu folio.","caption"));auto *confirmar=botonesConfirmacion(motivo,pm,"Continuar","peligro");connect(confirmar,&QPushButton::clicked,&motivo,&QDialog::accept);ajustarConfirmacion(motivo);if(motivo.exec()!=QDialog::Accepted)return;const auto razon=opcion->currentText();
        if(conFolio(&d,Confirmacion{"Deshabilitar cuenta","El cliente no podrá usar su cuenta hasta que se reactive. Podrá enviar una apelación.",{{"Cliente",cliente.completo()},{"Motivo",razon}},16,"peligroLleno"},[identidad,id,razon](ServicioClientes &s,const QString &f){return s.deshabilitar(identidad,f,id,razon);})){cambio=true;avisoFinal="Cuenta deshabilitada.";d.accept();}});
    tituloSeccion(l,cantidadSimulaciones(datos.simulaciones.size())+(datos.simulaciones.size()==1?" guardada":" guardadas"),"Condiciones guardadas por el cliente.");
    ListaFilas *filas=nullptr;if(!datos.simulaciones.isEmpty()){filas=new ListaFilas({{"Simulación"},{"Total por pagar",160,false,Qt::AlignRight},{"",190,false,Qt::AlignRight}},0);l->addWidget(filas);}
    for(const auto &sim:datos.simulaciones){const auto &s=sim.detalle;const QString condiciones=QString("$%1 MXN · %2 % anual · %3").arg(MotorPrestamo::dinero(s.monto)).arg(s.tasaDiezmilesimas/10000.0,0,'f',s.tasaDiezmilesimas%100?4:2).arg(plazoTexto(s.meses));
        auto *acciones=new QWidget;acciones->setObjectName("accionesFila");auto *fila=new QHBoxLayout(acciones);fila->setContentsMargins(0,0,0,0);fila->setSpacing(Espacio::s);auto *editar=boton("Editar",fila,"editarSimCliente"),*eliminar=boton("Eliminar",fila,"eliminarSimCliente");usarRol(eliminar,"peligro");
        editar->setToolTip("Editar las condiciones de «"+s.nombre+"»");eliminar->setToolTip("Eliminar la simulación «"+s.nombre+"»");for(auto *b:{editar,eliminar}){b->setProperty("simulacionId",s.id);b->setAccessibleName(b->toolTip());b->setCursor(Qt::PointingHandCursor);}
        filas->agregarFila({celdaTextos(s.nombre,condiciones),celdaTextos("$"+MotorPrestamo::dinero(s.total),"Intereses $"+MotorPrestamo::dinero(s.intereses),Qt::AlignRight),acciones});
        connect(editar,&QPushButton::clicked,&d,[&,sim]{if(editarSimulacion(&d,identidad,id,cliente.completo(),sim)){cambio=true;avisoFinal="Simulación actualizada.";d.accept();}});
        connect(eliminar,&QPushButton::clicked,&d,[&,sim,eliminar]{if(conFolio(&d,Confirmacion{"Eliminar simulación","Dejará de estar disponible para el cliente. Sus cuotas se conservan en el registro de actividad.",{{"Simulación",sim.detalle.nombre},{"Cliente",cliente.completo()}},17,"peligroLleno"},[identidad,id,sim](ServicioClientes &s,const QString &f){return s.eliminarSimulacion(identidad,f,id,sim.detalle.id,sim.revision);})){cambio=true;avisoFinal="Simulación eliminada.";/* Entrega B: la fila sale suave antes de cerrar la ficha. */salidaSuave(filaDeLista(eliminar),[&d]{d.accept();});}});
    }
    if(datos.simulaciones.isEmpty()){auto *sin=new MensajeVacio(8);sin->setObjectName("vacioSimCliente");sin->setMensaje("Este cliente no tiene simulaciones guardadas.","Cuando guarde una, aparecerá aquí con sus condiciones.");l->addWidget(sin);}l->addStretch();connect(cerrar,&QPushButton::clicked,&d,&QDialog::reject);d.exec();if(cambio){recargar();avisoBreve(this,avisoFinal);}
}
