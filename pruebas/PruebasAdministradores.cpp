#include "ServicioAdministradores.h"
#include "ServicioClientes.h"
#include "GestionAdministradores.h"
#include "PanelAdministrador.h"
#include "ConexionBD.h"
#include "Tema.h"
#include "AccesoPruebas.h"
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
    Sesion cuenta(){auto d=datos();d.lecturaCompleta=true;d.aceptaTerminos=true;return AccesoPruebas(bd).registrar(d).sesion;}

    QVariant dato(const QString &sql){QSqlQuery q(bd);if(!q.exec(sql)||!q.next())return {};return q.value(0);}
    int eventos(){return dato("SELECT COUNT(*) FROM actividad_administrativa WHERE administrador_id="+QString::number(actor.usuarioId)).toInt();}
    ResultadoAdministradores alta(){return ServicioAdministradores(bd).crear(actor,folio,datos());}
    DatosRegistro editarDatos(const AdministradorGestion &a){return {a.nombre,a.paterno,a.materno,a.correo,{},{},a.nacimiento};}
    Sesion identidad(const AdministradorGestion &a){Sesion s;s.usuarioId=a.id;s.rol=Rol::Administrador;s.nombre=a.nombre;s.paterno=a.paterno;s.materno=a.materno;s.correo=a.correo;s.nacimiento=a.nacimiento;return s;}
    QPushButton *boton(QWidget *w,const QString &s){for(auto *b:w->findChildren<QPushButton*>())if(b->text()==s)return b;return nullptr;}
