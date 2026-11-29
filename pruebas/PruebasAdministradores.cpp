#include "ServicioAdministradores.h"
#include "ServicioClientes.h"
#include "GestionAdministradores.h"
#include "PanelAdministrador.h"
#include "ConexionBD.h"
#include "Tema.h"
#include <QtTest>
#include <QSqlQuery>
#include <QSqlError>
#include <QTimer>
#include <QDateEdit>
#include <QThreadPool>
#include <QJsonDocument>

namespace {
struct Trigger {QSqlDatabase bd;~Trigger(){QSqlQuery q(bd);q.exec("DROP TRIGGER IF EXISTS prueba_fallo_admin_evento");}};
struct RestaurarAdmins {QSqlDatabase bd;QList<int> ids;~RestaurarAdmins(){for(int id:ids){QSqlQuery q(bd);q.prepare("UPDATE administrador SET eliminado_en=NULL WHERE usuario_id=:id");q.bindValue(":id",id);q.exec();}}};
}
class PruebasAdministradores:public QObject {
    Q_OBJECT
    ConexionBD conexion;QSqlDatabase bd;Sesion actor,cliente,otro;QString folio="TES010190AB01",folioOtro;
    const QString clave="Ejemplo#29A";int serie=0;
    DatosRegistro datos(){return {"Énrique José","López","García","admin"+QString::number(QDateTime::currentMSecsSinceEpoch())+QString::number(++serie)+"@example.com",clave,clave,QDate(1990,1,1)};}
    Sesion cuenta(){auto d=datos();d.lecturaCompleta=true;d.aceptaTerminos=true;return ServicioAcceso(bd).registrar(d).sesion;}

