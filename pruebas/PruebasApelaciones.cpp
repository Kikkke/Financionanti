#include "ServicioApelaciones.h"
#include "ServicioClientes.h"
#include "GestionApelaciones.h"
#include "PanelAdministrador.h"
#include "VentanaAcceso.h"
#include "PantallaLogin.h"
#include "PanelPrincipal.h"
#include "ConexionBD.h"
#include "Tema.h"
#include "AccesoPruebas.h"
#include <QtTest>
#include <QSqlQuery>
#include <QSqlError>
#include <QThreadPool>
#include <QTextEdit>
#include <QTextBrowser>
#include <QTimer>
#include <QScrollArea>
#include <QScrollBar>
#include <QtConcurrentRun>

class PruebasApelaciones:public QObject {
    Q_OBJECT
    ConexionBD conexion;QSqlDatabase bd;Sesion admin;QString folio="APE010190AB01";int serie=0;bool ventanaTarjeta=false;
    Sesion cuenta(){DatosRegistro d{"Prueba Apelacion","López","García","apelacion"+QString::number(QDateTime::currentMSecsSinceEpoch())+QString::number(++serie)+"@example.com","Ejemplo#29A","Ejemplo#29A",QDate(1990,1,1),true,true};return AccesoPruebas(bd).registrar(d).sesion;}
    Sesion suspendida(){auto s=cuenta();if(!s.valida())return {};if(!ServicioClientes(bd).deshabilitar(admin,folio,s.usuarioId,"Uso inapropiado").correcto())return {};s.restringida=true;return s;}
    QVariant dato(const QString &sql){QSqlQuery q(bd);if(!q.exec(sql)||!q.next())return {};return q.value(0);}
    ApelacionGuardada pendiente(const Sesion &s){const auto r=ServicioApelaciones(bd).listar(s);for(auto a:r.registros)if(a.estado=="PENDIENTE")return a;return {};}
    ResultadoApelaciones enviar(const Sesion &s,const QString &t="Solicito revisar mi suspensión."){ServicioApelaciones servicio(bd);return servicio.enviar(s,servicio.listar(s).suspensionId,t);}
    bool eventFilter(QObject *o,QEvent *e) override {if(e->type()==QEvent::Show){auto *w=qobject_cast<QWidget*>(o);if(w && w->objectName()=="card" && w->isWindow())ventanaTarjeta=true;}return false;}
private slots:
    void initTestCase(){qApp->setStyle(new EstiloSelectores);qApp->setStyleSheet(hojaEstilo());QString error;QVERIFY2(conexion.abrir(error),qPrintable(error));bd=conexion.base();QCOMPARE(bd.databaseName(),QString("financionantimex_pruebas_acceso_20261126"));admin=cuenta();QVERIFY(admin.valida());QSqlQuery q(bd);QVERIFY(q.exec("DELETE FROM cliente WHERE usuario_id="+QString::number(admin.usuarioId)));q.prepare("INSERT INTO administrador(usuario_id,folio) VALUES(:id,:folio)");q.bindValue(":id",admin.usuarioId);q.bindValue(":folio",folio);QVERIFY(q.exec());admin.rol=Rol::Administrador;}
    void envioValidacionesPermisos(){
        ServicioApelaciones s(bd);auto cliente=suspendida();QVERIFY(cliente.valida());const auto inicial=s.listar(cliente);QVERIFY(inicial.correcto());QVERIFY(inicial.suspensionId>0);QVERIFY(inicial.registros.isEmpty());
        QVERIFY(!s.listar({}).correcto());auto falso=cliente;falso.rol=Rol::Administrador;QVERIFY(!s.listar(falso).correcto());QVERIFY(!s.enviar(admin,inicial.suspensionId,"Solicitud").correcto());QVERIFY(!enviar(cliente," \n\t ").correcto());QVERIFY(!enviar(cliente,QString(2001,'a')).correcto());QVERIFY(!enviar(cliente,QString("Hola")+QChar(1)).correcto());QVERIFY(!s.enviar(cliente,inicial.suspensionId+1,"Solicitud").correcto());
        auto activa=cuenta();QVERIFY(!enviar(activa).correcto());QVERIFY(enviar(cliente,QString(2000,'a')).correcto());QVERIFY(!enviar(cliente).correcto());auto p=pendiente(cliente);QVERIFY(p.id>0);QCOMPARE(p.mensaje.size(),2000);QVERIFY(s.listar(cliente).pendiente);QVERIFY(s.listar(activa).registros.isEmpty());QVERIFY(!s.resolver(cliente,folio,p.id,p.revision,true,"Aprobada").correcto());QVERIFY(!s.resolver(admin,"INVALIDO",p.id,p.revision,true,"Aprobada").correcto());QVERIFY(!s.resolver(admin,folio,p.id,p.revision,false," ").correcto());
        auto eliminada=admin;QSqlQuery q(bd);QVERIFY(q.exec("UPDATE administrador SET eliminado_en=NOW() WHERE usuario_id="+QString::number(admin.usuarioId)));auto resultado=s.listar(eliminada);QVERIFY(q.exec("UPDATE administrador SET eliminado_en=NULL WHERE usuario_id="+QString::number(admin.usuarioId)));QVERIFY(!resultado.correcto());
    }
    void rechazoReenvioAprobacion(){
        ServicioApelaciones s(bd);auto cliente=suspendida();QVERIFY(cliente.valida());const auto antes=dato("SELECT ultimo_acceso FROM usuario WHERE id="+QString::number(cliente.usuarioId));QVERIFY(enviar(cliente).correcto());auto p=pendiente(cliente);
        QVERIFY(s.resolver(admin,folio,p.id,p.revision,false,"Necesitamos una explicación adicional.").correcto());auto r=s.listar(cliente);QVERIFY(r.suspensionId>0);QVERIFY(!r.pendiente);QCOMPARE(r.registros[0].estado,QString("RECHAZADA"));QVERIFY(r.registros[0].resueltaEn.isValid());QVERIFY(!r.registros[0].responsable.isEmpty());QVERIFY(!s.resolver(admin,folio,p.id,p.revision,true,"Aprobada").correcto());
        QVERIFY(enviar(cliente,"Información adicional para la revisión.").correcto());p=pendiente(cliente);QVERIFY(s.resolver(admin,folio,p.id,p.revision,true,"Tu cuenta está reactivada.").correcto());r=s.listar(cliente);QCOMPARE(r.suspensionId,0);QCOMPARE(r.registros.size(),2);QCOMPARE(r.registros[0].respuesta,QString("Tu cuenta está reactivada."));QCOMPARE(dato("SELECT ultimo_acceso FROM usuario WHERE id="+QString::number(cliente.usuarioId)),antes);QVERIFY(!enviar(cliente).correcto());
        auto login=AccesoPruebas(bd).ingresar(cliente.correo,"Ejemplo#29A");QVERIFY(login.correcto());QVERIFY(!login.sesion.restringida);QCOMPARE(dato("SELECT COUNT(*) FROM actividad_administrativa WHERE entidad='apelacion' AND entidad_id="+QString::number(p.id)).toInt(),1);
    }
    void obsoletasYEpisodios(){
        ServicioApelaciones s(bd);auto cliente=suspendida();QVERIFY(enviar(cliente).correcto());const auto p=pendiente(cliente);QSqlQuery q(bd);QVERIFY(q.exec("UPDATE apelacion SET mensaje='Texto corregido externamente' WHERE id="+QString::number(p.id)));QVERIFY(!s.resolver(admin,folio,p.id,p.revision,true,"Aprobada").correcto());const auto nueva=pendiente(cliente);
        QVERIFY(q.exec("UPDATE deshabilitacion SET reactivada_en=NOW() WHERE id="+QString::number(p.suspensionId)));QVERIFY(ServicioClientes(bd).deshabilitar(admin,folio,cliente.usuarioId,"Uso inapropiado").correcto());QVERIFY(!s.resolver(admin,folio,p.id,nueva.revision,true,"Aprobada").correcto());QVERIFY(!s.enviar(cliente,p.suspensionId,"Nueva solicitud").correcto());QVERIFY(!enviar(cliente).correcto());QVERIFY(s.listar(cliente).suspensionId!=p.suspensionId);
    }
    void rollbackYConcurrencia(){
        ServicioApelaciones s(bd);auto cliente=suspendida();QVERIFY(enviar(cliente).correcto());auto p=pendiente(cliente);
        struct Trigger {QSqlDatabase bd;~Trigger(){QSqlQuery q(bd);q.exec("DROP TRIGGER IF EXISTS prueba_fallo_apelacion");}};
        {Trigger t{bd};QSqlQuery q(bd);QVERIFY(q.exec("CREATE TRIGGER prueba_fallo_apelacion BEFORE INSERT ON actividad_administrativa FOR EACH ROW BEGIN IF NEW.administrador_id="+QString::number(admin.usuarioId)+" THEN SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT='Prueba'; END IF; END"));for(bool aprobar:{false,true}){QVERIFY(!s.resolver(admin,folio,p.id,p.revision,aprobar,"Resolución de prueba.").correcto());QCOMPARE(pendiente(cliente).revision,p.revision);QCOMPARE(s.listar(cliente).suspensionId,p.suspensionId);}}
        auto doble=suspendida();const int episodio=s.listar(doble).suspensionId;auto trabajo=[doble,episodio]{ConexionBD c;QString e;if(!c.abrir(e))return false;return ServicioApelaciones(c.base()).enviar(doble,episodio,"Solicitud simultánea").correcto();};auto a=QtConcurrent::run(trabajo),b=QtConcurrent::run(trabajo);a.waitForFinished();b.waitForFinished();QCOMPARE(int(a.result())+int(b.result()),1);QCOMPARE(s.listar(doble).registros.size(),1);
        p=pendiente(doble);auto resolver=[this,p]{ConexionBD c;QString e;if(!c.abrir(e))return false;return ServicioApelaciones(c.base()).resolver(admin,folio,p.id,p.revision,true,"Aprobada").correcto();};auto x=QtConcurrent::run(resolver),y=QtConcurrent::run(resolver);x.waitForFinished();y.waitForFinished();QCOMPARE(int(x.result())+int(y.result()),1);
    }
    void interfazClienteYAdministrador(){
        auto cliente=suspendida();QVERIFY(cliente.valida());qApp->installEventFilter(this);GestionApelaciones vista(cliente);vista.resize(920,700);vista.show();QVERIFY(QTest::qWaitForWindowExposed(&vista));auto *enviarBoton=vista.findChild<QPushButton*>("enviarApelacion");QTRY_VERIFY_WITH_TIMEOUT(enviarBoton->isEnabled(),10000);auto *mensaje=vista.findChild<QTextEdit*>("mensajeApelacion");mensaje->setPlainText(QString(2001,'a'));QCOMPARE(mensaje->toPlainText().size(),2000);mensaje->setPlainText("  ");enviarBoton->click();QVERIFY(vista.findChild<QLabel*>("estadoApelaciones")->text().contains("espacios"));mensaje->setPlainText("Solicito revisar mi caso. Gracias.");enviarBoton->click();QTRY_VERIFY_WITH_TIMEOUT(vista.isEnabled() && !enviarBoton->isEnabled(),10000);vista.grab().save(QCoreApplication::applicationDirPath()+"/apelaciones-cliente.png");
        PanelAdministrador panel(bd,admin);panel.resize(1180,820);panel.show();for(auto *b:panel.findChildren<QPushButton*>())if(b->text()=="Apelaciones")b->click();auto *gestion=panel.findChild<GestionApelaciones*>();QVERIFY(gestion);auto *buscar=gestion->findChild<QLineEdit*>("buscarApelaciones");buscar->setText(cliente.correo);QTRY_VERIFY_WITH_TIMEOUT(gestion->isEnabled() && gestion->findChild<QPushButton*>("aprobarApelacion"),10000);QTest::qWait(100);panel.grab().save(QCoreApplication::applicationDirPath()+"/apelaciones-admin.png");panel.resize(920,700);QTest::qWait(100);panel.grab().save(QCoreApplication::applicationDirPath()+"/apelaciones-admin-reducido.png");
        auto *filtro=gestion->findChild<QComboBox*>("filtroApelaciones");filtro->setCurrentIndex(2);QVERIFY(gestion->findChild<QLabel*>("resumenApelaciones")->text().endsWith("Mostrando: 0"));filtro->setCurrentIndex(0);QTest::qWait(50);
        for(int modo=0;modo<3;++modo){bool ejecutado=false;QTimer limite;limite.setSingleShot(true);connect(&limite,&QTimer::timeout,this,[]{if(auto *d=qobject_cast<QDialog*>(QApplication::activeModalWidget()))d->reject();});limite.start(12000);
            QTimer::singleShot(100,this,[&,modo]{auto *d=QApplication::activeModalWidget();if(!d)return;auto *confirmar=d->findChild<QPushButton*>("confirmarResolucion");auto *respuesta=d->findChild<QTextEdit*>("respuestaApelacion");if(modo==0){d->findChild<QPushButton*>("cancelarResolucion")->click();ejecutado=true;return;}if(modo==1){confirmar->click();QVERIFY(!d->findChild<QLabel*>("errorResolucionApelacion")->text().isEmpty());respuesta->setPlainText("Agrega más información para revisar tu caso.");}d->findChild<QLineEdit*>("folioApelacion")->setText(folio);d->grab().save(QCoreApplication::applicationDirPath()+"/apelacion-resolver.png");ejecutado=true;QTest::keyClick(d->findChild<QLineEdit*>("folioApelacion"),Qt::Key_Return);});
            gestion->findChild<QPushButton*>(modo==2?"aprobarApelacion":"rechazarApelacion")->click();limite.stop();QVERIFY(ejecutado);QTRY_VERIFY_WITH_TIMEOUT(gestion->isEnabled(),10000);
            if(modo==0)QVERIFY(pendiente(cliente).id>0);
            if(modo==1){vista.recargar();QTRY_VERIFY_WITH_TIMEOUT(enviarBoton->isEnabled(),10000);QVERIFY(enviar(cliente,"Agrego información.").correcto());gestion->recargar();QTRY_VERIFY_WITH_TIMEOUT(gestion->isEnabled() && gestion->findChild<QPushButton*>("aprobarApelacion"),10000);}
        }
        vista.recargar();QTRY_VERIFY_WITH_TIMEOUT(vista.isEnabled(),10000);QVERIFY(vista.findChild<QLabel*>("suspensionApelaciones")->text().contains("reactivada"));QVERIFY(!enviarBoton->isEnabled());QVERIFY(!ventanaTarjeta);qApp->removeEventFilter(this);
        const auto config=qgetenv("FINANCIONANTI_CONFIG");qputenv("FINANCIONANTI_CONFIG","apelaciones_config_inexistente.ini");gestion->recargar();QTRY_VERIFY_WITH_TIMEOUT(gestion->isEnabled(),10000);qputenv("FINANCIONANTI_CONFIG",config);QVERIFY(gestion->findChild<QLabel*>("estadoApelaciones")->text().contains("configuración"));gestion->recargar();QTRY_VERIFY_WITH_TIMEOUT(gestion->isEnabled(),10000);
    }
    void loginRestringidoYReingreso(){
        auto cliente=suspendida();QVERIFY(cliente.valida());VentanaAcceso w(bd);w.show();auto *login=w.findChild<PantallaLogin*>();QVERIFY(login);
        auto entrar=[&]{login->findChild<QLineEdit*>("correoLogin")->setText(cliente.correo);login->findChild<QLineEdit*>("claveLogin")->setText("Ejemplo#29A");for(auto *b:login->findChildren<QPushButton*>())if(b->text()=="Iniciar sesión")b->click();};entrar();QVERIFY(completarCodigo(w,cliente.correo));
        QTRY_VERIFY_WITH_TIMEOUT(w.findChild<GestionApelaciones*>(),15000);auto *vista=w.findChild<GestionApelaciones*>();auto *enviarBoton=vista->findChild<QPushButton*>("enviarApelacion");QTRY_VERIFY_WITH_TIMEOUT(enviarBoton->isEnabled(),10000);
        for(auto *b:w.findChildren<QPushButton*>())QVERIFY(b->text()!="Inicio · Simulador");vista->findChild<QTextEdit*>("mensajeApelacion")->setPlainText("Solicito reactivar mi cuenta.");enviarBoton->click();QTRY_VERIFY_WITH_TIMEOUT(vista->isEnabled() && !enviarBoton->isEnabled(),10000);w.grab().save(QCoreApplication::applicationDirPath()+"/apelaciones-cliente-login.png");w.resize(920,700);QTest::qWait(100);w.grab().save(QCoreApplication::applicationDirPath()+"/apelaciones-cliente-reducido.png");
        const auto p=pendiente(cliente);QVERIFY(ServicioApelaciones(bd).resolver(admin,folio,p.id,p.revision,true,"Aprobada").correcto());vista->recargar();QTRY_VERIFY_WITH_TIMEOUT(vista->isEnabled(),10000);QVERIFY(vista->findChild<QLabel*>("suspensionApelaciones")->text().contains("reactivada"));vista->findChild<QPushButton*>("salirApelaciones")->click();QTRY_VERIFY(login->isVisible());QVERIFY(login->findChild<QLineEdit*>("claveLogin")->text().isEmpty());entrar();QVERIFY(completarCodigo(w,cliente.correo));QTRY_VERIFY_WITH_TIMEOUT(w.findChild<PanelPrincipal*>(),15000);
    }
    void mensajesLargos(){
        auto cliente=suspendida();QVERIFY(cliente.valida());QVERIFY(enviar(cliente,QString(2000,'W')).correcto());
        GestionApelaciones vista(cliente);vista.resize(920,700);vista.show();
        QTRY_VERIFY_WITH_TIMEOUT(vista.isEnabled() && vista.findChild<QLabel*>("resumenApelaciones")->text().endsWith("Mostrando: 1"),10000);
        QTest::qWait(100);auto *historial=vista.findChild<QScrollArea*>("historialApelaciones");
        QVERIFY(historial);QCOMPARE(historial->horizontalScrollBar()->maximum(),0);QVERIFY(vista.width()<=920);
        auto *solicitud=vista.findChild<QTextBrowser*>("textoSolicitudApelacion");
        QVERIFY(solicitud);QVERIFY(solicitud->height()<=160);
        QVERIFY(solicitud->verticalScrollBar()->maximum()>0);
        QCOMPARE(solicitud->toPlainText().trimmed(),QString(2000,'W'));
        vista.grab().save(QCoreApplication::applicationDirPath()+"/apelacion-texto-maximo.png");
        const QString respuesta="<b>literal</b>"+QString(1986,'R');const auto p=pendiente(cliente);
        QVERIFY(ServicioApelaciones(bd).resolver(admin,folio,p.id,p.revision,false,respuesta).correcto());
        vista.recargar();QTRY_VERIFY_WITH_TIMEOUT(vista.isEnabled(),10000);QTest::qWait(100);
        QCOMPARE(historial->horizontalScrollBar()->maximum(),0);bool literal=false;
        for(auto *texto:vista.findChildren<QTextBrowser*>())literal|=texto->toPlainText().contains(respuesta);
        auto *respuestaVisible=vista.findChild<QTextBrowser*>("textoRespuestaApelacion");
        QVERIFY(respuestaVisible);QVERIFY(respuestaVisible->height()<=160);
        QVERIFY(respuestaVisible->verticalScrollBar()->maximum()>0);
        QVERIFY(literal);historial->verticalScrollBar()->setValue(historial->verticalScrollBar()->maximum());
        vista.grab().save(QCoreApplication::applicationDirPath()+"/apelacion-respuesta-maxima.png");
    }
    void cleanupTestCase(){QThreadPool::globalInstance()->waitForDone();bd=QSqlDatabase();}
};
QTEST_MAIN(PruebasApelaciones)
#include "PruebasApelaciones.moc"

