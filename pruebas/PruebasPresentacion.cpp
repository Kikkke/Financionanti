#include "Presentacion.h"
#include "DetalleActividad.h"
#include "PantallaAyuda.h"
#include "PanelPrincipal.h"
#include "PanelAdministrador.h"
#include "GestionApelaciones.h"
#include "ConexionBD.h"
#include "Tema.h"
#include <QtTest>
#include <QSqlQuery>
#include <QTimer>
#include <QThreadPool>
#include <QInputDialog>

class PruebasPresentacion:public QObject {
    Q_OBJECT
    ConexionBD conexion;QSqlDatabase bd;Sesion admin;QString folio;
    QPushButton *boton(QWidget *w,const QString &s){for(auto *b:w->findChildren<QPushButton*>())if(b->text()==s)return b;return nullptr;}
private slots:
    void initTestCase(){qApp->setStyle(new EstiloSelectores);qApp->setStyleSheet(temaOscuro());QString e;QVERIFY2(conexion.abrir(e),qPrintable(e));bd=conexion.base();QCOMPARE(bd.databaseName(),QString("financionantimex_pruebas_acceso_20261126"));QSqlQuery q(bd);QVERIFY(q.exec("SELECT u.id,u.nombre,u.correo,a.folio FROM usuario u JOIN administrador a ON a.usuario_id=u.id WHERE a.eliminado_en IS NULL AND NOT EXISTS(SELECT 1 FROM cliente WHERE usuario_id=u.id) ORDER BY u.id LIMIT 1"));QVERIFY(q.next());admin.usuarioId=q.value(0).toInt();admin.nombre=q.value(1).toString();admin.correo=q.value(2).toString();admin.rol=Rol::Administrador;folio=q.value(3).toString();}
    void iconoYTeclado(){QPushButton actualizar;usarIconoActualizar(&actualizar);QVERIFY(actualizar.text().isEmpty());QVERIFY(!actualizar.icon().isNull());QCOMPARE(actualizar.accessibleName(),QString("Actualizar"));QCOMPARE(actualizar.toolTip(),QString("Actualizar"));
        QDialog d;auto *l=new QVBoxLayout(&d);auto *campo=new QLineEdit;l->addWidget(campo);auto *confirmar=new QPushButton("Confirmar");confirmar->setAutoDefault(false);l->addWidget(confirmar);auto *texto=new QTextEdit;l->addWidget(texto);confirmarConEnter(campo,confirmar);int llamadas=0;connect(confirmar,&QPushButton::clicked,&d,[&]{++llamadas;confirmar->setEnabled(false);});d.show();campo->setFocus();QTest::keyClick(campo,Qt::Key_Return);QCOMPARE(llamadas,1);QTest::keyClick(campo,Qt::Key_Enter);QCOMPARE(llamadas,1);confirmar->setEnabled(true);QTest::keyClick(campo,Qt::Key_Enter);QCOMPARE(llamadas,2);confirmar->setEnabled(true);texto->setFocus();QTest::keyClicks(texto,"Linea");QTest::keyClick(texto,Qt::Key_Return);QCOMPARE(llamadas,2);QVERIFY(texto->toPlainText().contains('\n'));
    }
    void actividadComprensible(){EventoAdministrativo e;e.accion="EDITAR_CLIENTE";e.responsable="Administrador";e.fecha=QDateTime::currentDateTime();e.objetivo="Cuenta de prueba";e.descripcion="<img src=x> Texto literal";e.antes=R"({"nombre":"Antes","monto":"12000.00","tasa_diezmilesimas":120000,"nacimiento":"1990-01-01"})";e.despues=R"({"nombre":"Después","monto":"18000.00","tasa_diezmilesimas":150000,"nacimiento":"1991-02-03","contrasena_modificada":true})";auto h=contenidoDetalleActividad(e);QTextBrowser b;b.setStyleSheet(temaOscuro());b.resize(760,670);b.setHtml(h);b.show();const auto t=b.toPlainText();QVERIFY(t.contains("Dato"));QVERIFY(t.contains("Después"));QVERIFY(t.contains("Cambio de contraseña"));QVERIFY(t.contains("15.00 % anual"));QVERIFY(t.contains("03/02/1991"));QVERIFY(!t.contains("tasa_diezmilesimas"));QVERIFY(!t.contains("contrasena_modificada"));QVERIFY(h.contains("&lt;img"));QTest::qWait(100);b.grab().save(QCoreApplication::applicationDirPath()+"/pulido-actividad.png");}
    void ayudaYPerfil(){PantallaAyuda ayuda;ayuda.resize(1000,760);ayuda.show();QTest::qWait(120);auto tarjetas=ayuda.findChildren<QPushButton*>("topicCard");QCOMPARE(tarjetas.size(),8);for(int i=0;i<tarjetas.size();++i){tarjetas[i]->click();QTest::qWait(120);if(i==0)ayuda.grab().save(QCoreApplication::applicationDirPath()+"/pulido-ayuda.png");if(i==6)ayuda.grab().save(QCoreApplication::applicationDirPath()+"/pulido-glosario.png");auto *vista=ayuda.findChild<QStackedWidget*>()->currentWidget();auto lectores=vista->findChildren<QTextBrowser*>();QVERIFY(!lectores.isEmpty() || i==7);for(auto *lector:lectores){QVERIFY(!lector->toPlainText().contains("siguen en integración"));QVERIFY(!lector->toPlainText().contains("ESTADO ACTUAL"));}for(auto *b:vista->findChildren<QPushButton*>())if(b->text().contains("Volver a los temas"))b->click();}
        PanelPrincipal perfil;perfil.sesionActual.usuarioId=6;perfil.sesionActual.rol=Rol::Cliente;perfil.cargarPerfilSesion("Nombre Compuesto","Apellido Paterno","Apellido Materno","cuenta@example.com",QDate(1990,1,1));perfil.resize(1180,820);perfil.show();boton(&perfil,"Mi cuenta")->click();QTest::qWait(150);perfil.grab().save(QCoreApplication::applicationDirPath()+"/pulido-cuenta.png");perfil.resize(920,700);QTest::qWait(150);perfil.grab().save(QCoreApplication::applicationDirPath()+"/pulido-cuenta-reducida.png");}
    void folioEnModulos(){
        for(bool admins:{true,false}){PanelAdministrador panel(bd,admin);panel.resize(1180,820);panel.show();if(admins)boton(&panel,"Administradores")->click();const char *buscador=admins?"buscarAdmins":"buscarClientes";auto *buscar=panel.findChild<QLineEdit*>(buscador);buscar->setText(admins?admin.correo:"ana.lopez@example.com");QPushButton *abrir=nullptr;QTRY_VERIFY_WITH_TIMEOUT(([&]{for(auto *b:panel.findChildren<QPushButton*>())if(b->isVisible() && b->isEnabled() && b->text().contains("Ver información")){abrir=b;return true;}return false;})(),15000);
            int paso=0;bool completo=false;QTimer timer,limite;limite.setSingleShot(true);connect(&limite,&QTimer::timeout,this,[]{if(auto *d=qobject_cast<QDialog*>(QApplication::activeModalWidget()))d->reject();});limite.start(12000);
            connect(&timer,&QTimer::timeout,this,[&]{auto *d=qobject_cast<QDialog*>(QApplication::activeModalWidget());if(!d || !d->isEnabled())return;auto *f=d->findChild<QLineEdit*>(admins?"folioGestionAdmin":"folioGestionCliente");if(f && paso==0){paso=1;f->setText("INCORRECTO");QTimer::singleShot(0,f,[f]{QTest::keyClick(f,Qt::Key_Return);});}else if(f && paso==1){auto *e=d->findChild<QLabel*>(admins?"errorAutorizacionAdmin":"errorAutorizacionCliente");if(e && e->text().contains("folio",Qt::CaseInsensitive)){paso=2;f->setText(folio);QTimer::singleShot(0,f,[f]{QTest::keyClick(f,Qt::Key_Enter);});}}else if(!f && paso==2){completo=true;d->reject();}});timer.start(60);abrir->click();timer.stop();limite.stop();QVERIFY(completo);}
    }
    void importesYCuotasCompletas(){
        QVERIFY(valorActividad("monto",QJsonValue(12000.34)).contains("12,000.34"));
        QCOMPARE(valorActividad("interes",QJsonValue(0.01)),valorActividad("interes",QJsonValue(QString("0.01"))));
        QCOMPARE(valorActividad("tasa_diezmilesimas",QJsonValue(QString("150000"))),QString("15.00 % anual"));
        EventoAdministrativo e;QJsonArray cuotas;
        for(int n=1;n<=480;++n)cuotas.append(QJsonObject{{"numero",n},{"interes",QString("0.01")},{"capital",n==480?QString("9876.54"):QString("1.00")}});
        e.despues=QString::fromUtf8(QJsonDocument(QJsonObject{{"cuotas",cuotas}}).toJson());
        QTextBrowser lectura;lectura.resize(760,670);lectura.setHtml(contenidoDetalleActividad(e));lectura.show();
        const auto texto=lectura.toPlainText();QVERIFY(texto.contains("480"));QVERIFY(texto.contains("9,876.54"));
        QCOMPARE(texto.count("$0.01 MXN"),480);QVERIFY(lectura.verticalScrollBar()->maximum()>0);
        e.antes="La instantánea no tiene un formato reconocido.";e.despues.clear();
        lectura.setHtml(contenidoDetalleActividad(e));QVERIFY(lectura.toPlainText().contains("no incluye cambios"));
    }
    void cleanupTestCase(){QThreadPool::globalInstance()->waitForDone();bd=QSqlDatabase();}
};
QTEST_MAIN(PruebasPresentacion)
#include "PruebasPresentacion.moc"

