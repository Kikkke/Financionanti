#include "ComparadorSimulaciones.h"
#include "PanelPrincipal.h"
#include "ConexionBD.h"
#include "SelectorDesplegable.h"
#include "Tema.h"
#include "AccesoPruebas.h"
#include <QtTest>
#include <QSqlQuery>
#include <QComboBox>
#include <QCompleter>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QThreadPool>
#include <QScrollArea>
#include <QScrollBar>

class PruebasComparador : public QObject {
    Q_OBJECT
    ConexionBD conexion;QSqlDatabase bd;Sesion a,b,vacia,una;
    int a1=0,a2=0,a3=0,a4=0,b1=0,b2=0;
    Sesion cuenta(const QString &sufijo) {
        DatosRegistro d{"Prueba","Comparador","Cliente","comparador"+QString::number(QDateTime::currentMSecsSinceEpoch())+sufijo+"@example.com","Ejemplo#29A","Ejemplo#29A",QDate(2000,1,1),true,true};
        return AccesoPruebas(bd).registrar(d).sesion;
    }
    int guardar(const Sesion &s,const QString &nombre,qint64 monto,int tasa,int meses){return ServicioSimulaciones(bd).guardar(s,{nombre,monto,tasa,meses}).id;}
    QPushButton *boton(QWidget &w,const QString &texto){for(auto *b:w.findChildren<QPushButton*>())if(b->text()==texto)return b;return nullptr;}
    void elegir(ComparadorSimulaciones &w,int a,int b){auto *sa=w.findChild<QComboBox*>("opcionA"),*sb=w.findChild<QComboBox*>("opcionB");sa->setCurrentIndex(sa->findData(a));sb->setCurrentIndex(sb->findData(b));}
    bool valida(ComparadorSimulaciones &w){return w.property("comparacionValida").toBool();}
    QString resultado(ComparadorSimulaciones &w,int n){return w.findChild<QLabel*>("resultadoComparador"+QString::number(n))->text();}
private slots:
    void initTestCase() {
        qApp->setStyle(new EstiloSelectores);qApp->setStyleSheet(hojaEstilo());QString error;
        QVERIFY2(conexion.abrir(error),qPrintable(error));bd=conexion.base();QCOMPARE(bd.databaseName(),QString("financionantimex_pruebas_acceso_20261126"));
        a=cuenta("a");b=cuenta("b");vacia=cuenta("v");una=cuenta("u");QVERIFY(a.valida() && b.valida() && vacia.valida() && una.valida());
        a1=guardar(a,"Educación",1200000,0,3);a2=guardar(a,"Educación",1200000,0,6);a3=guardar(a,"Intereses",1200000,1200,3);a4=guardar(a,QString(50,'W'),2400000,0,6);
        b1=guardar(b,"Privada",300000,0,3);b2=guardar(b,"Privada",300000,0,3);
        QVERIFY(a1>0 && a2>0 && a3>0 && a4>0 && b1>0 && b2>0);QVERIFY(guardar(una,"Única",100,0,1)>0);
    }
    void servicioPermisosYDatosGuardados() {
        ServicioComparador servicio(bd);auto r=servicio.comparar(a,a2,a1);QVERIFY2(r.correcto(),qPrintable(r.error));
        QCOMPARE(r.a.id,a2);QCOMPARE(r.b.id,a1);QCOMPARE(r.a.cuotas.first().pago,qint64(200000));QCOMPARE(r.b.cuotas.first().pago,qint64(400000));QCOMPARE(r.a.total,r.b.total);
        QVERIFY(!servicio.comparar(a,a1,a1).correcto());QVERIFY(!servicio.comparar(a,0,a2).correcto());
        QVERIFY(!servicio.comparar(a,a1,b1).correcto());QVERIFY(!servicio.comparar(b,a1,a2).correcto());QVERIFY(!servicio.comparar(a,a1,2147483647).correcto());
        auto admin=a;admin.rol=Rol::Administrador;QVERIFY(!servicio.comparar(admin,a1,a2).correcto());admin=a;admin.usuarioId=1;QVERIFY(!servicio.comparar(admin,a1,a2).correcto());
        auto restringida=a;restringida.restringida=true;QVERIFY(!servicio.comparar(restringida,a1,a2).correcto());
        QSqlQuery q(bd);q.prepare("INSERT INTO deshabilitacion(cliente_id,motivo,creada_en) VALUES(:id,'Prueba comparador',NOW())");q.bindValue(":id",a.usuarioId);QVERIFY(q.exec());const int suspension=q.lastInsertId().toInt();
        r=servicio.comparar(a,a1,a2);QVERIFY(q.exec("UPDATE deshabilitacion SET reactivada_en=NOW() WHERE id="+QString::number(suspension)));QVERIFY(!r.correcto());
        const int id=guardar(a,"Cuotas exactas",1200000,1200,3);QVERIFY(id>0);
        QVERIFY(q.exec("UPDATE cuota SET interes=interes+0.01 WHERE simulacion_id="+QString::number(id)+" AND numero=1"));
        r=servicio.comparar(a,id,a3);QVERIFY(r.correcto());QCOMPARE(r.a.total,qint64(1224081));QCOMPARE(r.b.total,qint64(1224080));
        QVERIFY(q.exec("UPDATE cuota SET numero=4 WHERE simulacion_id="+QString::number(id)+" AND numero=3"));r=servicio.comparar(a,id,a3);QVERIFY(!r.correcto());QCOMPARE(r.a.id,0);QCOMPARE(r.b.id,0);
        QVERIFY(ServicioHistorial(bd).eliminar(a,id).correcto());QVERIFY(!servicio.comparar(a,id,a1).correcto());
    }
    void extremosYReconexion() {
        const int mayor=guardar(a,"Extremo",1000000000,20000,480),menor=guardar(a,"Redondeo",100,0,480);QVERIFY(mayor>0 && menor>0);
        auto r=ServicioComparador(bd).comparar(a,mayor,menor);QVERIFY2(r.correcto(),qPrintable(r.error));QCOMPARE(r.a.cuotas.size(),480);QCOMPARE(r.b.cuotas.size(),480);
        QCOMPARE(r.a.cuotas.last().final,qint64(0));QCOMPARE(r.b.cuotas.first().pago,qint64(0));QCOMPARE(r.b.total,qint64(100));
        ConexionBD otra;QString error;QVERIFY(otra.abrir(error));auto persistido=ServicioComparador(otra.base()).comparar(a,mayor,menor);QVERIFY(persistido.correcto());QCOMPARE(persistido.a.total,r.a.total);
        otra.base().close();QVERIFY(!ServicioComparador(otra.base()).comparar(a,mayor,menor).correcto());
        QVERIFY(ServicioHistorial(bd).eliminar(a,mayor).correcto());QVERIFY(ServicioHistorial(bd).eliminar(a,menor).correcto());
    }
    void interfazSeleccionEmpatesYBusqueda() {
        PanelPrincipal panel;panel.sesionActual=a;panel.resize(1180,820);panel.show();QVERIFY(QTest::qWaitForWindowExposed(&panel));boton(panel,"Comparador")->click();
        auto *w=panel.findChild<ComparadorSimulaciones*>();auto *actualizar=w->findChild<QPushButton*>("actualizarComparador");
        auto *sa=w->findChild<QComboBox*>("opcionA"),*sb=w->findChild<QComboBox*>("opcionB");auto *tabla=w->findChild<QTableWidget*>("tablaComparador");auto *estado=w->findChild<QLabel*>("estadoComparador");
        QTRY_VERIFY_WITH_TIMEOUT(actualizar->isEnabled(),10000);QCOMPARE(sa->count(),4);QVERIFY(sa->findData(b1)<0);QVERIFY(!valida(*w));
        QCOMPARE(sa->itemText(sa->findData(a1)),QString("Educación"));QCOMPARE(sa->itemText(sa->findData(a2)),QString("Educación"));
        elegir(*w,a1,a2);QTRY_VERIFY_WITH_TIMEOUT(valida(*w),10000);QCOMPARE(tabla->item(3,1)->text(),QString("$4,000.00"));QCOMPARE(tabla->item(3,2)->text(),QString("$2,000.00"));
        QCOMPARE(resultado(*w,0),QString("Opción B"));QCOMPARE(resultado(*w,1),QString("Mismo importe"));QCOMPARE(resultado(*w,2),QString("Mismo importe"));QCOMPARE(resultado(*w,3),QString("Opción A"));
        panel.grab().save(QCoreApplication::applicationDirPath()+"/comparador-normal.png");
        // Se captura también la tabla situada abajo dentro del scroll de la página.
        for(auto *scroll:panel.findChildren<QScrollArea*>())if(scroll->isVisible())scroll->verticalScrollBar()->setValue(scroll->verticalScrollBar()->maximum());
        QTest::qWait(80);panel.grab().save(QCoreApplication::applicationDirPath()+"/comparador-tabla.png");
        elegir(*w,a3,a4);QTRY_VERIFY_WITH_TIMEOUT(valida(*w),10000);QVERIFY(estado->text().contains("montos diferentes"));QCOMPARE(tabla->item(4,1)->text(),QString("$4,080.26"));
        QCOMPARE(resultado(*w,1),QString("Opción B"));QCOMPARE(resultado(*w,2),QString("Opción A"));
        panel.resize(920,700);QTest::qWait(100);for(auto *scroll:panel.findChildren<QScrollArea*>())if(scroll->isVisible())scroll->verticalScrollBar()->setValue(0);
        panel.grab().save(QCoreApplication::applicationDirPath()+"/comparador-reducido.png");
        elegir(*w,a1,a1);QVERIFY(!valida(*w));QVERIFY(estado->text().contains("distintas"));QCOMPARE(tabla->item(0,1)->text(),QString("—"));
        sa->setEditText("No existe ' OR 1=1");QVERIFY(!valida(*w));QCOMPARE(sa->count(),4);
        // Búsqueda parcial en el completer y elección de una sugerencia por su ID.
        sa->setEditText("educ");sa->completer()->setCompletionPrefix("educ");QCOMPARE(sa->completer()->completionCount(),2);
        elegir(*w,a1,a2);elegir(*w,a3,a4);QTRY_VERIFY_WITH_TIMEOUT(valida(*w),10000);QCOMPARE(tabla->item(0,2)->text(),QString("$24,000.00"));
        actualizar->click();QTRY_VERIFY_WITH_TIMEOUT(valida(*w),10000);QCOMPARE(sa->currentData().toInt(),a3);QCOMPARE(sb->currentData().toInt(),a4);
    }
    void vaciosErroresCambioDeCuentaYEliminacion() {
        ComparadorSimulaciones w;w.resize(1100,950);w.show();auto *actualizar=w.findChild<QPushButton*>("actualizarComparador");
        auto *sa=w.findChild<QComboBox*>("opcionA"),*sb=w.findChild<QComboBox*>("opcionB");auto *estado=w.findChild<QLabel*>("estadoComparador");
        w.recargar(vacia);QTRY_VERIFY_WITH_TIMEOUT(actualizar->isEnabled(),10000);QCOMPARE(sa->count(),0);QVERIFY(estado->text().contains("Aún no tienes"));
        w.recargar(una);QTRY_VERIFY_WITH_TIMEOUT(actualizar->isEnabled(),10000);QCOMPARE(sa->count(),1);QVERIFY(estado->text().contains("otra"));
        w.recargar(a);w.recargar(b);QTRY_VERIFY_WITH_TIMEOUT(actualizar->isEnabled(),10000);QCOMPARE(sa->count(),2);QVERIFY(sa->findData(a1)<0);
        elegir(w,b1,b2);QTRY_VERIFY_WITH_TIMEOUT(valida(w),10000);for(int i=0;i<4;++i)QVERIFY(resultado(w,i).startsWith("Mismo"));QVERIFY(estado->text().contains("todos los conceptos"));
        struct Restaurar {QByteArray config=qgetenv("FINANCIONANTI_CONFIG");~Restaurar(){qputenv("FINANCIONANTI_CONFIG",config);}};
        {Restaurar config;qputenv("FINANCIONANTI_CONFIG","configuracion_inexistente_comparador.ini");w.recargar(b);QTRY_VERIFY_WITH_TIMEOUT(actualizar->isEnabled(),10000);QVERIFY(!valida(w));QCOMPARE(sa->count(),0);QVERIFY(estado->text().contains("configuración"));}
        actualizar->click();QTRY_VERIFY_WITH_TIMEOUT(actualizar->isEnabled(),10000);QCOMPARE(sa->count(),2);elegir(w,b1,b2);QTRY_VERIFY_WITH_TIMEOUT(valida(w),10000);
        QVERIFY(ServicioHistorial(bd).eliminar(b,b2).correcto());sb->setFocus();QTest::qWait(5500);QVERIFY(valida(w));QCOMPARE(sa->count(),2);actualizar->click();
        QTRY_VERIFY_WITH_TIMEOUT(!valida(w),10000);QTRY_VERIFY_WITH_TIMEOUT(actualizar->isEnabled(),10000);QCOMPARE(sa->currentData().toInt(),b1);QCOMPARE(sb->currentIndex(),-1);QVERIFY(estado->text().contains("otra"));
        w.recargar(a);QTRY_VERIFY_WITH_TIMEOUT(actualizar->isEnabled(),10000);elegir(w,a1,a2);w.recargar(vacia);QTRY_VERIFY_WITH_TIMEOUT(actualizar->isEnabled(),10000);QVERIFY(!valida(w));QCOMPARE(sa->count(),0);
    }
    void integracionGuardarYVolver() {
        PanelPrincipal panel;panel.sesionActual=una;panel.resize(1180,820);panel.show();boton(panel,"Comparador")->click();
        auto *w=panel.findChild<ComparadorSimulaciones*>();auto *sa=w->findChild<QComboBox*>("opcionA");auto *actualizar=w->findChild<QPushButton*>("actualizarComparador");QTRY_VERIFY_WITH_TIMEOUT(actualizar->isEnabled(),10000);QCOMPARE(sa->count(),1);
        boton(panel,"Inicio · Simulador")->click();panel.findChild<QLineEdit*>("nombreSimulacion")->setText("Comparación nueva");panel.findChild<QLineEdit*>("montoSimulacion")->setText("12000");panel.findChild<QLineEdit*>("tasaSimulacion")->setText("0");panel.findChild<QLineEdit*>("mesesSimulacion")->setText("3");
        boton(panel,"Calcular préstamo")->click();boton(panel,"Guardar simulación")->click();QTRY_VERIFY_WITH_TIMEOUT(panel.isEnabled(),10000);QCOMPARE(sa->count(),1);
        QVERIFY(guardar(una,"Cambio externo",1200000,1200,6)>0);boton(panel,"Comparador")->click();QVERIFY(actualizar->isEnabled());QCOMPARE(sa->count(),1);actualizar->click();QTRY_VERIFY_WITH_TIMEOUT(actualizar->isEnabled(),10000);QCOMPARE(sa->count(),3);
    }
    void cleanupTestCase(){QThreadPool::globalInstance()->waitForDone();bd=QSqlDatabase();}
};
QTEST_MAIN(PruebasComparador)
#include "PruebasComparador.moc"