private slots:
    void initTestCase(){qApp->setStyle(new EstiloSelectores);qApp->setStyleSheet(hojaEstilo());QString error;QVERIFY2(conexion.abrir(error),qPrintable(error));bd=conexion.base();QCOMPARE(bd.databaseName(),QString("financionantimex_pruebas_acceso_20261126"));actor=cuenta();cliente=cuenta();QVERIFY(actor.valida()&&cliente.valida());QSqlQuery q(bd);QVERIFY(q.exec("DELETE FROM cliente WHERE usuario_id="+QString::number(actor.usuarioId)));do {folio="TES010190";for(int i=0;i<2;++i)folio+=QChar('A'+QRandomGenerator::system()->bounded(26));for(int i=0;i<2;++i)folio+=QChar('0'+QRandomGenerator::system()->bounded(10));q.prepare("SELECT usuario_id FROM administrador WHERE folio=:folio");q.bindValue(":folio",folio);QVERIFY(q.exec());} while(q.next());q.finish();q.prepare("INSERT INTO administrador(usuario_id,folio) VALUES(:id,:folio)");q.bindValue(":id",actor.usuarioId);q.bindValue(":folio",folio);QVERIFY(q.exec());actor.rol=Rol::Administrador;auto nuevo=alta();QVERIFY(nuevo.correcto());otro=identidad(nuevo.ficha);folioOtro=nuevo.folioEntregado;}
    void permisosYAltaValidada(){
        ServicioAdministradores s(bd);QVERIFY(!s.listar(cliente).correcto());auto falso=cliente;falso.rol=Rol::Administrador;QVERIFY(!s.listar(falso).correcto());QVERIFY(!s.consultar(cliente,otro.usuarioId).correcto());QVERIFY(!s.consultar(falso,otro.usuarioId).correcto());QVERIFY(!s.crear(actor,{},datos()).correcto());QVERIFY(!s.crear(actor,folioOtro,datos()).correcto());QVERIFY(!s.eliminar(actor,{},otro.usuarioId).correcto());QVERIFY(!s.consultar(actor,cliente.usuarioId).correcto());QVERIFY(!s.crear(cliente,folio,datos()).correcto());
        auto perfilSinFolio=datos();perfilSinFolio.correo=actor.correo;QVERIFY(!ServicioAcceso(bd).actualizarPerfil(actor,perfilSinFolio,clave).correcto());auto lista=s.listar(actor);QVERIFY(lista.correcto());QVERIFY(lista.folioEntregado.isEmpty());auto ficha=s.consultar(actor,otro.usuarioId);QVERIFY(ficha.correcto());QVERIFY(ficha.folioEntregado.isEmpty());
        const int n=eventos();auto d=datos();d.nombre="Li";QVERIFY(!s.crear(actor,folio,d).correcto());d.nombre=QString(41,'A');QVERIFY(!s.crear(actor,folio,d).correcto());d.nombre="Ana1";QVERIFY(!s.crear(actor,folio,d).correcto());d=datos();d.paterno="";QVERIFY(!s.crear(actor,folio,d).correcto());d=datos();d.materno="";QVERIFY(!s.crear(actor,folio,d).correcto());d=datos();d.correo=cliente.correo.toUpper();QVERIFY(!s.crear(actor,folio,d).correcto());d.correo="incorrecto";QVERIFY(!s.crear(actor,folio,d).correcto());d=datos();d.nacimiento=QDate::currentDate().addYears(-18).addDays(1);QVERIFY(!s.crear(actor,folio,d).correcto());d=datos();d.confirmacion="Distinta#9";QVERIFY(!s.crear(actor,folio,d).correcto());d.clave="abc";d.confirmacion="abc";QVERIFY(!s.crear(actor,folio,d).correcto());QCOMPARE(eventos(),n);
        d=datos();auto r=s.crear(actor,folio,d);QVERIFY2(r.correcto(),qPrintable(r.error));QVERIFY(QRegularExpression("^ENR010190[A-Z]{2}[0-9]{2}$").match(r.folioEntregado).hasMatch());QVERIFY(r.folioEntregado!=folioOtro);QCOMPARE(eventos(),n+1);QVERIFY(AccesoPruebas(bd).ingresar(d.correo,d.clave).requiereFolio);QVERIFY(AccesoPruebas(bd).ingresar(d.correo,d.clave,r.folioEntregado).correcto());QVERIFY(!AccesoPruebas(bd).ingresar(d.correo,d.clave,folio).correcto());QCOMPARE(dato("SELECT COUNT(*) FROM cliente WHERE usuario_id="+QString::number(r.ficha.id)).toInt(),0);
        auto audit=dato("SELECT CONCAT(antes,despues) FROM actividad_administrativa WHERE administrador_id="+QString::number(actor.usuarioId)+" ORDER BY id DESC LIMIT 1").toString();QVERIFY(!audit.contains(d.clave));QVERIFY(!audit.contains(r.folioEntregado));QVERIFY(!audit.contains("password_hash"));
    }
    void edicionPropiaAjenaYSinCambios(){
        ServicioAdministradores s(bd);auto consulta=s.consultar(actor,otro.usuarioId);QVERIFY(consulta.correcto());auto d=editarDatos(consulta.ficha);QVERIFY(!s.editar(actor,folio,otro.usuarioId,consulta.ficha.revision,d).correcto());d.clave=clave;d.confirmacion=clave;QVERIFY(!s.editar(actor,folio,otro.usuarioId,consulta.ficha.revision,d).correcto());
        d.nombre="Nuevo Nombre";d.clave="Cambio#28A";d.confirmacion=d.clave;QVERIFY(!s.editar(actor,{},otro.usuarioId,consulta.ficha.revision,d).correcto());QVERIFY(!s.editar(actor,folioOtro,otro.usuarioId,consulta.ficha.revision,d).correcto());auto r=s.editar(actor,folio,otro.usuarioId,consulta.ficha.revision,d);QVERIFY2(r.correcto(),qPrintable(r.error));QVERIFY(r.folioEntregado.isEmpty());QCOMPARE(dato("SELECT folio FROM administrador WHERE usuario_id="+QString::number(otro.usuarioId)).toString(),folioOtro);QVERIFY(!s.editar(actor,folio,otro.usuarioId,consulta.ficha.revision,d).correcto());QVERIFY(AccesoPruebas(bd).ingresar(d.correo,d.clave,folioOtro).correcto());QVERIFY(!AccesoPruebas(bd).ingresar(d.correo,clave,folioOtro).correcto());
        // La cuenta propia se edita sin folio; su contraseña pide la actual, y el folio no la sustituye.
        auto propio=s.consultar(actor,actor.usuarioId);QVERIFY(propio.correcto());d=editarDatos(propio.ficha);d.nombre="Nombre Propio";r=s.editar(actor,{},actor.usuarioId,propio.ficha.revision,d);QVERIFY2(r.correcto(),qPrintable(r.error));const auto vigente=r.ficha.revision;auto otraClave=d;otraClave.clave="Propia#28A";otraClave.confirmacion=otraClave.clave;QVERIFY(s.editar(actor,folio,actor.usuarioId,vigente,otraClave).error.contains("actual"));QVERIFY(!s.editar(actor,{},actor.usuarioId,vigente,otraClave,{},"Incorrecta#1").correcto());r=s.editar(actor,{},actor.usuarioId,vigente,otraClave,{},clave);QVERIFY2(r.correcto(),qPrintable(r.error));QVERIFY(AccesoPruebas(bd).ingresar(actor.correo,otraClave.clave,folio).correcto());otraClave.clave=otraClave.confirmacion=clave;QVERIFY(s.editar(actor,{},actor.usuarioId,r.ficha.revision,otraClave,{},"Propia#28A").correcto());QCOMPARE(dato("SELECT folio FROM administrador WHERE usuario_id="+QString::number(actor.usuarioId)).toString(),folio);ConexionBD c;QString error;QVERIFY(c.abrir(error));QCOMPARE(ServicioAdministradores(c.base()).consultar(actor,actor.usuarioId).ficha.nombre,d.nombre);
    }
    void cambioCorreoExigeCodigo(){
        ServicioAdministradores s(bd);AccesoPruebas acceso(bd);const auto antes=s.consultar(actor,otro.usuarioId).ficha;auto d=editarDatos(antes);const QString nuevo=datos().correo;d.correo=nuevo;const int n=eventos();
        auto guardar=[&](const QString &f,const CodigoCorreo &c){return s.editar(actor,f,otro.usuarioId,antes.revision,d,c);};
        QVERIFY(!guardar(folio,{}).correcto());QVERIFY(!acceso.iniciarCambioCorreo(cliente,otro.usuarioId,nuevo).requiereCodigo);
        auto r=acceso.iniciarCambioCorreo(actor,otro.usuarioId,nuevo);QVERIFY2(r.requiereCodigo,qPrintable(r.error));const CodigoCorreo codigo{r.codigo.id,CorreoSimulado::codigo(nuevo)};
        // Un folio equivocado no gasta el código.
        QVERIFY(!guardar("INCORRECTO",codigo).correcto());QVERIFY(!guardar(folio,{codigo.id,codigo.codigo=="000000"?"111111":"000000"}).correcto());QCOMPARE(eventos(),n);
        auto cambio=guardar(folio,codigo);QVERIFY2(cambio.correcto(),qPrintable(cambio.error));QCOMPARE(cambio.ficha.correo,nuevo);QCOMPARE(eventos(),n+1);QVERIFY(!guardar(folio,codigo).correcto());
        // En la cuenta propia hace falta la contraseña actual (ni el folio la sustituye) y se avisa al correo anterior.
        CorreoSimulado simulado;ServicioAdministradores conCorreo(bd,&simulado);const auto propia=s.consultar(actor,actor.usuarioId).ficha;auto mia=editarDatos(propia);mia.correo=datos().correo;
        for(const QString &mala:{QString(),QString("Incorrecta#1")})QVERIFY(!acceso.iniciarCambioCorreo(actor,actor.usuarioId,mia.correo,mala).requiereCodigo);
        r=acceso.iniciarCambioCorreo(actor,actor.usuarioId,mia.correo,clave);QVERIFY2(r.requiereCodigo,qPrintable(r.error));const CodigoCorreo suyo{r.codigo.id,CorreoSimulado::codigo(mia.correo)};
        for(const QString &mala:{QString(),QString("Incorrecta#1")})QVERIFY(conCorreo.editar(actor,folio,actor.usuarioId,propia.revision,mia,suyo,mala).error.contains("actual"));
        const int enviados=CorreoSimulado::enviados();cambio=conCorreo.editar(actor,{},actor.usuarioId,propia.revision,mia,suyo,clave);QVERIFY2(cambio.correcto(),qPrintable(cambio.error));QCOMPARE(CorreoSimulado::enviados(),enviados+1);QVERIFY(CorreoSimulado::codigo(propia.correo).isEmpty());actor.correo=mia.correo;
    }
    void revelacionConCodigoYFotoPropia(){
        ServicioAdministradores s(bd);AccesoPruebas acceso(bd);const int n=eventos();auto falso=cliente;falso.rol=Rol::Administrador;
        // Sin código no se revela, y solo un administrador vigente puede pedirlo.
        auto r=s.revelarPropio(actor,{});QVERIFY(!r.correcto());QVERIFY(r.folioEntregado.isEmpty());
        for(const auto &ajena:{cliente,falso,Sesion{}})QVERIFY(!acceso.iniciarRevelarFolio(ajena).requiereCodigo);
        // El código llega al correo guardado, aunque el de la sesión sea otro; pedirlo no entrega una sesión.
        auto vieja=actor;vieja.correo="anterior@example.com";const auto envio=acceso.iniciarRevelarFolio(vieja);QVERIFY2(envio.requiereCodigo,qPrintable(envio.error));QCOMPARE(envio.sesion.correo,actor.correo);QVERIFY(!envio.correcto());
        const CodigoCorreo codigo{envio.codigo.id,CorreoSimulado::codigo(actor.correo)},malo{codigo.id,codigo.codigo=="000000"?"111111":"000000"};
        r=s.revelarPropio(actor,malo);QVERIFY(!r.correcto());QVERIFY(r.folioEntregado.isEmpty());QVERIFY(!acceso.comprobarRevelarFolio(actor,malo.id,malo.codigo).error.isEmpty());
        // El código de una cuenta no sirve en otra, ni el de otro proceso para revelar.
        QVERIFY(!s.revelarPropio(otro,codigo).correcto());const auto ingreso=acceso.iniciarIngreso(actor.correo,clave,folio);QVERIFY(ingreso.requiereCodigo);QVERIFY(!s.revelarPropio(actor,{ingreso.codigo.id,CorreoSimulado::codigo(actor.correo)}).correcto());QCOMPARE(eventos(),n);
        // Comprobarlo no lo gasta; revelar sí: sirve una sola vez y queda registrado sin mostrar el folio.
        QVERIFY(acceso.comprobarRevelarFolio(actor,codigo.id,codigo.codigo).error.isEmpty());r=s.revelarPropio(actor,codigo);QVERIFY2(r.correcto(),qPrintable(r.error));QCOMPARE(r.folioEntregado,folio);QCOMPARE(eventos(),n+1);QVERIFY(!s.revelarPropio(actor,codigo).correcto());
        const auto evento=dato("SELECT CONCAT(accion,descripcion,antes,despues) FROM actividad_administrativa WHERE administrador_id="+QString::number(actor.usuarioId)+" ORDER BY id DESC LIMIT 1").toString();QVERIFY(evento.contains("REVELAR_FOLIO"));QVERIFY(!evento.contains(folio));
        // La foto propia tampoco pide folio.
        QImage foto(512,512,QImage::Format_ARGB32);foto.fill(Qt::blue);QVERIFY(!acceso.guardarFoto(falso,foto).correcto());auto guardado=acceso.guardarFoto(actor,foto);QVERIFY2(guardado.correcto(),qPrintable(guardado.error));QVERIFY(!acceso.guardarFoto(guardado.sesion,foto).correcto());QVERIFY(acceso.guardarFoto(guardado.sesion,{}).correcto());
    }
    void fallosAtomicos(){
        auto objetivo=alta();QVERIFY(objetivo.correcto());ServicioAdministradores s(bd);const auto antes=s.consultar(actor,objetivo.ficha.id);const int n=eventos(),usuarios=dato("SELECT COUNT(*) FROM usuario").toInt();Trigger t{bd};QSqlQuery q(bd);QVERIFY(q.exec("CREATE TRIGGER prueba_fallo_admin_evento BEFORE INSERT ON actividad_administrativa FOR EACH ROW BEGIN IF NEW.administrador_id="+QString::number(actor.usuarioId)+" THEN SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT='Prueba'; END IF; END"));auto nueva=s.crear(actor,folio,datos());QVERIFY(!nueva.correcto());QVERIFY(nueva.folioEntregado.isEmpty());QCOMPARE(dato("SELECT COUNT(*) FROM usuario").toInt(),usuarios);auto d=editarDatos(antes.ficha);d.nombre="Otro";QVERIFY(!s.editar(actor,folio,antes.ficha.id,antes.ficha.revision,d).correcto());QCOMPARE(s.consultar(actor,antes.ficha.id).ficha.revision,antes.ficha.revision);QVERIFY(!s.eliminar(actor,folio,antes.ficha.id).correcto());const auto envio=AccesoPruebas(bd).iniciarRevelarFolio(actor);QVERIFY(envio.requiereCodigo);const CodigoCorreo codigo{envio.codigo.id,CorreoSimulado::codigo(actor.correo)};auto revelado=s.revelarPropio(actor,codigo);QVERIFY(!revelado.correcto());QVERIFY(revelado.folioEntregado.isEmpty());/* Si no pudo registrarse, el código todavía sirve. */QVERIFY(AccesoPruebas(bd).comprobarRevelarFolio(actor,codigo.id,codigo.codigo).error.isEmpty());QImage foto(512,512,QImage::Format_ARGB32);foto.fill(Qt::green);QVERIFY(!ServicioAcceso(bd).guardarFoto(actor,foto).correcto());QVERIFY(dato("SELECT foto_ruta FROM usuario WHERE id="+QString::number(actor.usuarioId)).isNull());QCOMPARE(eventos(),n);
    }
    void eliminacionLogicaYUltimo(){
        ServicioAdministradores s(bd);auto objetivo=alta();QVERIFY(objetivo.correcto());const auto sesion=identidad(objetivo.ficha);QVERIFY(!s.eliminar(actor,folio,actor.usuarioId).correcto());QVERIFY(!s.eliminar(actor,folio,cliente.usuarioId).correcto());QVERIFY(s.eliminar(actor,folio,sesion.usuarioId).correcto());QVERIFY(!s.eliminar(actor,folio,sesion.usuarioId).correcto());QVERIFY(!s.listar(sesion).correcto());QVERIFY(!s.consultar(sesion,actor.usuarioId).correcto());QVERIFY(!AccesoPruebas(bd).iniciarRevelarFolio(sesion).requiereCodigo);QVERIFY(!AccesoPruebas(bd).ingresar(sesion.correo,clave,objetivo.folioEntregado).correcto());QVERIFY(!ServicioClientes(bd).listar(sesion).correcto());QCOMPARE(dato("SELECT COUNT(*) FROM usuario WHERE id="+QString::number(sesion.usuarioId)).toInt(),1);
        RestaurarAdmins restaurar{bd,{}};QSqlQuery q(bd);QVERIFY(q.exec("SELECT usuario_id FROM administrador WHERE eliminado_en IS NULL AND usuario_id<>"+QString::number(actor.usuarioId)));while(q.next())restaurar.ids.append(q.value(0).toInt());q.finish();for(int id:restaurar.ids)QVERIFY(q.exec("UPDATE administrador SET eliminado_en=NOW() WHERE usuario_id="+QString::number(id)));QCOMPARE(s.listar(actor).registros.size(),1);QVERIFY(!s.eliminar(actor,folio,actor.usuarioId).correcto());QVERIFY(!s.eliminar(otro,folioOtro,actor.usuarioId).correcto());
        // Revelar el folio ya no depende de que exista otro administrador.
        const auto envio=AccesoPruebas(bd).iniciarRevelarFolio(actor);QVERIFY2(envio.requiereCodigo,qPrintable(envio.error));QCOMPARE(s.revelarPropio(actor,{envio.codigo.id,CorreoSimulado::codigo(actor.correo)}).folioEntregado,folio);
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
                if(d->objectName()=="editorAdmin" && (paso==0 || paso==5)){if((d->findChild<QLineEdit*>("claveActualAdmin")!=nullptr)!=(modo==4))vencido=true;d->findChild<QLineEdit*>("nombreAdmin")->setText(modo==0?nuevos.nombre:modo==4?"Nombre Visible":"Cuenta Editada");if(modo==0){d->findChild<QLineEdit*>("paternoAdmin")->setText(nuevos.paterno);d->findChild<QLineEdit*>("maternoAdmin")->setText(nuevos.materno);d->findChild<QLineEdit*>("correoAdmin")->setText(nuevos.correo);d->findChild<QDateEdit*>("nacimientoAdmin")->setDate(nuevos.nacimiento);d->findChild<QLineEdit*>("claveAdmin")->setText(clave);d->findChild<QLineEdit*>("confirmacionAdmin")->setText(clave);}d->grab().save(QCoreApplication::applicationDirPath()+(modo==4?"/admin-editor-propio.png":"/admin-editor.png"));paso=1;pulsar(d->findChild<QPushButton*>("guardarAdmin"));}
                else if(d->objectName()=="autorizacionAdmin" && paso<=1){if(modo==2 || modo==4)vencido=true;d->findChild<QLineEdit*>("folioGestionAdmin")->setText(folio);paso=2;pulsar(boton(d,"Confirmar"));}
                else if(d->objectName()=="revelarFolio" && modo==2 && paso==0){paso=2;d->grab().save(QCoreApplication::applicationDirPath()+"/admin-revelar.png");d->findChild<QLineEdit*>("codigoVerificacion")->setText(CorreoSimulado::codigo(actor.correo));pulsar(d->findChild<QPushButton*>("primary"));}
                else if(d->objectName()=="entregaFolio" && paso==2){QString valor=d->findChild<QLineEdit*>("folioEntregado")->text();if(modo==0)folioCreado=valor;else if(valor!=folio)vencido=true;paso=3;d->accept();}
                else if(d->objectName()=="fichaAdmin" && paso==0){d->grab().save(QCoreApplication::applicationDirPath()+"/admin-ficha.png");if((modo==1 && d->findChild<QPushButton*>("fotoAdminPropia")) || (modo==4 && !d->findChild<QPushButton*>("fotoAdminPropia")))vencido=true;paso=5;pulsar(d->findChild<QPushButton*>("editarAdmin"));}
            });avanzar.start(30);accion->click();const int ultimo=modo==4?1:modo%2?2:3;QTRY_VERIFY_WITH_TIMEOUT(vencido || paso==ultimo,30000);avanzar.stop();limite.stop();QVERIFY(!vencido);QTRY_VERIFY_WITH_TIMEOUT(g->isEnabled(),10000);
            if(modo==0){auto login=AccesoPruebas(bd).ingresar(nuevos.correo,clave,folioCreado);QVERIFY(login.correcto());idCreado=login.sesion.usuarioId;}else if(modo==1)QCOMPARE(ServicioAdministradores(bd).consultar(actor,idCreado).ficha.nombre,QString("Cuenta Editada"));else if(modo==3)QVERIFY(!ServicioAdministradores(bd).consultar(actor,idCreado).correcto());else if(modo==4){bool saludo=false;for(auto *l:panel.findChildren<QLabel*>())if(l->text()=="Bienvenido, Nombre Visible")saludo=true;QVERIFY(saludo);}
        }
        // Volver sin escribir el código no revela nada; un fallo de conexión admite reintento.
        const int n=eventos();auto *revelar=g->findChild<QPushButton*>("revelarMiFolio");QString abierto;QTimer cancelar;connect(&cancelar,&QTimer::timeout,&cancelar,[&]{if(auto *d=qobject_cast<QDialog*>(QApplication::activeModalWidget())){abierto=d->objectName();d->reject();}});cancelar.start(30);revelar->click();QTRY_VERIFY_WITH_TIMEOUT(!abierto.isEmpty(),10000);cancelar.stop();QCOMPARE(abierto,QString("revelarFolio"));QCOMPARE(eventos(),n);
        struct Config {QByteArray anterior=qgetenv("FINANCIONANTI_CONFIG");~Config(){qputenv("FINANCIONANTI_CONFIG",anterior);}};
        {Config c;qputenv("FINANCIONANTI_CONFIG","configuracion_admin_inexistente.ini");g->recargar();QTRY_VERIFY_WITH_TIMEOUT(g->isEnabled(),10000);QVERIFY(g->findChild<QLabel*>("estadoAdmins")->text().contains("configuración"));QVERIFY(!g->findChild<QPushButton*>("agregarAdmin")->isEnabled());}g->recargar();QTRY_VERIFY_WITH_TIMEOUT(g->isEnabled(),10000);QVERIFY(g->findChild<QPushButton*>("agregarAdmin")->isEnabled());
    }
    void cleanupTestCase(){QThreadPool::globalInstance()->waitForDone();bd=QSqlDatabase();}
};
QTEST_MAIN(PruebasAdministradores)
#include "PruebasAdministradores.moc"