    QVariant dato(const QString &sql){QSqlQuery q(bd);if(!q.exec(sql)||!q.next())return {};return q.value(0);}
    int eventos(){return dato("SELECT COUNT(*) FROM actividad_administrativa WHERE administrador_id="+QString::number(actor.usuarioId)).toInt();}
    ResultadoAdministradores alta(){return ServicioAdministradores(bd).crear(actor,folio,datos());}
    DatosRegistro editarDatos(const AdministradorGestion &a){return {a.nombre,a.paterno,a.materno,a.correo,{},{},a.nacimiento};}
    Sesion identidad(const AdministradorGestion &a){Sesion s;s.usuarioId=a.id;s.rol=Rol::Administrador;s.nombre=a.nombre;s.paterno=a.paterno;s.materno=a.materno;s.correo=a.correo;s.nacimiento=a.nacimiento;return s;}
    QPushButton *boton(QWidget *w,const QString &s){for(auto *b:w->findChildren<QPushButton*>())if(b->text()==s)return b;return nullptr;}
private slots:
    void initTestCase(){qApp->setStyle(new EstiloSelectores);qApp->setStyleSheet(temaOscuro());QString error;QVERIFY2(conexion.abrir(error),qPrintable(error));bd=conexion.base();QCOMPARE(bd.databaseName(),QString("financionantimex_pruebas_acceso_20261126"));actor=cuenta();cliente=cuenta();QVERIFY(actor.valida()&&cliente.valida());QSqlQuery q(bd);QVERIFY(q.exec("DELETE FROM cliente WHERE usuario_id="+QString::number(actor.usuarioId)));do {folio="TES010190";for(int i=0;i<2;++i)folio+=QChar('A'+QRandomGenerator::system()->bounded(26));for(int i=0;i<2;++i)folio+=QChar('0'+QRandomGenerator::system()->bounded(10));q.prepare("SELECT usuario_id FROM administrador WHERE folio=:folio");q.bindValue(":folio",folio);QVERIFY(q.exec());} while(q.next());q.finish();q.prepare("INSERT INTO administrador(usuario_id,folio) VALUES(:id,:folio)");q.bindValue(":id",actor.usuarioId);q.bindValue(":folio",folio);QVERIFY(q.exec());actor.rol=Rol::Administrador;auto nuevo=alta();QVERIFY(nuevo.correcto());otro=identidad(nuevo.ficha);folioOtro=nuevo.folioEntregado;}
    void permisosYAltaValidada(){
        ServicioAdministradores s(bd);QVERIFY(!s.listar(cliente).correcto());auto falso=cliente;falso.rol=Rol::Administrador;QVERIFY(!s.listar(falso).correcto());QVERIFY(!s.consultar(actor,folioOtro,otro.usuarioId).correcto());QVERIFY(!s.consultar(actor,folio,cliente.usuarioId).correcto());QVERIFY(!s.crear(cliente,folio,datos()).correcto());
        auto perfilSinFolio=datos();perfilSinFolio.correo=actor.correo;QVERIFY(!ServicioAcceso(bd).actualizarPerfil(actor,perfilSinFolio,clave).correcto());auto lista=s.listar(actor);QVERIFY(lista.correcto());QVERIFY(lista.folioEntregado.isEmpty());auto ficha=s.consultar(actor,folio,otro.usuarioId);QVERIFY(ficha.correcto());QVERIFY(ficha.folioEntregado.isEmpty());
        const int n=eventos();auto d=datos();d.nombre="Li";QVERIFY(!s.crear(actor,folio,d).correcto());d.nombre=QString(41,'A');QVERIFY(!s.crear(actor,folio,d).correcto());d.nombre="Ana1";QVERIFY(!s.crear(actor,folio,d).correcto());d=datos();d.paterno="";QVERIFY(!s.crear(actor,folio,d).correcto());d=datos();d.materno="";QVERIFY(!s.crear(actor,folio,d).correcto());d=datos();d.correo=cliente.correo.toUpper();QVERIFY(!s.crear(actor,folio,d).correcto());d.correo="incorrecto";QVERIFY(!s.crear(actor,folio,d).correcto());d=datos();d.nacimiento=QDate::currentDate().addYears(-18).addDays(1);QVERIFY(!s.crear(actor,folio,d).correcto());d=datos();d.confirmacion="Distinta#9";QVERIFY(!s.crear(actor,folio,d).correcto());d.clave="abc";d.confirmacion="abc";QVERIFY(!s.crear(actor,folio,d).correcto());QCOMPARE(eventos(),n);
        d=datos();auto r=s.crear(actor,folio,d);QVERIFY2(r.correcto(),qPrintable(r.error));QVERIFY(QRegularExpression("^ENR010190[A-Z]{2}[0-9]{2}$").match(r.folioEntregado).hasMatch());QVERIFY(r.folioEntregado!=folioOtro);QCOMPARE(eventos(),n+1);QVERIFY(ServicioAcceso(bd).ingresar(d.correo,d.clave).requiereFolio);QVERIFY(ServicioAcceso(bd).ingresar(d.correo,d.clave,r.folioEntregado).correcto());QVERIFY(!ServicioAcceso(bd).ingresar(d.correo,d.clave,folio).correcto());QCOMPARE(dato("SELECT COUNT(*) FROM cliente WHERE usuario_id="+QString::number(r.ficha.id)).toInt(),0);
        auto audit=dato("SELECT CONCAT(antes,despues) FROM actividad_administrativa WHERE administrador_id="+QString::number(actor.usuarioId)+" ORDER BY id DESC LIMIT 1").toString();QVERIFY(!audit.contains(d.clave));QVERIFY(!audit.contains(r.folioEntregado));QVERIFY(!audit.contains("password_hash"));
    }
    void edicionPropiaAjenaYSinCambios(){
        ServicioAdministradores s(bd);auto consulta=s.consultar(actor,folio,otro.usuarioId);QVERIFY(consulta.correcto());auto d=editarDatos(consulta.ficha);QVERIFY(!s.editar(actor,folio,otro.usuarioId,consulta.ficha.revision,d).correcto());d.clave=clave;d.confirmacion=clave;QVERIFY(!s.editar(actor,folio,otro.usuarioId,consulta.ficha.revision,d).correcto());
        d.nombre="Nuevo Nombre";d.clave="Cambio#28A";d.confirmacion=d.clave;auto r=s.editar(actor,folio,otro.usuarioId,consulta.ficha.revision,d);QVERIFY2(r.correcto(),qPrintable(r.error));QVERIFY(r.folioEntregado.isEmpty());QCOMPARE(dato("SELECT folio FROM administrador WHERE usuario_id="+QString::number(otro.usuarioId)).toString(),folioOtro);QVERIFY(!s.editar(actor,folio,otro.usuarioId,consulta.ficha.revision,d).correcto());QVERIFY(ServicioAcceso(bd).ingresar(d.correo,d.clave,folioOtro).correcto());QVERIFY(!ServicioAcceso(bd).ingresar(d.correo,clave,folioOtro).correcto());
        auto propio=s.consultar(actor,folio,actor.usuarioId);QVERIFY(propio.correcto());d=editarDatos(propio.ficha);d.nombre="Nombre Propio";QVERIFY(s.editar(actor,folio,actor.usuarioId,propio.ficha.revision,d).correcto());QCOMPARE(dato("SELECT folio FROM administrador WHERE usuario_id="+QString::number(actor.usuarioId)).toString(),folio);ConexionBD c;QString error;QVERIFY(c.abrir(error));QCOMPARE(ServicioAdministradores(c.base()).consultar(actor,folio,actor.usuarioId).ficha.nombre,d.nombre);
    }
    void revelacionYFotoPropias(){
        // Datos alterados fuera de la aplicación tampoco permiten autorizarse a sí mismo.
        QSqlQuery duplicado(bd);duplicado.prepare("UPDATE administrador SET folio=:folio WHERE usuario_id=:id");duplicado.bindValue(":folio",folio);duplicado.bindValue(":id",otro.usuarioId);QVERIFY(duplicado.exec());
        const auto propia=ServicioAdministradores(bd).revelarPropio(actor,folio);duplicado.bindValue(":folio",folioOtro);QVERIFY(duplicado.exec());QVERIFY(!propia.correcto());QVERIFY(propia.folioEntregado.isEmpty());
        ServicioAdministradores s(bd);const int n=eventos();QVERIFY(!s.revelarPropio(actor,folio).correcto());QVERIFY(!s.revelarPropio(actor,"AJENO").correcto());QVERIFY(!s.revelarPropio(cliente,folioOtro).correcto());auto r=s.revelarPropio(actor,folioOtro);QVERIFY(r.correcto());QCOMPARE(r.folioEntregado,folio);QCOMPARE(eventos(),n+1);QCOMPARE(dato("SELECT autorizador_id FROM actividad_administrativa WHERE administrador_id="+QString::number(actor.usuarioId)+" ORDER BY id DESC LIMIT 1").toInt(),otro.usuarioId);
        QImage foto(512,512,QImage::Format_ARGB32);foto.fill(Qt::blue);ServicioAcceso acceso(bd);QVERIFY(!acceso.guardarFoto(actor,foto).correcto());QVERIFY(!acceso.guardarFoto(actor,foto,folioOtro).correcto());auto impostor=actor;impostor.usuarioId=otro.usuarioId;QVERIFY(!acceso.guardarFoto(impostor,foto,folio).correcto());auto guardado=acceso.guardarFoto(actor,foto,folio);QVERIFY2(guardado.correcto(),qPrintable(guardado.error));QVERIFY(!acceso.guardarFoto(guardado.sesion,foto,folio).correcto());QVERIFY(acceso.guardarFoto(guardado.sesion,{},folio).correcto());
    }
    void fallosAtomicos(){
        auto objetivo=alta();QVERIFY(objetivo.correcto());ServicioAdministradores s(bd);const auto antes=s.consultar(actor,folio,objetivo.ficha.id);const int n=eventos(),usuarios=dato("SELECT COUNT(*) FROM usuario").toInt();Trigger t{bd};QSqlQuery q(bd);QVERIFY(q.exec("CREATE TRIGGER prueba_fallo_admin_evento BEFORE INSERT ON actividad_administrativa FOR EACH ROW BEGIN IF NEW.administrador_id="+QString::number(actor.usuarioId)+" THEN SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT='Prueba'; END IF; END"));auto nueva=s.crear(actor,folio,datos());QVERIFY(!nueva.correcto());QVERIFY(nueva.folioEntregado.isEmpty());QCOMPARE(dato("SELECT COUNT(*) FROM usuario").toInt(),usuarios);auto d=editarDatos(antes.ficha);d.nombre="Otro";QVERIFY(!s.editar(actor,folio,antes.ficha.id,antes.ficha.revision,d).correcto());QCOMPARE(s.consultar(actor,folio,antes.ficha.id).ficha.revision,antes.ficha.revision);QVERIFY(!s.eliminar(actor,folio,antes.ficha.id).correcto());auto revelado=s.revelarPropio(actor,folioOtro);QVERIFY(!revelado.correcto());QVERIFY(revelado.folioEntregado.isEmpty());QImage foto(512,512,QImage::Format_ARGB32);foto.fill(Qt::green);QVERIFY(!ServicioAcceso(bd).guardarFoto(actor,foto,folio).correcto());QVERIFY(dato("SELECT foto_ruta FROM usuario WHERE id="+QString::number(actor.usuarioId)).isNull());QCOMPARE(eventos(),n);
    }
    void eliminacionLogicaYUltimo(){
        ServicioAdministradores s(bd);auto objetivo=alta();QVERIFY(objetivo.correcto());const auto sesion=identidad(objetivo.ficha);QVERIFY(!s.eliminar(actor,folio,actor.usuarioId).correcto());QVERIFY(!s.eliminar(actor,folio,cliente.usuarioId).correcto());QVERIFY(s.eliminar(actor,folio,sesion.usuarioId).correcto());QVERIFY(!s.eliminar(actor,folio,sesion.usuarioId).correcto());QVERIFY(!s.listar(sesion).correcto());QVERIFY(!s.revelarPropio(actor,objetivo.folioEntregado).correcto());QVERIFY(!ServicioAcceso(bd).autorizarFolio(sesion,objetivo.folioEntregado));QVERIFY(!ServicioAcceso(bd).ingresar(sesion.correo,clave,objetivo.folioEntregado).correcto());QVERIFY(!ServicioClientes(bd).listar(sesion).correcto());QCOMPARE(dato("SELECT COUNT(*) FROM usuario WHERE id="+QString::number(sesion.usuarioId)).toInt(),1);
        RestaurarAdmins restaurar{bd,{}};QSqlQuery q(bd);QVERIFY(q.exec("SELECT usuario_id FROM administrador WHERE eliminado_en IS NULL AND usuario_id<>"+QString::number(actor.usuarioId)));while(q.next())restaurar.ids.append(q.value(0).toInt());q.finish();for(int id:restaurar.ids)QVERIFY(q.exec("UPDATE administrador SET eliminado_en=NOW() WHERE usuario_id="+QString::number(id)));QCOMPARE(s.listar(actor).registros.size(),1);QVERIFY(!s.eliminar(actor,folio,actor.usuarioId).correcto());QVERIFY(!s.revelarPropio(actor,folioOtro).correcto());QVERIFY(!s.eliminar(otro,folioOtro,actor.usuarioId).correcto());
    }
    void interfazAltaEdicionRevelacionYBaja(){
        PanelAdministrador panel(bd,actor);panel.resize(1180,820);panel.show();QVERIFY(QTest::qWaitForWindowExposed(&panel));boton(&panel,"Administradores")->click();auto *g=panel.findChild<GestionAdministradores*>();QVERIFY(g);auto *contador=g->findChild<QLabel*>("contadorAdmins");QTRY_VERIFY_WITH_TIMEOUT(contador->text().contains("Mostrando"),10000);auto *buscar=g->findChild<QLineEdit*>("buscarAdmins");buscar->setText(actor.correo);QTRY_VERIFY_WITH_TIMEOUT(g->isEnabled() && contador->text().startsWith("Mostrando 1 de"),10000);QTest::qWait(100);panel.grab().save(QCoreApplication::applicationDirPath()+"/admins-normal.png");panel.resize(920,700);QTest::qWait(100);panel.grab().save(QCoreApplication::applicationDirPath()+"/admins-reducido.png");
        const auto nuevos=datos();QString folioCreado;int idCreado=0;
        for(int modo=0;modo<5;++modo){
            if(modo==0)buscar->clear();else buscar->setText(modo==2 || modo==4?actor.correo:nuevos.correo);
            QTest::qWait(60);QPushButton *accion=nullptr;
            if(modo==0)accion=g->findChild<QPushButton*>("agregarAdmin");
            else if(modo==2)accion=g->findChild<QPushButton*>("revelarMiFolio");
            else for(auto *v:g->findChildren<QPushButton*>(modo==3?"eliminarAdmin":"verAdmin"))if(v->property("adminId").toInt()==(modo==4?actor.usuarioId:idCreado))accion=v;
            QVERIFY(accion);int paso=0;bool vencido=false;QTimer avanzar,limite;limite.setSingleShot(true);connect(&limite,&QTimer::timeout,&limite,[&]{vencido=true;});limite.start(25000);
            connect(&avanzar,&QTimer::timeout,&avanzar,[&]{auto *d=qobject_cast<QDialog*>(QApplication::activeModalWidget());if(!d)return;if(vencido){d->reject();return;}if(!d->isEnabled())return;auto pulsar=[&](QPushButton *b){QTimer::singleShot(0,b,&QPushButton::click);};
                if(d->objectName()=="editorAdmin" && paso==0){d->findChild<QLineEdit*>("nombreAdmin")->setText(modo==0?nuevos.nombre:modo==4?"Nombre Visible":"Cuenta Editada");if(modo==0){d->findChild<QLineEdit*>("paternoAdmin")->setText(nuevos.paterno);d->findChild<QLineEdit*>("maternoAdmin")->setText(nuevos.materno);d->findChild<QLineEdit*>("correoAdmin")->setText(nuevos.correo);d->findChild<QDateEdit*>("nacimientoAdmin")->setDate(nuevos.nacimiento);d->findChild<QLineEdit*>("claveAdmin")->setText(clave);d->findChild<QLineEdit*>("confirmacionAdmin")->setText(clave);}d->grab().save(QCoreApplication::applicationDirPath()+"/admin-editor.png");paso=1;pulsar(d->findChild<QPushButton*>("guardarAdmin"));}
                else if(d->objectName()=="autorizacionAdmin" && paso<=1){d->findChild<QLineEdit*>("folioGestionAdmin")->setText(modo==2?folioOtro:folio);paso=2;pulsar(boton(d,"Confirmar"));}
                else if(d->objectName()=="entregaFolio" && paso==2){QString valor=d->findChild<QLineEdit*>("folioEntregado")->text();if(modo==0)folioCreado=valor;else if(valor!=folio)vencido=true;paso=3;d->accept();}
                else if(d->objectName()=="fichaAdmin" && paso==2){d->grab().save(QCoreApplication::applicationDirPath()+"/admin-ficha.png");if((modo==1 && d->findChild<QPushButton*>("fotoAdminPropia")) || (modo==4 && !d->findChild<QPushButton*>("fotoAdminPropia")))vencido=true;paso=0;pulsar(d->findChild<QPushButton*>("editarAdmin"));}
            });avanzar.start(30);accion->click();avanzar.stop();limite.stop();QVERIFY(!vencido);QTRY_VERIFY_WITH_TIMEOUT(g->isEnabled(),10000);
            if(modo==0){auto login=ServicioAcceso(bd).ingresar(nuevos.correo,clave,folioCreado);QVERIFY(login.correcto());idCreado=login.sesion.usuarioId;}else if(modo==1)QCOMPARE(ServicioAdministradores(bd).consultar(actor,folio,idCreado).ficha.nombre,QString("Cuenta Editada"));else if(modo==3)QVERIFY(!ServicioAdministradores(bd).consultar(actor,folio,idCreado).correcto());else if(modo==4){bool saludo=false;for(auto *l:panel.findChildren<QLabel*>())if(l->text()=="Bienvenido, Nombre Visible")saludo=true;QVERIFY(saludo);}
        }
        // Cancelar autorización no modifica actividad; un fallo de conexión admite reintento.
        const int n=eventos();auto *revelar=g->findChild<QPushButton*>("revelarMiFolio");QTimer cancelar;connect(&cancelar,&QTimer::timeout,&cancelar,[]{if(auto *d=qobject_cast<QDialog*>(QApplication::activeModalWidget()))d->reject();});cancelar.start(30);revelar->click();cancelar.stop();QCOMPARE(eventos(),n);
        struct Config {QByteArray anterior=qgetenv("FINANCIONANTI_CONFIG");~Config(){qputenv("FINANCIONANTI_CONFIG",anterior);}};
        {Config c;qputenv("FINANCIONANTI_CONFIG","configuracion_admin_inexistente.ini");g->recargar();QTRY_VERIFY_WITH_TIMEOUT(g->isEnabled(),10000);QVERIFY(g->findChild<QLabel*>("estadoAdmins")->text().contains("configuración"));QVERIFY(!g->findChild<QPushButton*>("agregarAdmin")->isEnabled());}g->recargar();QTRY_VERIFY_WITH_TIMEOUT(g->isEnabled(),10000);QVERIFY(g->findChild<QPushButton*>("agregarAdmin")->isEnabled());
    }
    void cleanupTestCase(){QThreadPool::globalInstance()->waitForDone();bd=QSqlDatabase();}
};
QTEST_MAIN(PruebasAdministradores)
#include "PruebasAdministradores.moc"
