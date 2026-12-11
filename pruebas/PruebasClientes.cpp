#include "ServicioClientes.h"
#include "ServicioHistorial.h"
#include "ServicioComparador.h"
#include "GestionClientes.h"
#include "PanelAdministrador.h"
#include "ConexionBD.h"
#include "Tema.h"
#include "AccesoPruebas.h"
#include <QtTest>
#include <QSqlError>
#include <QThreadPool>
#include <QTimer>
#include <QTableWidget>
#include <QMenu>

namespace {
struct Trigger {QSqlDatabase bd;QString nombre;~Trigger(){QSqlQuery q(bd);q.exec("DROP TRIGGER IF EXISTS "+nombre);}};
}
class PruebasClientes:public QObject {
    Q_OBJECT
    ConexionBD conexion;QSqlDatabase bd;Sesion admin,a,b,vacia;
    const QString folio="TES281126AA01",clave="Ejemplo#29A";
    int s1=0,s2=0,ajena=0;
    Sesion cuenta(const QString &sufijo){DatosRegistro d{"Prueba","Gestión","Cliente","gestion"+QString::number(QDateTime::currentMSecsSinceEpoch())+sufijo+"@example.com",clave,clave,QDate(1995,3,10),true,true};return AccesoPruebas(bd).registrar(d).sesion;}
    QVariant dato(const QString &sql){QSqlQuery q(bd);if(!q.exec(sql)||!q.next())return {};return q.value(0);}
    int guardar(const Sesion &s,int meses=3){return ServicioSimulaciones(bd).guardar(s,{"Simulación",1200000,1200,meses}).id;}
    ResultadoClientes ficha(int id){return ServicioClientes(bd).consultar(admin,id);}
    int eventos(){return dato("SELECT COUNT(*) FROM actividad_administrativa WHERE administrador_id="+QString::number(admin.usuarioId)).toInt();}
    DatosRegistro datos(const ClienteAdministrado &c){return {c.nombre,c.paterno,c.materno,c.correo,{},{},c.nacimiento};}
    SimulacionAdministrada sim(const ResultadoClientes &r,int id){for(const auto &s:r.simulaciones)if(s.detalle.id==id)return s;return {};}
    QPushButton *boton(QWidget *w,const QString &nombre){for(auto *b:w->findChildren<QPushButton*>())if(b->text()==nombre)return b;return nullptr;}
private slots:
    void initTestCase(){
        qApp->setStyle(new EstiloSelectores);qApp->setStyleSheet(hojaEstilo());QString error;QVERIFY2(conexion.abrir(error),qPrintable(error));bd=conexion.base();QCOMPARE(bd.databaseName(),QString("financionantimex_pruebas_acceso_20261126"));
        admin=cuenta("admin");a=cuenta("a");b=cuenta("b");vacia=cuenta("v");QVERIFY(admin.valida()&&a.valida()&&b.valida()&&vacia.valida());
        QSqlQuery q(bd);QVERIFY(q.exec("DELETE FROM cliente WHERE usuario_id="+QString::number(admin.usuarioId)));q.prepare("INSERT INTO administrador(usuario_id,folio) VALUES(:id,:folio)");q.bindValue(":id",admin.usuarioId);q.bindValue(":folio",folio);QVERIFY(q.exec());admin.rol=Rol::Administrador;
        s1=guardar(a);s2=guardar(a,6);ajena=guardar(b);QVERIFY(s1>0 && s2>0 && ajena>0);
        QVERIFY(q.exec("UPDATE usuario SET ultimo_acceso=NULL WHERE id="+QString::number(vacia.usuarioId)));
    }
    void permisosListadoYEstados(){
        ServicioClientes servicio(bd);auto r=servicio.listar(admin);QVERIFY2(r.correcto(),qPrintable(r.error));bool sinAcceso=false,propia=false;
        for(const auto &c:r.clientes){QVERIFY(c.id!=admin.usuarioId);if(c.id==vacia.usuarioId){sinAcceso=true;QCOMPARE(c.estado(),QString("Inactivo"));QVERIFY(!c.ultimo.isValid());}if(c.id==a.usuarioId){propia=true;QCOMPARE(c.simulaciones,2);QCOMPARE(c.estado(),QString("Activo"));}}
        QVERIFY(sinAcceso && propia);ClienteAdministrado c;c.ultimo=QDateTime(QDate::currentDate().addMonths(-6),QTime(0,0));QCOMPARE(c.estado(),QString("Activo"));c.ultimo=c.ultimo.addDays(-1);QCOMPARE(c.estado(),QString("Inactivo"));c.suspendidoEn=QDateTime::currentDateTime();QCOMPARE(c.estado(),QString("Deshabilitada"));
        QVERIFY(!servicio.listar(a).correcto());auto falso=a;falso.rol=Rol::Administrador;QVERIFY(!servicio.listar(falso).correcto());QVERIFY(!servicio.consultar(a,b.usuarioId).correcto());QVERIFY(!servicio.consultar(falso,b.usuarioId).correcto());QVERIFY(!servicio.deshabilitar(admin,{},a.usuarioId,"Inactividad").correcto());QVERIFY(!ficha(admin.usuarioId).correcto());QVERIFY(!ficha(2147483647).correcto());
        auto f=ficha(a.usuarioId);QVERIFY(f.correcto());QCOMPARE(f.simulaciones.size(),2);QVERIFY(!f.ficha.revision.isEmpty());QCOMPARE(eventos(),0);
        QSqlQuery q(bd);QVERIFY(q.exec("UPDATE administrador SET eliminado_en=NOW() WHERE usuario_id="+QString::number(admin.usuarioId)));auto denegado=servicio.listar(admin);QVERIFY(q.exec("UPDATE administrador SET eliminado_en=NULL WHERE usuario_id="+QString::number(admin.usuarioId)));QVERIFY(!denegado.correcto());
    }
    void perfilValidacionesPersistenciaYAuditoria(){
        ServicioClientes servicio(bd);auto f=ficha(a.usuarioId);QVERIFY(f.correcto());const auto anterior=f.ficha;auto d=datos(anterior);const int n=eventos();
        auto guardarDatos=[&](const DatosRegistro &d){return servicio.editarPerfil(admin,folio,a.usuarioId,anterior.revision,d);};
        auto sinFolio=d;sinFolio.nombre="Sin Folio";QVERIFY(!servicio.editarPerfil(admin,{},a.usuarioId,anterior.revision,sinFolio).correcto());
        QVERIFY(!guardarDatos(d).correcto());d.paterno="";QVERIFY(!guardarDatos(d).correcto());d=datos(anterior);d.materno="";QVERIFY(!guardarDatos(d).correcto());d=datos(anterior);d.nombre=QString(41,'A');QVERIFY(!guardarDatos(d).correcto());d.nombre="Ana1";QVERIFY(!guardarDatos(d).correcto());d=datos(anterior);d.correo="correo inválido";QVERIFY(!guardarDatos(d).correcto());d.correo=b.correo.toUpper();QVERIFY(!guardarDatos(d).correcto());d=datos(anterior);d.nacimiento=QDate::currentDate().addYears(-18).addDays(1);QVERIFY(!guardarDatos(d).correcto());d=datos(anterior);d.clave=clave;d.confirmacion=clave;QVERIFY(!guardarDatos(d).correcto());d.clave="Cambio#28A";QVERIFY(!guardarDatos(d).correcto());QCOMPARE(eventos(),n);
        d.confirmacion=d.clave;d.nombre="María José";auto r=guardarDatos(d);QVERIFY2(r.correcto(),qPrintable(r.error));QCOMPARE(eventos(),n+1);auto actual=ficha(a.usuarioId);QVERIFY(actual.correcto());QCOMPARE(actual.ficha.nombre,QString("María José"));QCOMPARE(actual.ficha.foto,anterior.foto);QCOMPARE(actual.ficha.ultimo,anterior.ultimo);
        QVERIFY(!guardarDatos(d).correcto());QVERIFY(AccesoPruebas(bd).ingresar(a.correo,d.clave).correcto());QVERIFY(!AccesoPruebas(bd).ingresar(a.correo,clave).correcto());
        const auto auditoria=dato("SELECT CONCAT(antes,despues) FROM actividad_administrativa WHERE administrador_id="+QString::number(admin.usuarioId)+" ORDER BY id DESC LIMIT 1").toString();QVERIFY(auditoria.contains("contrasena_modificada"));QVERIFY(!auditoria.contains(d.clave));QVERIFY(!auditoria.contains("password_hash"));QVERIFY(!auditoria.contains(folio));
        ConexionBD otra;QString error;QVERIFY(otra.abrir(error));QCOMPARE(ServicioClientes(otra.base()).consultar(admin,a.usuarioId).ficha.nombre,QString("María José"));
    }
    void simulacionesAtomicasYLectores(){
        ServicioClientes servicio(bd);auto f=ficha(a.usuarioId);QVERIFY(f.correcto());auto anterior=sim(f,s1);const int n=eventos();CondicionesPrestamo c{"Actualizada",2400000,1550,12};
        QVERIFY(!servicio.editarSimulacion(admin,"malo",a.usuarioId,s1,anterior.revision,c).correcto());QVERIFY(!servicio.editarSimulacion(admin,folio,b.usuarioId,s1,anterior.revision,c).correcto());c.nombre=QString(51,'A');QVERIFY(!servicio.editarSimulacion(admin,folio,a.usuarioId,s1,anterior.revision,c).correcto());c.nombre="Actualizada";c.monto=0;QVERIFY(!servicio.editarSimulacion(admin,folio,a.usuarioId,s1,anterior.revision,c).correcto());c.monto=2400000;c.tasa=20001;QVERIFY(!servicio.editarSimulacion(admin,folio,a.usuarioId,s1,anterior.revision,c).correcto());c.tasa=1550;c.meses=481;QVERIFY(!servicio.editarSimulacion(admin,folio,a.usuarioId,s1,anterior.revision,c).correcto());c.meses=12;
        auto r=servicio.editarSimulacion(admin,folio,a.usuarioId,s1,anterior.revision,c);QVERIFY2(r.correcto(),qPrintable(r.error));QCOMPARE(eventos(),n+1);auto cliente=ServicioAmortizacion(bd).consultar(a,s1);QVERIFY(cliente.correcto());QCOMPARE(cliente.detalle.cuotas.size(),12);QCOMPARE(cliente.detalle.total,MotorPrestamo::calcular(c).total);QCOMPARE(cliente.detalle.creada,anterior.detalle.creada);
        QVERIFY(ServicioComparador(bd).comparar(a,s1,s2).correcto());auto renovada=sim(ficha(a.usuarioId),s1);QVERIFY(!servicio.editarSimulacion(admin,folio,a.usuarioId,s1,renovada.revision,c).correcto());QVERIFY(!servicio.eliminarSimulacion(admin,folio,a.usuarioId,s1,anterior.revision).correcto());
        {Trigger t{bd,"prueba_fallo_gestion_cuota"};QSqlQuery q(bd);QVERIFY(q.exec("CREATE TRIGGER prueba_fallo_gestion_cuota BEFORE INSERT ON cuota FOR EACH ROW BEGIN IF NEW.simulacion_id="+QString::number(s1)+" AND NEW.numero=2 THEN SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT='Prueba'; END IF; END"));c.meses=6;QVERIFY(!servicio.editarSimulacion(admin,folio,a.usuarioId,s1,renovada.revision,c).correcto());QCOMPARE(sim(ficha(a.usuarioId),s1).revision,renovada.revision);QCOMPARE(eventos(),n+1);}
        {Trigger t{bd,"prueba_fallo_gestion_evento"};QSqlQuery q(bd);QVERIFY(q.exec("CREATE TRIGGER prueba_fallo_gestion_evento BEFORE INSERT ON actividad_administrativa FOR EACH ROW BEGIN IF NEW.administrador_id="+QString::number(admin.usuarioId)+" THEN SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT='Prueba'; END IF; END"));QVERIFY(!servicio.eliminarSimulacion(admin,folio,a.usuarioId,s1,renovada.revision).correcto());QVERIFY(!servicio.editarSimulacion(admin,folio,a.usuarioId,s1,renovada.revision,c).correcto());QVERIFY(!servicio.deshabilitar(admin,folio,a.usuarioId,"Inactividad").correcto());auto perfil=ficha(a.usuarioId).ficha;auto d=datos(perfil);d.nombre="Otro";QVERIFY(!servicio.editarPerfil(admin,folio,a.usuarioId,perfil.revision,d).correcto());QCOMPARE(ficha(a.usuarioId).ficha.nombre,perfil.nombre);QVERIFY(!ficha(a.usuarioId).ficha.suspendidoEn.isValid());QCOMPARE(sim(ficha(a.usuarioId),s1).revision,renovada.revision);QCOMPARE(eventos(),n+1);}
        QVERIFY(servicio.eliminarSimulacion(admin,folio,a.usuarioId,s1,renovada.revision).correcto());QVERIFY(!servicio.eliminarSimulacion(admin,folio,a.usuarioId,s1,renovada.revision).correcto());QCOMPARE(dato("SELECT COUNT(*) FROM cuota WHERE simulacion_id="+QString::number(s1)).toInt(),12);QVERIFY(!ServicioComparador(bd).comparar(a,s1,s2).correcto());QCOMPARE(ServicioHistorial(bd).listar(a).registros.size(),1);
    }
    void suspensionSinCambiarAcceso(){
        ServicioClientes servicio(bd);auto antes=ficha(a.usuarioId);QVERIFY(antes.correcto());int n=eventos();QVERIFY(!servicio.deshabilitar(admin,folio,a.usuarioId,"Inventado").correcto());QVERIFY(servicio.deshabilitar(admin,folio,a.usuarioId,"Uso inapropiado").correcto());QVERIFY(!servicio.deshabilitar(admin,folio,a.usuarioId,"Inactividad").correcto());QCOMPARE(eventos(),n+1);auto despues=ficha(a.usuarioId);QVERIFY(despues.correcto());QCOMPARE(despues.ficha.ultimo,antes.ficha.ultimo);QCOMPARE(despues.ficha.estado(),QString("Deshabilitada"));QVERIFY(!ServicioHistorial(bd).listar(a).correcto());QVERIFY(!ServicioAmortizacion(bd).consultar(a,s2).correcto());
        auto simulacion=sim(despues,s2);QVERIFY(servicio.editarSimulacion(admin,folio,a.usuarioId,s2,simulacion.revision,{"Suspendida editada",1000000,0,480}).correcto());QCOMPARE(sim(ficha(a.usuarioId),s2).detalle.cuotas.size(),480);
    }
    void cambioCorreoExigeCodigo(){
        ServicioClientes servicio(bd);AccesoPruebas acceso(bd);const auto antes=ficha(vacia.usuarioId).ficha;auto d=datos(antes);const QString nuevo="nuevo."+antes.correo;d.correo=nuevo;const int n=eventos();
        auto guardarDatos=[&](const CodigoCorreo &c){return servicio.editarPerfil(admin,folio,vacia.usuarioId,antes.revision,d,c);};
        QVERIFY(!guardarDatos({}).correcto());auto r=acceso.iniciarCambioCorreo(admin,vacia.usuarioId,nuevo);QVERIFY2(r.requiereCodigo,qPrintable(r.error));const CodigoCorreo codigo{r.codigo.id,CorreoSimulado::codigo(nuevo)};
        // Si la auditoría falla se revierte todo, incluido el uso del código.
        {Trigger t{bd,"prueba_fallo_gestion_correo"};QSqlQuery q(bd);QVERIFY(q.exec("CREATE TRIGGER prueba_fallo_gestion_correo BEFORE INSERT ON actividad_administrativa FOR EACH ROW BEGIN IF NEW.administrador_id="+QString::number(admin.usuarioId)+" THEN SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT='Prueba'; END IF; END"));QVERIFY(!guardarDatos(codigo).correcto());}
        QCOMPARE(ficha(vacia.usuarioId).ficha.correo,antes.correo);auto cambio=guardarDatos(codigo);QVERIFY2(cambio.correcto(),qPrintable(cambio.error));QCOMPARE(ficha(vacia.usuarioId).ficha.correo,nuevo);QCOMPARE(eventos(),n+1);QVERIFY(!guardarDatos(codigo).correcto());
    }
    // El editor del cliente pide primero el código del correo nuevo y después el folio.
    void editorPideCodigoAlCambiarCorreo(){
        PanelAdministrador panel(bd,admin);panel.resize(1180,820);panel.show();QVERIFY(QTest::qWaitForWindowExposed(&panel));auto *g=panel.findChild<GestionClientes*>();QVERIFY(g);QTRY_VERIFY_WITH_TIMEOUT(g->isEnabled(),10000);
        const QString viejo=ficha(vacia.usuarioId).ficha.correo,nuevo="panel."+viejo;g->findChild<QLineEdit*>("buscarClientes")->setText(viejo);QTRY_VERIFY_WITH_TIMEOUT(g->findChild<QLabel*>("contadorClientes")->text().startsWith("Mostrando 1 de"),10000);
        QPushButton *ver=nullptr;for(auto *v:g->findChildren<QPushButton*>("verCliente"))if(v->property("clienteId").toInt()==vacia.usuarioId)ver=v;QVERIFY(ver);
        QStringList pasos;bool vencido=false;QTimer avanzar,limite;limite.setSingleShot(true);connect(&limite,&QTimer::timeout,&limite,[&]{vencido=true;});limite.start(40000);
        connect(&avanzar,&QTimer::timeout,&avanzar,[&]{auto *d=qobject_cast<QDialog*>(QApplication::activeModalWidget());if(!d)return;if(vencido){d->reject();return;}if(!d->isEnabled())return;const QString nombre=d->objectName();
            if(pasos.size()>=4)return;const QString esperado=QStringList{"fichaCliente","editorCliente","confirmarCorreo","autorizacionCliente"}[pasos.size()];if(nombre!=esperado)return;pasos.append(nombre);
            if(nombre=="autorizacionCliente"){d->findChild<QLineEdit*>("folioGestionCliente")->setText(folio);QTimer::singleShot(0,boton(d,"Confirmar"),&QPushButton::click);}
            else if(nombre=="fichaCliente")QTimer::singleShot(0,d->findChild<QPushButton*>("editarCliente"),&QPushButton::click);
            else if(nombre=="editorCliente"){d->findChild<QLineEdit*>("correoCliente")->setText(nuevo);QTimer::singleShot(0,d->findChild<QPushButton*>("guardarCliente"),&QPushButton::click);}
            else{QTest::qWait(100);d->grab().save(QCoreApplication::applicationDirPath()+"/confirmar-correo-admin.png");d->findChild<QLineEdit*>("codigoVerificacion")->setText(CorreoSimulado::codigo(nuevo));d->findChild<QPushButton*>("primary")->click();}
        });avanzar.start(30);ver->click();QTRY_VERIFY_WITH_TIMEOUT(vencido || pasos.size()==4,45000);avanzar.stop();limite.stop();QVERIFY(!vencido);QTRY_VERIFY_WITH_TIMEOUT(g->isEnabled(),10000);QCOMPARE(ficha(vacia.usuarioId).ficha.correo,nuevo);
    }
    void interfazFiltrosFichaYEdicion(){
        PanelAdministrador panel(bd,admin);panel.resize(1180,820);panel.show();QVERIFY(QTest::qWaitForWindowExposed(&panel));auto *g=panel.findChild<GestionClientes*>();QVERIFY(g);QTRY_VERIFY_WITH_TIMEOUT(g->isEnabled(),10000);
        auto *buscar=g->findChild<QLineEdit*>("buscarClientes");buscar->setText(b.correo);auto *contador=g->findChild<QLabel*>("contadorClientes");QTRY_VERIFY_WITH_TIMEOUT(contador->text().startsWith("Mostrando 1 de"),10000);
        auto *estado=g->findChild<QComboBox*>("filtroEstadoClientes");estado->setCurrentIndex(3);QVERIFY(contador->text().startsWith("Mostrando 0 de"));estado->setCurrentIndex(0);QPushButton *ver=nullptr;for(auto *v:g->findChildren<QPushButton*>("verCliente"))if(v->property("clienteId").toInt()==b.usuarioId)ver=v;QVERIFY(ver);
        QTest::qWait(100);panel.grab().save(QCoreApplication::applicationDirPath()+"/clientes-normal.png");panel.resize(920,700);QTest::qWait(100);panel.grab().save(QCoreApplication::applicationDirPath()+"/clientes-reducido.png");
        // Ver la ficha no pide folio ni escribe actividad.
        const int n=eventos();QString primero;QTimer cancelar;connect(&cancelar,&QTimer::timeout,&cancelar,[&]{if(auto *d=qobject_cast<QDialog*>(QApplication::activeModalWidget())){primero=d->objectName();d->reject();}});cancelar.start(30);ver->click();QTRY_VERIFY_WITH_TIMEOUT(!primero.isEmpty(),10000);cancelar.stop();QCOMPARE(primero,QString("fichaCliente"));QCOMPARE(eventos(),n);
        int paso=0;bool validacion=false;QTimer avanzar,limite;limite.setSingleShot(true);bool vencido=false;connect(&limite,&QTimer::timeout,&limite,[&]{vencido=true;});limite.start(25000);
        connect(&avanzar,&QTimer::timeout,&avanzar,[&]{auto *d=qobject_cast<QDialog*>(QApplication::activeModalWidget());if(!d)return;if(vencido){d->reject();return;}if(!d->isEnabled())return;
            auto pulsar=[&](QPushButton *b){QTimer::singleShot(0,b,&QPushButton::click);};
            if(d->objectName()=="autorizacionCliente"){
                if(paso==2){d->findChild<QLineEdit*>("folioGestionCliente")->setText("INCORRECTO");paso=3;pulsar(boton(d,"Confirmar"));}
                else if(paso==3 && d->findChild<QLabel*>("errorAutorizacionCliente")->text().contains("No se pudo")){validacion=true;paso=4;d->findChild<QLineEdit*>("folioGestionCliente")->setText(folio);pulsar(boton(d,"Confirmar"));}
            }else if(d->objectName()=="fichaCliente" && paso==0){d->grab().save(QCoreApplication::applicationDirPath()+"/cliente-ficha.png");paso=1;pulsar(d->findChild<QPushButton*>("editarCliente"));}
            else if(d->objectName()=="editorCliente" && paso==1){auto *nombre=d->findChild<QLineEdit*>("nombreCliente");nombre->setText("Editado desde ventana");d->grab().save(QCoreApplication::applicationDirPath()+"/cliente-editor.png");paso=2;pulsar(d->findChild<QPushButton*>("guardarCliente"));}
        });avanzar.start(30);ver->click();QTRY_VERIFY_WITH_TIMEOUT(vencido || paso==4,30000);avanzar.stop();limite.stop();QVERIFY(!vencido);QVERIFY(validacion);QTRY_VERIFY_WITH_TIMEOUT(g->isEnabled(),10000);QCOMPARE(ficha(b.usuarioId).ficha.nombre,QString("Editado desde ventana"));QCOMPARE(eventos(),n+1);
        // Error y reintento conservan filtros, sin mostrar tarjetas obsoletas.
        const auto config=qgetenv("FINANCIONANTI_CONFIG");qputenv("FINANCIONANTI_CONFIG","configuracion_inexistente_gestion.ini");g->recargar();QTRY_VERIFY_WITH_TIMEOUT(g->isEnabled(),10000);qputenv("FINANCIONANTI_CONFIG",config);QVERIFY(g->findChild<QLabel*>("estadoClientes")->text().contains("configuración"));g->recargar();QTRY_VERIFY_WITH_TIMEOUT(g->isEnabled(),10000);QCOMPARE(buscar->text(),b.correo);QTRY_VERIFY_WITH_TIMEOUT(contador->text().startsWith("Mostrando 1 de"),10000);
    }
    // Encabezados de la tabla: ordenan con un clic (↑/↓) y filtran con su menú; en ventana angosta, «Cliente ▾» lo reúne todo.
    void interfazEncabezadosOrdenanYFiltran(){
        PanelAdministrador panel(bd,admin);panel.resize(1180,820);panel.show();QVERIFY(QTest::qWaitForWindowExposed(&panel));auto *g=panel.findChild<GestionClientes*>();QVERIFY(g);QTRY_VERIFY_WITH_TIMEOUT(g->isEnabled(),10000);
        auto *contador=g->findChild<QLabel*>("contadorClientes");QTRY_VERIFY_WITH_TIMEOUT(contador->text().startsWith("Mostrando"),10000);
        auto *orden=g->findChild<QComboBox*>("ordenClientes");auto *estado=g->findChild<QComboBox*>("filtroEstadoClientes");auto *simulaciones=g->findChild<QComboBox*>("filtroSimulacionesClientes");
        auto *cliente=g->findChild<QPushButton*>("ordenarCliente");auto *acceso=g->findChild<QPushButton*>("ordenarAccesoCliente");auto *cuantas=g->findChild<QPushButton*>("ordenarSimulacionesCliente");auto *porEstado=g->findChild<QPushButton*>("filtrarEstadoCliente");auto *embudo=g->findChild<QPushButton*>("filtrarSimulacionesCliente");
        auto *resumen=g->findChild<QLabel*>("resumenFiltrosClientes");auto *limpiar=g->findChild<QPushButton*>("limpiarFiltrosClientes");
        QVERIFY(orden && estado && simulaciones && cliente && acceso && cuantas && porEstado && embudo && resumen && limpiar);QVERIFY(!orden->isVisible());QVERIFY(cliente->isVisible() && acceso->isVisible() && embudo->isVisible());
        QVERIFY(cliente->text().contains(QStringLiteral("↑")));cliente->click();QCOMPARE(orden->currentIndex(),1);QVERIFY(cliente->text().contains(QStringLiteral("↓")));
        acceso->click();QCOMPARE(orden->currentIndex(),2);acceso->click();QCOMPARE(orden->currentIndex(),3);QVERIFY(acceso->text().contains(QStringLiteral("↑")));QCOMPARE(cliente->text(),QString("Cliente"));
        cuantas->click();QCOMPARE(orden->currentIndex(),4);QVERIFY(cuantas->text().contains(QStringLiteral("↓")));
        // Elige una opción del menú que abre el encabezado (el menú se guarda como imagen de comprobación).
        auto elegir=[](QPushButton *b,const QString &opcion,const QString &imagen){bool hecho=false;QTimer t;QObject::connect(&t,&QTimer::timeout,&t,[&]{auto *m=qobject_cast<QMenu*>(QApplication::activePopupWidget());if(!m||hecho)return;for(auto *a:m->actions())if(a->text()==opcion){m->grab().save(QCoreApplication::applicationDirPath()+"/"+imagen);hecho=true;a->trigger();m->close();return;}});t.start(30);b->click();t.stop();return hecho;};
        QVERIFY(!resumen->isVisible());QVERIFY(elegir(porEstado,"Inactivo","clientes-menu-estado.png"));QCOMPARE(estado->currentIndex(),2);QCOMPARE(porEstado->text(),QStringLiteral("Estado: Inactivo ▾"));
        QVERIFY(elegir(embudo,"Sin simulaciones","clientes-menu-simulaciones.png"));QCOMPARE(simulaciones->currentIndex(),2);QVERIFY(resumen->isVisible());QVERIFY(resumen->text().contains("Estado Inactivo"));QVERIFY(resumen->text().contains("Sin simulaciones"));
        // Sin coincidencias, el encabezado sigue a la vista para cambiar el filtro ahí mismo.
        g->findChild<QLineEdit*>("buscarClientes")->setText(b.correo);QVERIFY(contador->text().startsWith("Mostrando 0 de"));QVERIFY(cliente->isVisible());QVERIFY(g->findChild<QWidget*>("vacioClientes")->isVisible());
        QTest::qWait(100);panel.grab().save(QCoreApplication::applicationDirPath()+"/clientes-filtros-activos.png");
        limpiar->click();QCOMPARE(estado->currentIndex(),0);QCOMPARE(simulaciones->currentIndex(),0);QCOMPARE(orden->currentIndex(),0);QVERIFY(g->findChild<QLineEdit*>("buscarClientes")->text().isEmpty());QVERIFY(!resumen->isVisible());
        // Ventana angosta: se ocultan Último acceso y Simulaciones; «Cliente ▾» ofrece todos los órdenes y el filtro.
        panel.resize(920,700);QTRY_VERIFY_WITH_TIMEOUT(cliente->text().startsWith(QStringLiteral("Cliente · ")),5000);QVERIFY(!acceso->isVisible());
        QVERIFY(elegir(cliente,"Acceso más reciente","clientes-menu-angosto.png"));QCOMPARE(orden->currentIndex(),2);QVERIFY(elegir(cliente,"Con simulaciones","clientes-menu-angosto-2.png"));QCOMPARE(simulaciones->currentIndex(),1);
        QTest::qWait(100);panel.grab().save(QCoreApplication::applicationDirPath()+"/clientes-filtros-angosto.png");
    }
    void interfazSimulacionSuspensionYEliminacion(){
        PanelAdministrador panel(bd,admin);panel.resize(1180,820);panel.show();auto *g=panel.findChild<GestionClientes*>();auto *buscar=g->findChild<QLineEdit*>("buscarClientes");buscar->setText(b.correo);
        QTRY_VERIFY_WITH_TIMEOUT(g->findChild<QLabel*>("contadorClientes")->text().startsWith("Mostrando 1 de"),10000);
        for(int modo=0;modo<3;++modo){
            QPushButton *ver=nullptr;for(auto *v:g->findChildren<QPushButton*>("verCliente"))if(v->property("clienteId").toInt()==b.usuarioId && !v->isHidden())ver=v;QVERIFY(ver);
            int paso=1;bool vencido=false;QTimer avanzar,limite;limite.setSingleShot(true);connect(&limite,&QTimer::timeout,&limite,[&]{vencido=true;});limite.start(20000);
            connect(&avanzar,&QTimer::timeout,&avanzar,[&]{auto *d=qobject_cast<QDialog*>(QApplication::activeModalWidget());if(!d)return;if(vencido){d->reject();return;}if(!d->isEnabled())return;
                auto pulsar=[&](QPushButton *boton){QTimer::singleShot(0,boton,&QPushButton::click);};
                if(d->objectName()=="autorizacionCliente" && paso==3){d->findChild<QLineEdit*>("folioGestionCliente")->setText(folio);++paso;pulsar(boton(d,"Confirmar"));}
                else if(d->objectName()=="fichaCliente" && paso==1){paso=modo==2?3:2;pulsar(d->findChild<QPushButton*>(modo==0?"editarSimCliente":modo==1?"deshabilitarCliente":"eliminarSimCliente"));}
                else if(d->objectName()=="editorSimulacionCliente" && paso==2){d->findChild<QLineEdit*>("montoSimCliente")->setText("24000");d->findChild<QLineEdit*>("plazoSimCliente")->setText("6");d->grab().save(QCoreApplication::applicationDirPath()+"/cliente-editor-simulacion.png");paso=3;pulsar(d->findChild<QPushButton*>("guardarSimCliente"));}
                else if(d->windowTitle()=="Deshabilitar cuenta" && paso==2){paso=3;pulsar(boton(d,"Continuar"));}
            });
            avanzar.start(30);ver->click();QTRY_VERIFY_WITH_TIMEOUT(vencido || paso==4,25000);avanzar.stop();limite.stop();QVERIFY(!vencido);QTRY_VERIFY_WITH_TIMEOUT(g->isEnabled(),10000);
            auto f=ficha(b.usuarioId);QVERIFY(f.correcto());if(modo==0){QCOMPARE(sim(f,ajena).detalle.monto,qint64(2400000));QCOMPARE(sim(f,ajena).detalle.cuotas.size(),6);}else if(modo==1)QVERIFY(f.ficha.suspendidoEn.isValid());else QVERIFY(f.simulaciones.isEmpty());
        }
    }
    void cleanupTestCase(){QThreadPool::globalInstance()->waitForDone();bd=QSqlDatabase();}
};
QTEST_MAIN(PruebasClientes)
#include "PruebasClientes.moc"
