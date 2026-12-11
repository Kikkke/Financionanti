#include "Acceso.h"
#include "EditarPerfil.h"
#include "ConexionBD.h"
#include "PantallaLogin.h"
#include "PantallaRegistro.h"
#include "VentanaAcceso.h"
#include "Tema.h"
#include "SelectorDesplegable.h"
#include "AccesoPruebas.h"
#include "PantallaRestablecer.h"
#include <QtTest>
#include <QApplication>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QSqlQuery>
#include <QSqlError>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QTextBrowser>
#include <QScrollBar>
#include <QDateEdit>
#include <QThreadPool>
#include <QLabel>
#include <QDialog>
#include <QInputDialog>
#include <memory>
#include <QStandardPaths>
#include <QFileInfo>

class PruebasAcceso : public QObject {
    Q_OBJECT
    ConexionBD conexion;
    QSqlDatabase bd;
    QJsonArray claves;
    QString correoNuevo;
    DatosRegistro datos() const {
        return {"José Luis","López","Muñoz",correoNuevo,"Ejemplo#29A","Ejemplo#29A",QDate(2000,2,29),true,true};
    }
    QVariant escalar(const QString &sql) {
        QSqlQuery q(bd); if(!q.exec(sql) || !q.next()) return {};
        return q.value(0);
    }
    QPushButton *boton(QWidget &w,const QString &texto) {
        for(auto *b:w.findChildren<QPushButton*>()) if(b->text()==texto)return b;
        return nullptr;
    }
private slots:
    void initTestCase() {
        QStandardPaths::setTestModeEnabled(true);
        qApp->setStyle(new EstiloSelectores);
        qApp->setStyleSheet(hojaEstilo());
        qRegisterMetaType<Sesion>();
        QString error;
        QVERIFY2(conexion.abrir(error),qPrintable(error));
        bd=conexion.base();
        QCOMPARE(bd.databaseName(),QString("financionantimex_pruebas_acceso_20261126"));
        // Los códigos pendientes de una ejecución interrumpida limitarían los envíos de esta.
        QVERIFY(QSqlQuery(bd).exec("DELETE FROM codigo_verificacion"));
        QFile f(QCoreApplication::applicationDirPath()+"/claves-prueba.local.json");
        QVERIFY(f.open(QIODevice::ReadOnly)); claves=QJsonDocument::fromJson(f.readAll()).array(); QCOMPARE(claves.size(),12);
        correoNuevo="registro"+QString::number(QDateTime::currentMSecsSinceEpoch())+"@example.com";
    }
    void esquemaYSemillas() {
        QCOMPARE(escalar("SELECT COUNT(*) FROM usuario").toInt(),12);
        QCOMPARE(escalar("SELECT COUNT(*) FROM cuota").toInt(),619);
        QCOMPARE(escalar("SELECT COUNT(*) FROM simulacion").toInt(),36);
        QCOMPARE(escalar("SELECT COUNT(*) FROM usuario WHERE terminos_version='1' AND terminos_aceptados_en IS NOT NULL").toInt(),12);
        QCOMPARE(escalar("SELECT COUNT(*) FROM information_schema.tables WHERE table_schema=DATABASE() AND engine='InnoDB'").toInt(),9);
        QSqlQuery q(bd); QVERIFY(q.exec("SELECT id,password_hash FROM usuario ORDER BY id"));
        QSet<QString> hashes;
        while(q.next()) {
            const auto clave=claves[q.value(0).toInt()-1].toString();
            QVERIFY(Validaciones::clave(clave).isEmpty());
            QVERIFY(Claves::verificar(clave,q.value(1).toString()));
            hashes.insert(q.value(1).toString());
        }
        QCOMPARE(hashes.size(),12);
    }
    void validaciones() {
        auto d=datos(); QVERIFY(Validaciones::registro(d).isEmpty());
        d.paterno=" "; QVERIFY(!Validaciones::registro(d).isEmpty());
        d=datos(); d.materno=""; QVERIFY(!Validaciones::registro(d).isEmpty());
        d=datos(); d.nombre="Ana7"; QVERIFY(!Validaciones::registro(d).isEmpty());
        d=datos(); d.correo="a..b@example.com"; QVERIFY(!Validaciones::registro(d).isEmpty());
        d=datos(); d.nacimiento=QDate::currentDate().addYears(-18); QVERIFY(Validaciones::registro(d).isEmpty());
        d.nacimiento=d.nacimiento.addDays(1); QVERIFY(!Validaciones::registro(d).isEmpty());
        d=datos(); d.nacimiento=QDate::currentDate().addDays(1); QVERIFY(!Validaciones::registro(d).isEmpty());
        d=datos(); d.lecturaCompleta=false; QVERIFY(!Validaciones::registro(d).isEmpty());
        d=datos(); d.aceptaTerminos=false; QVERIFY(!Validaciones::registro(d).isEmpty());
        d=datos(); d.confirmacion="Otra#99A"; QVERIFY(!Validaciones::registro(d).isEmpty());
        for(const QString &invalida:QStringList{"Ab1#abc","Ab1#abcdefghijkl","abcdefgh1#","ABCDEFGH1#","Abcdefgh##","Abcdefgh12","Abcd 12!"})
            QVERIFY(!Validaciones::clave(invalida).isEmpty());
        QVERIFY(Validaciones::clave("Ab1#abcd").isEmpty());
        QVERIFY(Validaciones::clave("Ab1#abcdefghijk").isEmpty());
    }
    void hashing() {
        auto a=Claves::proteger("Ejemplo#29A"), b=Claves::proteger("Ejemplo#29A");
        QVERIFY(a!=b); QVERIFY(Claves::verificar("Ejemplo#29A",a));
        QVERIFY(!Claves::verificar("Incorrecta#1",a));
        QVERIFY(!Claves::verificar("",{}));
        QVERIFY(!Claves::verificar("Ejemplo#29A","pbkdf2-sha256$9999999999$x$y"));
        QVERIFY(!Claves::verificar("Ejemplo#29A",a+"!"));
    }
    void accesoSemillas() {
        AccesoPruebas servicio(bd);
        QVERIFY(!servicio.ingresar("x' OR 1=1 --","Cualquier#1").correcto());
        for(int id=1;id<=12;++id) {
            QSqlQuery q(bd); q.prepare("SELECT correo,ultimo_acceso FROM usuario WHERE id=:id");q.bindValue(":id",id);
            QVERIFY(q.exec()); QVERIFY(q.next()); const auto correo=q.value(0).toString();const auto antes=q.value(1);q.finish();
            auto resultado=servicio.ingresar(correo,claves[id-1].toString());
            if(id<=5) {
                QVERIFY(resultado.requiereFolio); QVERIFY(!resultado.sesion.valida());
                QCOMPARE(escalar("SELECT ultimo_acceso FROM usuario WHERE id="+QString::number(id)),antes);
                QVERIFY(!servicio.ingresar(correo,claves[id-1].toString(),"NO_CORRESPONDE").correcto());
                q.prepare("SELECT folio FROM administrador WHERE usuario_id=:id");q.bindValue(":id",id);QVERIFY(q.exec());QVERIFY(q.next());
                const auto folio=q.value(0).toString(); q.finish();
                resultado=servicio.ingresar(correo.toUpper(),claves[id-1].toString(),folio);
                QVERIFY(resultado.correcto()); QCOMPARE(resultado.sesion.rol,Rol::Administrador);
            } else {
                QVERIFY2(resultado.correcto(),qPrintable(resultado.error));
                QCOMPARE(resultado.sesion.rol,Rol::Cliente);
                QCOMPARE(resultado.sesion.restringida,id==6);
                if(id==6) { QCOMPARE(resultado.sesion.motivo,QString("Inactividad")); QCOMPARE(escalar("SELECT ultimo_acceso FROM usuario WHERE id=6"),antes); }
            }
            QCOMPARE(resultado.sesion.usuarioId,id);
        }
    }
    void registroYPersistencia() {
        AccesoPruebas servicio(bd);
        auto r=servicio.registrar(datos()); QVERIFY2(r.correcto(),qPrintable(r.error));
        QCOMPARE(r.sesion.nombre,QString("José Luis")); QCOMPARE(r.sesion.materno,QString("Muñoz"));
        const auto id=QString::number(r.sesion.usuarioId);
        QCOMPARE(escalar("SELECT COUNT(*) FROM cliente WHERE usuario_id="+id).toInt(),1);
        QCOMPARE(escalar("SELECT terminos_version FROM usuario WHERE id="+id).toString(),VERSION_TERMINOS);
        auto d=datos();d.correo=d.correo.toUpper();QVERIFY(!servicio.registrar(d).correcto());
        d=datos();d.correo="lopez.garfias.enrique@gmail.com"; QVERIFY(!servicio.registrar(d).correcto());
        ConexionBD otra;QString error;QVERIFY(otra.abrir(error));
        AccesoPruebas nuevaConexion(otra.base());
        auto entrada=nuevaConexion.ingresar(correoNuevo,datos().clave);QVERIFY(entrada.correcto());QCOMPARE(entrada.sesion.usuarioId,r.sesion.usuarioId);
    }
    void rollbackYRolesInvalidos() {
        AccesoPruebas servicio(bd);
        const int antes=escalar("SELECT COUNT(*) FROM usuario").toInt();
        QSqlQuery q(bd);
        QVERIFY(q.exec("CREATE TRIGGER prueba_fallo_cliente BEFORE INSERT ON cliente FOR EACH ROW SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT='Prueba de rollback'"));
        auto d=datos();d.correo="rollback_"+correoNuevo;
        const auto r=servicio.registrar(d);
        QVERIFY(q.exec("DROP TRIGGER prueba_fallo_cliente"));
        QVERIFY(!r.correcto()); QCOMPARE(escalar("SELECT COUNT(*) FROM usuario").toInt(),antes);
        const QString hash=escalar("SELECT password_hash FROM usuario WHERE id=7").toString();
        QVERIFY(q.exec("UPDATE usuario SET password_hash=NULL WHERE id=7"));
        QVERIFY(!servicio.ingresar("luis.perez@example.com",claves[6].toString()).correcto());
        q.prepare("UPDATE usuario SET password_hash=:hash WHERE id=7");q.bindValue(":hash",hash);QVERIFY(q.exec());
        QVERIFY(q.exec("INSERT INTO administrador(usuario_id,folio) VALUES(7,'LUI110496AB12')"));
        QVERIFY(!servicio.ingresar("luis.perez@example.com",claves[6].toString()).correcto());
        QVERIFY(q.exec("DELETE FROM administrador WHERE usuario_id=7"));
        QVERIFY(q.exec("UPDATE administrador SET eliminado_en=NOW() WHERE usuario_id=2"));
        QVERIFY(!servicio.ingresar("pescador.velazquez.pedro@gmail.com",claves[1].toString()).correcto());
        QVERIFY(q.exec("UPDATE administrador SET eliminado_en=NULL WHERE usuario_id=2"));
    }
    void formularioRegistro() {
        VentanaAcceso ventana(bd);ventana.resize(1180,820);ventana.show();
        boton(*ventana.findChild<PantallaLogin*>(),"Crear cuenta")->click();
        auto &w=*ventana.findChild<PantallaRegistro*>();
        const QString correo="ui_"+correoNuevo, contar="SELECT COUNT(*) FROM usuario WHERE correo='"+correo+"'";
        w.findChild<QLineEdit*>("nombreRegistro")->setText("Ana María");
        w.findChild<QLineEdit*>("paternoRegistro")->setText("López");
        w.findChild<QLineEdit*>("maternoRegistro")->setText("Pérez");
        w.findChild<QLineEdit*>("correoRegistro")->setText(correo);
        w.findChild<QLineEdit*>("claveRegistro")->setText("Registro#25A");
        w.findChild<QLineEdit*>("confirmacionRegistro")->setText("Registro#25A");
        auto *casilla=w.findChild<QCheckBox*>("aceptarTerminos");
        QVERIFY(!casilla->isChecked()); QVERIFY(!boton(w,"Crear cuenta")->isEnabled());
        QTimer::singleShot(100,[](){if(auto *d=qobject_cast<QDialog*>(QApplication::activeModalWidget()))d->reject();});
        QTest::mouseClick(casilla,Qt::LeftButton); QVERIFY(!casilla->isChecked());
        QTimer::singleShot(200,[](){
            auto *d=qobject_cast<QDialog*>(QApplication::activeModalWidget());if(!d)return;
            auto *texto=d->findChild<QTextBrowser*>(); if(texto)texto->verticalScrollBar()->setValue(texto->verticalScrollBar()->maximum());
            for(auto *b:d->findChildren<QPushButton*>())if(b->text()=="Volver al registro" && b->isEnabled())b->click();
        });
        boton(w,"Leer términos y condiciones")->click();
        QVERIFY(!casilla->isChecked());
        QTest::mouseClick(casilla,Qt::LeftButton); QVERIFY(casilla->isChecked());
        boton(w,"Crear cuenta")->click();QVERIFY(!w.isEnabled());
        QVERIFY(esperarPantallaCodigo(ventana));
        QCOMPARE(escalar(contar).toInt(),0);
        // «Volver» conserva el formulario, y el código que ya se envió sigue sirviendo.
        auto *pantalla=ventana.findChild<PantallaCodigo*>();const int enviados=CorreoSimulado::enviados();
        boton(*pantalla,"Volver")->click();QVERIFY(w.isVisible());
        QVERIFY(casilla->isChecked());QCOMPARE(w.findChild<QLineEdit*>("nombreRegistro")->text(),QString("Ana María"));
        boton(w,"Crear cuenta")->click();QVERIFY(esperarPantallaCodigo(ventana));
        QCOMPARE(CorreoSimulado::enviados(),enviados);
        QVERIFY(pantalla->findChild<QLabel*>("passwordHint")->text().contains("sigue siendo válido"));
        QVERIFY(completarCodigo(ventana,correo));
        QTRY_VERIFY_WITH_TIMEOUT(boton(ventana,"Cerrar sesión")!=nullptr,30000);
        QCOMPARE(escalar(contar).toInt(),1);
        QVERIFY(!casilla->isChecked()); QVERIFY(w.findChild<QLineEdit*>("claveRegistro")->text().isEmpty());
    }
    void navegacionYSesion() {
        VentanaAcceso w(bd);w.show();QTest::qWait(200);
        w.grab().save(QCoreApplication::applicationDirPath()+"/login-verificado.png");
        auto *login=w.findChild<PantallaLogin*>();QVERIFY(login);
        login->findChild<QLineEdit*>("correoLogin")->setText(correoNuevo);
        login->findChild<QLineEdit*>("claveLogin")->setText(datos().clave);
        boton(*login,"Iniciar sesión")->click();
        QVERIFY(completarCodigo(w,correoNuevo));
        QTRY_VERIFY_WITH_TIMEOUT(boton(w,"Cerrar sesión")!=nullptr,30000);
        bool identidad=false;for(auto *l:w.findChildren<QLabel*>())if(l->text()=="Bienvenido, José Luis")identidad=true;QVERIFY(identidad);
        QTRY_VERIFY_WITH_TIMEOUT(boton(w,"Cerrar sesión")->isEnabled(),15000);
        boton(w,"Cerrar sesión")->click();
        QTRY_VERIFY_WITH_TIMEOUT(login->isVisible(),15000);QTRY_VERIFY_WITH_TIMEOUT(!boton(w,"Cerrar sesión"),15000);
        QVERIFY(login->findChild<QLineEdit*>("claveLogin")->text().isEmpty());
        login->findChild<QLineEdit*>("correoLogin")->setText("ana.lopez@example.com");
        login->findChild<QLineEdit*>("claveLogin")->setText(claves[5].toString());
        boton(*login,"Iniciar sesión")->click();
        QVERIFY(completarCodigo(w,"ana.lopez@example.com"));
        QTRY_VERIFY_WITH_TIMEOUT(boton(w,"Cerrar sesión")!=nullptr,30000);
        QVERIFY(!boton(w,"Inicio · Simulador"));
        w.grab().save(QCoreApplication::applicationDirPath()+"/restringida-verificada.png");
        QTRY_VERIFY_WITH_TIMEOUT(boton(w,"Cerrar sesión")->isEnabled(),15000);
        boton(w,"Cerrar sesión")->click();
        QTRY_VERIFY_WITH_TIMEOUT(login->isVisible(),15000);
    }
    // El primer paso nunca entrega una sesión ni crea una cuenta, y el segundo exige el código.
    void registroExigeCodigo() {
        CorreoSimulado correo;ServicioAcceso servicio(bd,&correo);
        auto d=datos();d.correo="exige"+correoNuevo;
        const QString contar="SELECT COUNT(*) FROM usuario WHERE correo='"+d.correo+"'";
        const auto r=servicio.iniciarRegistro(d);
        QVERIFY2(r.requiereCodigo,qPrintable(r.error));QVERIFY(!r.correcto());QVERIFY(!r.sesion.valida());
        const QString codigo=CorreoSimulado::codigo(d.correo);QCOMPARE(codigo.size(),6);
        QVERIFY(!servicio.registrar(d,0,codigo).correcto());
        QVERIFY(!servicio.registrar(d,r.codigo.id,codigo=="000000"?"111111":"000000").correcto());
        QVERIFY(!servicio.registrar(d,r.codigo.id,{}).correcto());
        auto otro=d;otro.correo="otro"+d.correo;QVERIFY(!servicio.registrar(otro,r.codigo.id,codigo).correcto());
        QVERIFY(!ServicioAcceso(bd).registrar(d,r.codigo.id,codigo).correcto());
        QCOMPARE(escalar(contar).toInt(),0);
        QVERIFY(servicio.registrar(d,r.codigo.id,codigo).correcto());QCOMPARE(escalar(contar).toInt(),1);
        // Con la cuenta creada no se envían más códigos de registro a ese correo.
        const int enviados=CorreoSimulado::enviados();
        QVERIFY(servicio.iniciarRegistro(d).error.contains("ya está registrado"));QCOMPARE(CorreoSimulado::enviados(),enviados);
        auto invalido=d;invalido.correo="nuevo"+d.correo;invalido.aceptaTerminos=false;
        QVERIFY(!servicio.iniciarRegistro(invalido).requiereCodigo);QCOMPARE(CorreoSimulado::enviados(),enviados);
    }
    void ingresoExigeCodigo() {
        CorreoSimulado correo;ServicioAcceso servicio(bd,&correo);
        const QString acceso="SELECT ultimo_acceso FROM usuario WHERE correo='"+correoNuevo+"'", clave=datos().clave;
        QSqlQuery q(bd);QVERIFY(q.exec("UPDATE usuario SET ultimo_acceso='2020-01-01 00:00:00' WHERE correo='"+correoNuevo+"'"));
        const auto antes=escalar(acceso);const int enviados=CorreoSimulado::enviados();
        // Sin credenciales correctas no se envía nada.
        QVERIFY(!servicio.iniciarIngreso(correoNuevo,"Incorrecta#1").requiereCodigo);
        QVERIFY(!servicio.iniciarIngreso("nadie_"+correoNuevo,clave).requiereCodigo);
        const auto admin=servicio.iniciarIngreso("pescador.velazquez.pedro@gmail.com",claves[1].toString());
        QVERIFY(admin.requiereFolio);QVERIFY(!admin.requiereCodigo);QCOMPARE(CorreoSimulado::enviados(),enviados);
        const auto r=servicio.iniciarIngreso(correoNuevo.toUpper(),clave);
        QVERIFY2(r.requiereCodigo,qPrintable(r.error));QVERIFY(!r.correcto());QVERIFY(!r.sesion.valida());QCOMPARE(CorreoSimulado::enviados(),enviados+1);
        const QString codigo=CorreoSimulado::codigo(correoNuevo);
        QVERIFY(!servicio.ingresar(correoNuevo,clave,{},0,codigo).correcto());
        QVERIFY(!servicio.ingresar(correoNuevo,clave,{},r.codigo.id,codigo=="000000"?"111111":"000000").correcto());
        QVERIFY(!servicio.ingresar("luis.perez@example.com",claves[6].toString(),{},r.codigo.id,codigo).correcto());
        QVERIFY(!ServicioAcceso(bd).iniciarIngreso(correoNuevo,clave).requiereCodigo);
        QCOMPARE(escalar(acceso),antes);
        const auto entrada=servicio.ingresar(correoNuevo,clave,{},r.codigo.id,codigo);
        QVERIFY2(entrada.correcto(),qPrintable(entrada.error));QVERIFY(escalar(acceso)!=antes);
        QVERIFY(!servicio.ingresar(correoNuevo,clave,{},r.codigo.id,codigo).correcto());
        // El código no basta: la contraseña se vuelve a comprobar al final.
        const auto otra=servicio.iniciarIngreso(correoNuevo,clave);QVERIFY(otra.requiereCodigo);
        QVERIFY(!servicio.ingresar(correoNuevo,"Incorrecta#1",{},otra.codigo.id,CorreoSimulado::codigo(correoNuevo)).correcto());
        CorreoSimulado::fallarCon("Sin internet.");
        const auto sinRed=servicio.iniciarIngreso(correoNuevo,clave);CorreoSimulado::fallarCon({});
        QVERIFY(!sinRed.requiereCodigo);QCOMPARE(sinRed.error,QString("Sin internet."));
    }
    void pantallaCodigo() {
        VentanaAcceso w(bd);w.resize(1180,820);w.show();
        auto *login=w.findChild<PantallaLogin*>();auto *pantalla=w.findChild<PantallaCodigo*>();QVERIFY(login && pantalla);
        auto *campo=pantalla->findChild<QLineEdit*>("codigoVerificacion");auto *aviso=pantalla->findChild<QLabel*>("passwordHint");
        auto *reenviar=pantalla->findChild<QPushButton*>("reenviarCodigo");
        auto enviar=[&]() {
            login->findChild<QLineEdit*>("correoLogin")->setText(correoNuevo);
            login->findChild<QLineEdit*>("claveLogin")->setText(datos().clave);
            boton(*login,"Iniciar sesión")->click();
        };
        // Si el correo no sale, se queda en el inicio de sesión con la explicación.
        CorreoSimulado::fallarCon("No se pudo contactar al servidor de correo.");enviar();
        QTRY_VERIFY_WITH_TIMEOUT(login->isEnabled() && login->findChild<QLabel*>("passwordHint")->text().contains("servidor de correo"),30000);
        CorreoSimulado::fallarCon({});QVERIFY(login->isVisible());
        enviar();QVERIFY(esperarPantallaCodigo(w));
        QVERIFY(login->findChild<QLineEdit*>("claveLogin")->text().isEmpty());
        QCOMPARE(pantalla->findChild<QLabel*>("correoCodigo")->text(),correoNuevo);
        QVERIFY(!reenviar->isEnabled());QVERIFY(reenviar->text().startsWith("Reenviar código en"));
        QTRY_VERIFY_WITH_TIMEOUT(campo->hasFocus() || !w.isActiveWindow(),3000);
        const QString carpeta=QCoreApplication::applicationDirPath()+"/codigo-"+QString::number(qRound(w.devicePixelRatioF()*100));
        w.grab().save(carpeta+"-inicial.png");
        campo->setText(" 12a 34-5678 ");QCOMPARE(campo->text(),QString("123456"));
        campo->setText("123");QTest::keyClick(campo,Qt::Key_Return);QVERIFY(pantalla->isEnabled());QVERIFY(aviso->text().contains("6 dígitos"));
        const QString bueno=CorreoSimulado::codigo(correoNuevo);
        campo->setText(bueno=="000000"?"111111":"000000");QTest::keyClick(campo,Qt::Key_Return);QVERIFY(!pantalla->isEnabled());
        QTRY_VERIFY_WITH_TIMEOUT(pantalla->isEnabled(),30000);
        QVERIFY(aviso->text().contains("incorrecto"));QVERIFY(campo->text().isEmpty());QVERIFY(!boton(w,"Cerrar sesión"));
        campo->setText("482915");w.resize(920,700);QTest::qWait(400);w.grab().save(carpeta+"-error-920.png");w.resize(1180,820);
        // Al volver se pide otra vez la contraseña, pero el mismo código sigue sirviendo.
        boton(*pantalla,"Volver")->click();QVERIFY(login->isVisible());QVERIFY(campo->text().isEmpty());
        QCOMPARE(login->findChild<QLineEdit*>("correoLogin")->text(),correoNuevo);
        enviar();QVERIFY(esperarPantallaCodigo(w));QVERIFY(aviso->text().contains("sigue siendo válido"));
        QCOMPARE(CorreoSimulado::codigo(correoNuevo),bueno);
        // Pasado el minuto, «Reenviar» manda otro y el anterior deja de servir.
        QSqlQuery q(bd);QVERIFY(q.exec("UPDATE codigo_verificacion SET creado_en=creado_en - INTERVAL 61 SECOND WHERE correo='"+correoNuevo+"'"));
        const int enviados=CorreoSimulado::enviados();
        boton(*pantalla,"Volver")->click();enviar();QVERIFY(esperarPantallaCodigo(w));QCOMPARE(CorreoSimulado::enviados(),enviados+1);
        QVERIFY(q.exec("UPDATE codigo_verificacion SET creado_en=creado_en - INTERVAL 61 SECOND WHERE correo='"+correoNuevo+"'"));
        reenviar->setEnabled(true);reenviar->click();QTRY_VERIFY_WITH_TIMEOUT(pantalla->isEnabled(),30000);
        QVERIFY(aviso->text().contains("código nuevo"));QCOMPARE(CorreoSimulado::enviados(),enviados+2);QVERIFY(!reenviar->isEnabled());
        QVERIFY(completarCodigo(w,correoNuevo));
        QTRY_VERIFY_WITH_TIMEOUT(boton(w,"Cerrar sesión")!=nullptr,30000);
        QVERIFY(campo->text().isEmpty());
        QTRY_VERIFY_WITH_TIMEOUT(boton(w,"Cerrar sesión")->isEnabled(),15000);
    }
    void restablecerClave() {
        AccesoPruebas servicio(bd);
        auto d=datos();d.correo="olvido"+correoNuevo;QVERIFY(servicio.registrar(d).correcto());
        const QString nueva="Distinta#37B", hashSql="SELECT password_hash FROM usuario WHERE correo='"+d.correo+"'";
        const auto hash=escalar(hashSql);
        // Un correo sin cuenta recibe la misma respuesta, pero no se le envía nada.
        const int enviados=CorreoSimulado::enviados();
        const QString nadie="nadie"+correoNuevo;
        const auto falsa=servicio.iniciarRestablecer(nadie);
        QVERIFY(falsa.requiereCodigo);QVERIFY(falsa.error.isEmpty());QVERIFY(falsa.codigo.id>0);QCOMPARE(CorreoSimulado::enviados(),enviados);
        const auto real=servicio.iniciarRestablecer("  "+d.correo.toUpper()+" ");
        QVERIFY2(real.requiereCodigo,qPrintable(real.error));QVERIFY(!real.sesion.valida());QCOMPARE(CorreoSimulado::enviados(),enviados+1);
        QCOMPARE(real.codigo.esperaSegundos,falsa.codigo.esperaSegundos);
        const QString codigo=CorreoSimulado::codigo(d.correo), malo=codigo=="000000"?"111111":"000000";
        QCOMPARE(servicio.comprobarRestablecer(nadie,falsa.codigo.id,malo).error.contains("4 intentos"),true);
        QCOMPARE(servicio.comprobarRestablecer(d.correo,real.codigo.id,malo).error.contains("4 intentos"),true);
        QVERIFY(servicio.iniciarRestablecer(nadie).codigo.yaEnviado);QVERIFY(servicio.iniciarRestablecer(d.correo).codigo.yaEnviado);
        QVERIFY(!servicio.iniciarRestablecer("sin-arroba").requiereCodigo);
        // Ni sin el código, ni con uno de otro proceso o de otra cuenta se cambia la contraseña.
        QVERIFY(!servicio.restablecer(d.correo,real.codigo.id,malo,nueva,nueva).error.isEmpty());
        QVERIFY(!servicio.restablecer(d.correo,0,codigo,nueva,nueva).error.isEmpty());
        QVERIFY(!servicio.restablecer(correoNuevo,real.codigo.id,codigo,nueva,nueva).error.isEmpty());
        const auto entrada=servicio.iniciarIngreso(d.correo,d.clave);QVERIFY(entrada.requiereCodigo);
        QVERIFY(!servicio.restablecer(d.correo,entrada.codigo.id,CorreoSimulado::codigo(d.correo),nueva,nueva).error.isEmpty());
        QVERIFY(!ServicioAcceso(bd).restablecer(d.correo,real.codigo.id,codigo,nueva,nueva).error.isEmpty());
        // Revisar el código o equivocarse en la contraseña no lo gasta.
        QVERIFY(servicio.comprobarRestablecer(d.correo,real.codigo.id,codigo).error.isEmpty());
        QVERIFY(servicio.restablecer(d.correo,real.codigo.id,codigo,"corta","corta").error.contains("entre 8 y 15"));
        QVERIFY(servicio.restablecer(d.correo,real.codigo.id,codigo,nueva,nueva+"x").error.contains("no coinciden"));
        QVERIFY(servicio.restablecer(d.correo,real.codigo.id,codigo,d.clave,d.clave).error.contains("diferente"));
        QCOMPARE(escalar(hashSql),hash);
        const auto acceso=escalar("SELECT ultimo_acceso FROM usuario WHERE correo='"+d.correo+"'");
        const auto cambio=servicio.restablecer(d.correo,real.codigo.id,codigo,nueva,nueva);
        QVERIFY2(cambio.error.isEmpty(),qPrintable(cambio.error));QVERIFY(!cambio.correcto());
        QCOMPARE(escalar("SELECT ultimo_acceso FROM usuario WHERE correo='"+d.correo+"'"),acceso);
        QVERIFY(!servicio.restablecer(d.correo,real.codigo.id,codigo,"Tercera#41C","Tercera#41C").error.isEmpty());
        QVERIFY(!servicio.iniciarIngreso(d.correo,d.clave).requiereCodigo);
        // El inicio de sesión que esperaba su código con la contraseña anterior ya no entra.
        QVERIFY(!static_cast<ServicioAcceso&>(servicio).ingresar(d.correo,d.clave,{},entrada.codigo.id,CorreoSimulado::codigo(d.correo)).correcto());
        QVERIFY(servicio.ingresar(d.correo,nueva).correcto());
        // Administradores dados de baja: igual que un correo sin cuenta.
        QSqlQuery q(bd);struct Alta {QSqlDatabase bd;~Alta(){QSqlQuery(bd).exec("UPDATE administrador SET eliminado_en=NULL WHERE usuario_id=5");}} alta{bd};
        QVERIFY(escalar("SELECT eliminado_en FROM administrador WHERE usuario_id=5").isNull());
        QVERIFY(q.exec("UPDATE administrador SET eliminado_en=NOW() WHERE usuario_id=5"));
        const int antes=CorreoSimulado::enviados();
        QVERIFY(servicio.iniciarRestablecer(escalar("SELECT correo FROM usuario WHERE id=5").toString()).requiereCodigo);
        QCOMPARE(CorreoSimulado::enviados(),antes);
    }
    void pantallaRestablecer() {
        AccesoPruebas servicio(bd);
        auto d=datos();d.correo="pantalla"+correoNuevo;QVERIFY(servicio.registrar(d).correcto());
        VentanaAcceso w(bd);w.resize(1180,820);w.show();QTest::qWait(200);
        auto *login=w.findChild<PantallaLogin*>();auto *pantalla=w.findChild<PantallaRestablecer*>();auto *codigo=w.findChild<PantallaCodigo*>();
        QVERIFY(login && pantalla && codigo);
        const QString carpeta=QCoreApplication::applicationDirPath()+"/restablecer-"+QString::number(qRound(w.devicePixelRatioF()*100));
        auto foto=[&](const QString &nombre){w.grab().save(carpeta+"-"+nombre+".png");w.resize(920,700);QTest::qWait(150);w.grab().save(carpeta+"-"+nombre+"-920.png");w.resize(1180,820);QTest::qWait(50);};
        auto *correo=pantalla->findChild<QLineEdit*>("correoRestablecer");
        auto *clave=pantalla->findChild<QLineEdit*>("claveNueva");auto *confirmacion=pantalla->findChild<QLineEdit*>("confirmacionNueva");
        auto avisos=[&](){QString t;for(auto *l:pantalla->findChildren<QLabel*>("passwordHint"))t+=l->text();return t;};
        foto("login");
        boton(*login,"¿Olvidaste tu contraseña?")->click();QVERIFY(correo->isVisible());QVERIFY(correo->text().isEmpty());
        boton(*pantalla,"Volver al inicio de sesión")->click();QVERIFY(login->isVisible());
        // El correo escrito en el inicio de sesión pasa a la pantalla.
        login->findChild<QLineEdit*>("correoLogin")->setText(d.correo);
        login->findChild<QLineEdit*>("claveLogin")->setText("escrita");
        boton(*login,"¿Olvidaste tu contraseña?")->click();QCOMPARE(correo->text(),d.correo);
        QVERIFY(login->findChild<QLineEdit*>("claveLogin")->text().isEmpty());
        foto("correo");
        correo->setText("sin-arroba");boton(*pantalla,"Enviar código")->click();QVERIFY(pantalla->isEnabled());QVERIFY(avisos().contains("correo válido"));
        CorreoSimulado::fallarCon("Sin internet.");correo->setText(d.correo);QTest::keyClick(correo,Qt::Key_Return);
        QTRY_VERIFY_WITH_TIMEOUT(pantalla->isEnabled() && avisos().contains("Sin internet"),30000);CorreoSimulado::fallarCon({});
        // Un correo sin cuenta también llega a la pantalla del código.
        correo->setText("fantasma"+correoNuevo);boton(*pantalla,"Enviar código")->click();QVERIFY(esperarPantallaCodigo(w));
        boton(*codigo,"Volver")->click();QVERIFY(correo->isVisible());
        correo->setText(d.correo);boton(*pantalla,"Enviar código")->click();QVERIFY(esperarPantallaCodigo(w));
        foto("codigo");
        QVERIFY(completarCodigo(w,d.correo));
        QTRY_VERIFY_WITH_TIMEOUT(clave->isVisible(),30000);QVERIFY(!boton(w,"Cerrar sesión"));
        QVERIFY(codigo->findChild<QLineEdit*>("codigoVerificacion")->text().isEmpty());
        clave->setText("corta");boton(*pantalla,"Guardar contraseña")->click();QVERIFY(pantalla->isEnabled());QVERIFY(avisos().contains("entre 8 y 15"));
        clave->setText("Distinta#37B");confirmacion->setText("Otra#37Bxx");foto("clave");
        boton(*pantalla,"Guardar contraseña")->click();QVERIFY(pantalla->isEnabled());QVERIFY(avisos().contains("no coinciden"));
        clave->setText(d.clave);confirmacion->setText(d.clave);boton(*pantalla,"Guardar contraseña")->click();
        QTRY_VERIFY_WITH_TIMEOUT(pantalla->isEnabled() && avisos().contains("diferente"),30000);QVERIFY(clave->isVisible());
        clave->setText("Distinta#37B");confirmacion->setText("Distinta#37B");QTest::keyClick(confirmacion,Qt::Key_Return);
        QTRY_VERIFY_WITH_TIMEOUT(login->isVisible(),30000);QTest::qWait(400);
        w.grab().save(carpeta+"-listo.png");
        QVERIFY(w.findChild<QFrame*>("avisoBreve"));QCOMPARE(login->findChild<QLineEdit*>("correoLogin")->text(),d.correo);
        QVERIFY(clave->text().isEmpty() && confirmacion->text().isEmpty() && correo->text().isEmpty());
        login->findChild<QLineEdit*>("claveLogin")->setText("Distinta#37B");boton(*login,"Iniciar sesión")->click();
        QVERIFY(completarCodigo(w,d.correo));
        QTRY_VERIFY_WITH_TIMEOUT(boton(w,"Cerrar sesión")!=nullptr,30000);
        QTRY_VERIFY_WITH_TIMEOUT(boton(w,"Cerrar sesión")->isEnabled(),15000);
    }
    void folioCancelacionYAccesoAdmin() {
        VentanaAcceso w(bd);w.show();
        auto *login=w.findChild<PantallaLogin*>();
        const auto antes=escalar("SELECT ultimo_acceso FROM usuario WHERE id=2");
        QTimer respuesta;respuesta.setInterval(50);
        bool cancelar=true;QString folio="AJENO";
        connect(&respuesta,&QTimer::timeout,&w,[&]() {
            if(auto *d=qobject_cast<QInputDialog*>(QApplication::activeModalWidget())) {
                respuesta.stop();
                if(cancelar)d->reject();else {d->setTextValue(folio);d->accept();}
            }
        });
        auto enviar=[&]() {
            login->findChild<QLineEdit*>("correoLogin")->setText("pescador.velazquez.pedro@gmail.com");
            login->findChild<QLineEdit*>("claveLogin")->setText(claves[1].toString());
            respuesta.start();boton(*login,"Iniciar sesión")->click();
        };
        enviar();
        QTRY_VERIFY_WITH_TIMEOUT(!respuesta.isActive(),30000);
        QTRY_VERIFY_WITH_TIMEOUT(login->isVisible(),15000);QTRY_VERIFY_WITH_TIMEOUT(!boton(w,"Cerrar sesión"),15000);
        QCOMPARE(escalar("SELECT ultimo_acceso FROM usuario WHERE id=2"),antes);
        cancelar=false;enviar();
        QTRY_VERIFY_WITH_TIMEOUT(!respuesta.isActive(),30000);
        QTRY_VERIFY_WITH_TIMEOUT(login->isEnabled(),30000);
        QTRY_VERIFY_WITH_TIMEOUT(login->isVisible(),15000);QTRY_VERIFY_WITH_TIMEOUT(!boton(w,"Cerrar sesión"),15000);
        QCOMPARE(escalar("SELECT ultimo_acceso FROM usuario WHERE id=2"),antes);
        folio=escalar("SELECT folio FROM administrador WHERE usuario_id=2").toString();enviar();
        QVERIFY(completarCodigo(w,"pescador.velazquez.pedro@gmail.com"));
        QTRY_VERIFY_WITH_TIMEOUT(boton(w,"Cerrar sesión")!=nullptr,30000);
        bool pedro=false;for(auto *l:w.findChildren<QLabel*>())if(l->text()=="Bienvenido, Pedro")pedro=true;QVERIFY(pedro);
        QVERIFY(!boton(w,"Inicio · Simulador"));
        w.grab().save(QCoreApplication::applicationDirPath()+"/admin-verificado.png");
        QTRY_VERIFY_WITH_TIMEOUT(boton(w,"Cerrar sesión")->isEnabled(),15000);
        boton(w,"Cerrar sesión")->click();
        QTRY_VERIFY_WITH_TIMEOUT(login->isVisible(),15000);QTRY_VERIFY_WITH_TIMEOUT(!boton(w,"Cerrar sesión"),15000);
        boton(*login,"Crear cuenta")->click();QTest::qWait(100);
        w.grab().save(QCoreApplication::applicationDirPath()+"/registro-verificado.png");
    }
    void perfilPersistente() {
        AccesoPruebas servicio(bd);
        auto d=datos();d.correo="perfil"+QString::number(QDateTime::currentMSecsSinceEpoch())+"@example.com";
        auto alta=servicio.registrar(d);QVERIFY2(alta.correcto(),qPrintable(alta.error));
        auto sesion=alta.sesion;const auto original=d;
        d.clave.clear();d.confirmacion.clear();
        QVERIFY(!servicio.actualizarPerfil(sesion,d,{}).correcto());
        d.nombre=QString(41,'A');QVERIFY(!servicio.actualizarPerfil(sesion,d,{}).correcto());
        d.nombre="José7";QVERIFY(!servicio.actualizarPerfil(sesion,d,{}).correcto());
        d.nombre="José";d.paterno=" ";QVERIFY(!servicio.actualizarPerfil(sesion,d,{}).correcto());
        d.paterno=original.paterno;d.correo="incorrecto";QVERIFY(!servicio.actualizarPerfil(sesion,d,{}).correcto());
        d.correo="lopez.garfias.enrique@gmail.com";QVERIFY(!servicio.actualizarPerfil(sesion,d,{}).correcto());
        d.correo=original.correo;d.nacimiento=QDate::currentDate();QVERIFY(!servicio.actualizarPerfil(sesion,d,{}).correcto());
        d.nacimiento=original.nacimiento;d.clave=original.clave;d.confirmacion=d.clave;
        QVERIFY(!servicio.actualizarPerfil(sesion,d,original.clave).correcto());
        d.clave="Nueva#34Ab";d.confirmacion=d.clave;
        QVERIFY(!servicio.actualizarPerfil(sesion,d,"Incorrecta1#").correcto());
        auto cambio=servicio.actualizarPerfil(sesion,d,original.clave);QVERIFY2(cambio.correcto(),qPrintable(cambio.error));
        QVERIFY(!servicio.ingresar(d.correo,original.clave).correcto());
        ConexionBD otra;QString error;QVERIFY(otra.abrir(error));AccesoPruebas lectura(otra.base());
        auto entrada=lectura.ingresar(d.correo,d.clave);QVERIFY(entrada.correcto());QCOMPARE(entrada.sesion.nombre,QString("José"));
        QImage foto(512,512,QImage::Format_ARGB32);foto.fill(Qt::red);
        auto imagen=servicio.guardarFoto(entrada.sesion,foto);QVERIFY2(imagen.correcto(),qPrintable(imagen.error));
        QVERIFY(QFileInfo::exists(imagen.sesion.fotoRuta));
        QCOMPARE(lectura.ingresar(d.correo,d.clave).sesion.fotoRuta,imagen.sesion.fotoRuta);
        QVERIFY(!servicio.guardarFoto(imagen.sesion,foto).correcto());
        QVERIFY(!servicio.guardarFoto(imagen.sesion,QImage(10,10,QImage::Format_RGB32)).correcto());
        auto quitar=servicio.guardarFoto(imagen.sesion,{});QVERIFY(quitar.correcto());QVERIFY(quitar.sesion.fotoRuta.isEmpty());
        QVERIFY(!QFileInfo::exists(imagen.sesion.fotoRuta));
        QVERIFY(lectura.ingresar(d.correo,d.clave).sesion.fotoRuta.isEmpty());
        auto invalida=sesion;invalida.rol=Rol::Administrador;
        QVERIFY(!servicio.guardarFoto(invalida,foto).correcto());
        invalida=sesion;invalida.restringida=true;
        QVERIFY(!servicio.actualizarPerfil(invalida,d,d.clave).correcto());
    }
    void cambioCorreoExigeCodigo() {
        AccesoPruebas servicio(bd);
        const QString base="cambio"+QString::number(QDateTime::currentMSecsSinceEpoch());
        auto d=datos();d.correo=base+"@example.com";
        const auto sesion=servicio.registrar(d).sesion;QVERIFY(sesion.valida());
        const QString viejo=d.correo,nuevo=base+".nuevo@example.com",id=QString::number(sesion.usuarioId);
        auto correoGuardado=[&]{return escalar("SELECT correo FROM usuario WHERE id="+id).toString();};
        const int enviados=CorreoSimulado::enviados();
        // No se envía nada si el correo está ocupado, es inválido o es de otra cuenta.
        QVERIFY(!servicio.iniciarCambioCorreo(sesion,sesion.usuarioId,"pescador.velazquez.pedro@gmail.com","Ejemplo#29A").requiereCodigo);
        QVERIFY(!servicio.iniciarCambioCorreo(sesion,sesion.usuarioId,"incorrecto","Ejemplo#29A").requiereCodigo);
        QVERIFY(!servicio.iniciarCambioCorreo(sesion,sesion.usuarioId+1,nuevo,"Ejemplo#29A").requiereCodigo);
        // Tampoco sin la contraseña actual: una sesión abierta no basta.
        for(const QString &mala:{QString(),QString("Incorrecta1#")})QVERIFY(servicio.iniciarCambioCorreo(sesion,sesion.usuarioId,nuevo,mala).error.contains("contraseña actual"));
        QCOMPARE(CorreoSimulado::enviados(),enviados);
        const auto r=servicio.iniciarCambioCorreo(sesion,sesion.usuarioId,nuevo,"Ejemplo#29A");QVERIFY2(r.requiereCodigo,qPrintable(r.error));
        const QString codigo=CorreoSimulado::codigo(nuevo);QCOMPARE(codigo.size(),6);
        // Sin código, con uno equivocado o para otro correo, no cambia.
        d.clave.clear();d.confirmacion.clear();d.correo=nuevo;
        QVERIFY(!servicio.actualizarPerfil(sesion,d,"Ejemplo#29A").correcto());
        for(const QString &mala:{QString(),QString("Incorrecta1#")})QVERIFY(!servicio.actualizarPerfil(sesion,d,mala,{r.codigo.id,codigo}).correcto());
        QVERIFY(!servicio.actualizarPerfil(sesion,d,"Ejemplo#29A",{r.codigo.id,codigo=="000000"?"111111":"000000"}).correcto());
        d.correo=base+".tercero@example.com";QVERIFY(!servicio.actualizarPerfil(sesion,d,"Ejemplo#29A",{r.codigo.id,codigo}).correcto());
        QCOMPARE(correoGuardado(),viejo);
        // Comprobarlo no lo gasta, y un guardado fallido tampoco.
        d.correo=nuevo;QVERIFY(servicio.comprobarCambioCorreo(nuevo,r.codigo.id,codigo).error.isEmpty());
        d.clave="Nueva#34Ab";d.confirmacion=d.clave;
        QVERIFY(!servicio.actualizarPerfil(sesion,d,"Incorrecta1#",{r.codigo.id,codigo}).correcto());
        d.clave.clear();d.confirmacion.clear();
        const int antesDelAviso=CorreoSimulado::enviados();const auto cambio=servicio.actualizarPerfil(sesion,d,"Ejemplo#29A",{r.codigo.id,codigo});QVERIFY2(cambio.correcto(),qPrintable(cambio.error));
        QCOMPARE(cambio.sesion.correo,nuevo);QCOMPARE(correoGuardado(),nuevo);
        // Se avisa al correo anterior, sin ningún código.
        QCOMPARE(CorreoSimulado::enviados(),antesDelAviso+1);QVERIFY(CorreoSimulado::codigo(viejo).isEmpty());
        // Ya no sirve otra vez, y sin cambiar el correo no se pide código.
        QVERIFY(!servicio.comprobarCambioCorreo(nuevo,r.codigo.id,codigo).error.isEmpty());
        d.nombre="Otro Nombre";QVERIFY(servicio.actualizarPerfil(cambio.sesion,d,{}).correcto());
        QVERIFY(!servicio.ingresar(viejo,"Ejemplo#29A").correcto());QVERIFY(servicio.ingresar(nuevo,"Ejemplo#29A").correcto());
    }
    void editorPideCodigoAlCambiarCorreo() {
        AccesoPruebas servicio(bd);auto d=datos();
        const QString base="editorcorreo"+QString::number(QDateTime::currentMSecsSinceEpoch());
        d.correo=base+"@example.com";const QString viejo=d.correo,nuevo=base+".nuevo@example.com";
        auto sesion=servicio.registrar(d).sesion;QVERIFY(sesion.valida());
        // Primero se cancela el código y no cambia nada; después se confirma.
        for(const bool confirmar:{false,true}) {
            int paso=0;bool vencido=false;QTimer avanzar,limite;limite.setSingleShot(true);
            connect(&limite,&QTimer::timeout,&limite,[&]{vencido=true;});limite.start(40000);
            connect(&avanzar,&QTimer::timeout,&avanzar,[&]{
                auto *m=qobject_cast<QDialog*>(QApplication::activeModalWidget());if(!m)return;
                if(vencido){m->reject();return;}
                if(!m->isEnabled())return;
                if(m->objectName()=="confirmarCorreo" && paso==1) {
                    paso=2;QTest::qWait(100);
                    m->grab().save(QCoreApplication::applicationDirPath()+"/confirmar-correo.png");
                    if(!confirmar){boton(*m,"Volver")->click();return;}
                    m->findChild<QLineEdit*>("codigoVerificacion")->setText(CorreoSimulado::codigo(nuevo));
                    m->findChild<QPushButton*>("primary")->click();
                } else if(m->objectName()!="confirmarCorreo" && paso==0) {
                    m->findChild<QLineEdit*>("correoPerfil")->setText(nuevo.toUpper());
                    m->findChild<QLineEdit*>("claveActualPerfil")->setText(d.clave);
                    paso=1;auto *guardar=boton(*m,"Guardar cambios");QTimer::singleShot(0,guardar,&QPushButton::click);
                } else if(m->objectName()!="confirmarCorreo" && paso==2 && !confirmar) m->reject();
            });
            avanzar.start(30);
            const bool guardado=editarPerfil(nullptr,d.nombre,d.paterno,d.materno,d.correo,d.nacimiento,[](const QString &,const QString &){return true;},&sesion);
            QVERIFY(!vencido);QCOMPARE(paso,2);QCOMPARE(guardado,confirmar);
            QCOMPARE(escalar("SELECT correo FROM usuario WHERE id="+QString::number(sesion.usuarioId)).toString(),confirmar?nuevo:viejo);
            QCOMPARE(sesion.correo,confirmar?nuevo:viejo);
        }
    }
    void editorPerfilYFotoAdmin() {
        AccesoPruebas servicio(bd);auto d=datos();
        d.correo="editor"+QString::number(QDateTime::currentMSecsSinceEpoch())+"@example.com";
        auto r=servicio.registrar(d);QVERIFY(r.correcto());auto sesion=r.sesion;
        bool completado=false;
        QTimer limite;
        limite.setSingleShot(true);
        connect(&limite,&QTimer::timeout,this,[]{if(auto *modal=qobject_cast<QDialog*>(QApplication::activeModalWidget()))modal->reject();});
        limite.start(15000);
        QTimer::singleShot(100,this,[&] {
            auto *modal=QApplication::activeModalWidget();if(!modal)return;
            auto *nombre=modal->findChild<QLineEdit*>("nombrePerfil");if(!nombre)return;
            QCOMPARE(nombre->maxLength(),40);
            nombre->setText("Nombre Nuevo");
            modal->grab().save(QCoreApplication::applicationDirPath()+"/editor-perfil-verificado.png");
            if(auto *guardar=boton(*modal,"Guardar cambios")){completado=true;guardar->click();}
        });
        QVERIFY(editarPerfil(nullptr,d.nombre,d.paterno,d.materno,d.correo,d.nacimiento,[](const QString &,const QString &){return true;},&sesion));
        limite.stop();QVERIFY(completado);QCOMPARE(d.nombre,QString("Nombre Nuevo"));
        QCOMPARE(servicio.ingresar(d.correo,d.clave).sesion.nombre,d.nombre);
        const auto folio=escalar("SELECT folio FROM administrador WHERE usuario_id=2").toString();
        const auto correo=escalar("SELECT correo FROM usuario WHERE id=2").toString();
        auto admin=servicio.ingresar(correo,claves[1].toString(),folio);QVERIFY(admin.correcto());
        const auto antes=escalar("SELECT COUNT(*) FROM actividad_administrativa WHERE administrador_id=2 AND accion='FOTO_PERFIL'").toInt();
        QImage foto(512,512,QImage::Format_ARGB32);foto.fill(Qt::blue);
        auto guardada=servicio.guardarFoto(admin.sesion,foto);QVERIFY2(guardada.correcto(),qPrintable(guardada.error));
        QVERIFY(servicio.guardarFoto(guardada.sesion,{}).correcto());
        QCOMPARE(escalar("SELECT COUNT(*) FROM actividad_administrativa WHERE administrador_id=2 AND accion='FOTO_PERFIL'").toInt(),antes+2);
    }
    void cleanupTestCase() {QThreadPool::globalInstance()->waitForDone(); bd=QSqlDatabase();}
};
QTEST_MAIN(PruebasAcceso)
#include "PruebasAcceso.moc"
