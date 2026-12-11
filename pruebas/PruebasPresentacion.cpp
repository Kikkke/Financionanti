#include "Presentacion.h"
#include "DetalleActividad.h"
#include "PantallaAyuda.h"
#include "PanelPrincipal.h"
#include "PanelAdministrador.h"
#include "GestionApelaciones.h"
#include "VentanaAcceso.h"
#include "ConexionBD.h"
#include "Tema.h"
#include <QtTest>
#include <QSettings>
#include <QTemporaryDir>
#include <cmath>
#include <memory>
#include <QSqlQuery>
#include <QTimer>
#include <QThreadPool>
#include <QInputDialog>
#include <QScrollArea>
#include <QScrollBar>

class PruebasPresentacion:public QObject {
    Q_OBJECT
    ConexionBD conexion;QSqlDatabase bd;Sesion admin;
    QTemporaryDir carpeta; // Aquí se guardan las preferencias de prueba, no las de la persona.
    // Botón con icono de un grupo de «Apariencia», por ejemplo («menuLateral», «Solo iconos»).
    QPushButton *opcion(QWidget *w,const QString &grupo,const QString &s){auto *g=w->findChild<QWidget*>(grupo);return g?boton(g,s):nullptr;}
    QPushButton *boton(QWidget *w,const QString &s){for(auto *b:w->findChildren<QPushButton*>())if(b->text()==s)return b;return nullptr;}
private slots:
    void initTestCase(){qApp->setStyle(new EstiloSelectores);QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,carpeta.path());alCambiarApariencia(qApp,[]{qApp->setStyleSheet(hojaEstilo());});QString e;QVERIFY2(conexion.abrir(e),qPrintable(e));bd=conexion.base();QCOMPARE(bd.databaseName(),QString("financionantimex_pruebas_acceso_20261126"));QSqlQuery q(bd);QVERIFY(q.exec("SELECT u.id,u.nombre,u.correo FROM usuario u JOIN administrador a ON a.usuario_id=u.id WHERE a.eliminado_en IS NULL AND NOT EXISTS(SELECT 1 FROM cliente WHERE usuario_id=u.id) ORDER BY u.id LIMIT 1"));QVERIFY(q.next());admin.usuarioId=q.value(0).toInt();admin.nombre=q.value(1).toString();admin.correo=q.value(2).toString();admin.rol=Rol::Administrador;}
    void iconoYTeclado(){QPushButton actualizar;usarIconoActualizar(&actualizar);QVERIFY(actualizar.text().isEmpty());QVERIFY(!actualizar.icon().isNull());QCOMPARE(actualizar.accessibleName(),QString("Actualizar"));QCOMPARE(actualizar.toolTip(),QString("Actualizar"));
        QDialog d;auto *l=new QVBoxLayout(&d);auto *campo=new QLineEdit;l->addWidget(campo);auto *confirmar=new QPushButton("Confirmar");confirmar->setAutoDefault(false);l->addWidget(confirmar);auto *texto=new QTextEdit;l->addWidget(texto);confirmarConEnter(campo,confirmar);int llamadas=0;connect(confirmar,&QPushButton::clicked,&d,[&]{++llamadas;confirmar->setEnabled(false);});d.show();campo->setFocus();QTest::keyClick(campo,Qt::Key_Return);QCOMPARE(llamadas,1);QTest::keyClick(campo,Qt::Key_Enter);QCOMPARE(llamadas,1);confirmar->setEnabled(true);QTest::keyClick(campo,Qt::Key_Enter);QCOMPARE(llamadas,2);confirmar->setEnabled(true);texto->setFocus();QTest::keyClicks(texto,"Linea");QTest::keyClick(texto,Qt::Key_Return);QCOMPARE(llamadas,2);QVERIFY(texto->toPlainText().contains('\n'));
    }
    void actividadComprensible(){EventoAdministrativo e;e.accion="EDITAR_CLIENTE";e.responsable="Administrador";e.fecha=QDateTime::currentDateTime();e.objetivo="Cuenta de prueba";e.descripcion="<img src=x> Texto literal";e.antes=R"({"nombre":"Antes","monto":"12000.00","tasa_diezmilesimas":120000,"nacimiento":"1990-01-01"})";e.despues=R"({"nombre":"Después","monto":"18000.00","tasa_diezmilesimas":150000,"nacimiento":"1991-02-03","contrasena_modificada":true})";auto h=contenidoDetalleActividad(e);QTextBrowser b;b.setStyleSheet(hojaEstilo());b.resize(760,670);b.setHtml(h);b.show();const auto t=b.toPlainText();QVERIFY(t.contains("Dato"));QVERIFY(t.contains("Después"));QVERIFY(t.contains("Cambio de contraseña"));QVERIFY(t.contains("15.00 % anual"));QVERIFY(t.contains("03/02/1991"));QVERIFY(!t.contains("tasa_diezmilesimas"));QVERIFY(!t.contains("contrasena_modificada"));QVERIFY(h.contains("&lt;img"));QTest::qWait(100);b.grab().save(QCoreApplication::applicationDirPath()+"/pulido-actividad.png");}
    void ayudaYPerfil(){PantallaAyuda ayuda;ayuda.resize(1000,760);ayuda.show();QTest::qWait(120);auto tarjetas=ayuda.findChildren<QPushButton*>("topicCard");QCOMPARE(tarjetas.size(),8);for(int i=0;i<tarjetas.size();++i){tarjetas[i]->click();QTest::qWait(120);if(i==0)ayuda.grab().save(QCoreApplication::applicationDirPath()+"/pulido-ayuda.png");if(i==6)ayuda.grab().save(QCoreApplication::applicationDirPath()+"/pulido-glosario.png");auto *vista=ayuda.findChild<QStackedWidget*>()->currentWidget();auto lectores=vista->findChildren<QTextBrowser*>();QVERIFY(!lectores.isEmpty() || i==7);for(auto *lector:lectores){QVERIFY(!lector->toPlainText().contains("siguen en integración"));QVERIFY(!lector->toPlainText().contains("ESTADO ACTUAL"));}for(auto *b:vista->findChildren<QPushButton*>())if(b->text().contains("Volver a los temas"))b->click();}
        PanelPrincipal perfil;perfil.sesionActual.usuarioId=6;perfil.sesionActual.rol=Rol::Cliente;perfil.cargarPerfilSesion("Nombre Compuesto","Apellido Paterno","Apellido Materno","cuenta@example.com",QDate(1990,1,1));perfil.resize(1180,820);perfil.show();boton(&perfil,"Mi cuenta")->click();QTest::qWait(150);perfil.grab().save(QCoreApplication::applicationDirPath()+"/pulido-cuenta.png");perfil.resize(920,700);QTest::qWait(150);perfil.grab().save(QCoreApplication::applicationDirPath()+"/pulido-cuenta-reducida.png");}
    // Ver una ficha no pide folio; eliminar o editar a otros, sí. Enter confirma: con un folio equivocado se queda en el error.
    void folioEnModulos(){
        for(bool admins:{true,false}){PanelAdministrador panel(bd,admin);panel.resize(1180,820);panel.show();if(admins)boton(&panel,"Administradores")->click();else panel.findChild<QLineEdit*>("buscarClientes")->setText("ana.lopez@example.com");
            QPushButton *abrir=nullptr;QTRY_VERIFY_WITH_TIMEOUT(([&]{for(auto *b:panel.findChildren<QPushButton*>(admins?"eliminarAdmin":"verCliente"))if(b->isVisible() && b->isEnabled()){abrir=b;return true;}return false;})(),15000);
            int paso=admins?2:0;QTimer timer,limite;limite.setSingleShot(true);bool vencido=false;connect(&limite,&QTimer::timeout,this,[&]{vencido=true;});limite.start(15000);
            connect(&timer,&QTimer::timeout,this,[&]{auto *d=qobject_cast<QDialog*>(QApplication::activeModalWidget());if(!d || !d->isEnabled())return;if(vencido){d->reject();return;}
                auto pulsar=[](QPushButton *b){if(b)QTimer::singleShot(0,b,&QPushButton::click);};
                auto escribir=[](QLineEdit *f,const char *valor,Qt::Key tecla){f->setText(valor);QTimer::singleShot(0,f,[f,tecla]{QTest::keyClick(f,tecla);});};
                auto *f=d->findChild<QLineEdit*>(admins?"folioGestionAdmin":"folioGestionCliente");auto *e=d->findChild<QLabel*>(admins?"errorAutorizacionAdmin":"errorAutorizacionCliente");
                if(d->objectName()=="fichaCliente" && paso==0){paso=1;pulsar(d->findChild<QPushButton*>("editarCliente"));}
                else if(d->objectName()=="editorCliente" && paso==1){paso=2;pulsar(d->findChild<QPushButton*>("guardarCliente"));}
                else if(f && paso==2){paso=3;escribir(f,"INCORRECTO",Qt::Key_Return);}
                else if(f && paso==3 && e->text().contains("folio",Qt::CaseInsensitive)){paso=4;e->clear();escribir(f,"TAMPOCO",Qt::Key_Enter);}
                else if(f && paso==4 && e->text().contains("folio",Qt::CaseInsensitive)){paso=5;d->reject();}
                else if(!f && paso==5)d->reject();
            });timer.start(60);abrir->click();QTRY_VERIFY_WITH_TIMEOUT(vencido || paso==5,20000);timer.stop();limite.stop();QVERIFY(!vencido);}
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
    void aparienciaEnUnSoloLugar() {
        // Toda marca {nombre} de la hoja de estilo corresponde a un color que existe.
        const QRegularExpression marca("\\{\\w+\\}");
        QVERIFY2(!marca.match(hojaEstilo()).hasMatch(),qPrintable(marca.match(hojaEstilo()).captured()));
        QCOMPARE(Apariencia::actual().aplicar("{acento} {letra} {otra}"),QString("#ed916f Segoe UI {otra}"));

        // Ningún archivo define colores por su cuenta. La única excepción son los avatares.
        const QStringList permitidos={"Apariencia.cpp","AvatarUsuario.h"};
        const QRegularExpression color("#[0-9a-fA-F]{6}\\b"),pedido("colorTema\\(\"(\\w+)\"");
        const QDir proyecto(QStringLiteral(ASSETS_DIR)+"/..");
        for(const auto &archivo:proyecto.entryList({"*.h","*.cpp"},QDir::Files)) {
            QFile f(proyecto.filePath(archivo));QVERIFY(f.open(QFile::ReadOnly));const QString texto=QString::fromUtf8(f.readAll());
            if(!permitidos.contains(archivo))QVERIFY2(!color.match(texto).hasMatch(),qPrintable(archivo+": "+color.match(texto).captured()));
            for(auto i=pedido.globalMatch(texto);i.hasNext();) {
                const QString nombre=i.next().captured(1);
                QVERIFY2(Apariencia::actual().color(nombre).isValid(),qPrintable(archivo+": "+nombre));
            }
        }

        // Al cambiar el tema, los iconos ya creados se vuelven a dibujar.
        QPushButton actualizar;usarIconoActualizar(&actualizar);
        const QImage antes=actualizar.icon().pixmap(48,48).toImage();
        Preferencias lavanda;lavanda.tema="Lavanda";
        QSignalSpy aviso(&Apariencia::actual(),&Apariencia::cambiada);
        Apariencia::actual().usar(lavanda);
        QCOMPARE(aviso.count(),1);QCOMPARE(colorTema("acento"),QColor("#6941c6"));
        QVERIFY(actualizar.icon().pixmap(48,48).toImage()!=antes);
        // También la imagen del inicio de sesión.
        IlustracionAcceso ilustracion;ilustracion.resize(300,300);const QImage imagenLavanda=ilustracion.grab().toImage();
        const QPoint blusa(215,165),pelo(172,55);
        Apariencia::actual().usar(Preferencias());
        QCOMPARE(actualizar.icon().pixmap(48,48).toImage(),antes);
        const QImage imagenCobre=ilustracion.grab().toImage();const double e=imagenCobre.devicePixelRatio();
        QCOMPARE(imagenCobre.pixelColor(blusa*e),QColor("#ed916f"));QCOMPARE(imagenLavanda.pixelColor(blusa*e),colorDe("Lavanda","ropa"));
        QCOMPARE(imagenCobre.pixelColor(pelo*e),imagenLavanda.pixelColor(pelo*e));
    }
    static QColor colorDe(const QString &tema,const QString &nombre){Apariencia a;Preferencias p;p.tema=tema;a.usar(p);return a.color(nombre);}
    // Contraste entre dos colores según las pautas de accesibilidad web: 4.5 o más es legible.
    static double contraste(const QColor &a,const QColor &b) {
        auto luz=[](const QColor &c){auto canal=[](double x){return x<=0.03928?x/12.92:std::pow((x+0.055)/1.055,2.4);};return 0.2126*canal(c.redF())+0.7152*canal(c.greenF())+0.0722*canal(c.blueF());};
        const double x=luz(a),y=luz(b);return (qMax(x,y)+0.05)/(qMin(x,y)+0.05);
    }
    void temasLegibles() {
        QCOMPARE(Apariencia::temas().size(),35);
        const QList<QPair<const char*,const char*>> pares={{"titulo","fondo"},{"titulo","tarjeta"},{"titulo","campo"},{"titulo","acentoMedio"},{"texto","tarjeta"},{"tenue","fondo"},{"tenue","tarjeta"},{"tenue","realce"},{"textoSuave","barra"},{"acento","tarjeta"},{"acento","fondo"},{"acentoEnlace","acentoSuave"},{"acentoClaro","acentoFondo"},{"acentoBrillo","acentoSuave"},{"acentoTenue","acentoFondo"},{"sobreAcento","acento"},{"exito","exitoFondo"},{"aviso","avisoFondo"},{"peligro","peligroFondo"},{"peligro","tarjeta"},{"sobreLleno","peligroLleno"},{"principalTexto","principalFondo"},{"principalTextoActivo","principalFondoActivo"},{"titulo","boton"},{"texto","boton"},{"acentoClaro","boton"},{"texto","fondo"},{"titulo","acentoFondo"},{"tinta","filaImpresa"},{"sobreImpreso","impreso"}};
        Apariencia muestra;Preferencias p;QStringList ilegibles;
        for(const auto &tema:Apariencia::temas()) {
            for(int botones=0;botones<3;++botones) {
                p.tema=tema.nombre;p.botones=botones;muestra.usar(p);QCOMPARE(muestra.temaClaro(),tema.claro);
                for(const auto &par:pares) {
                    const double c=contraste(muestra.color(par.first),muestra.color(par.second));
                    if(c<4.5)ilegibles<<QString("%1, botones %5: %2 sobre %3 = %4").arg(tema.nombre,par.first,par.second).arg(c,0,'f',2).arg(botones);
                }
            }
            const QRegularExpression marca("\\{\\w+\\}");
            QVERIFY(!marca.match(hojaEstilo(muestra)).hasMatch());
        }
        QVERIFY2(ilegibles.isEmpty(),qPrintable(ilegibles.join("; ")));
    }
    void preferenciasDeApariencia() {
        Apariencia a;QVERIFY(a.preferencias()==Preferencias());
        QCOMPARE(a.aplicar("font-size: 14px; font-weight: 600; radius: {r8};"),QString("font-size: 14px; font-weight: 600; radius: 8px;"));
        Preferencias p;p.tamano=3;p.grosor=2;p.esquinas=0;a.usar(p);
        QCOMPARE(a.aplicar("font-size: 20px; font-weight: 400; radius: {r8};"),QString("font-size: 26px; font-weight: 600; radius: 0px;"));
        p.tamano=0;p.grosor=0;p.esquinas=2;a.usar(p);
        QCOMPARE(a.aplicar("font-size: 20px; font-weight: 400; radius: {r10};"),QString("font-size: 18px; font-weight: 300; radius: 16px;"));
        // Arial no tiene grosor delgado; lo desconocido vuelve al original.
        p.letra="Arial";a.usar(p);QCOMPARE(a.preferencias().grosor,1);
        p.letra="No existe";p.tema="No existe";p.tamano=99;a.usar(p);
        QCOMPARE(a.preferencias().letra,QString("Segoe UI"));QCOMPARE(a.preferencias().tema,QString("Cobre"));QCOMPARE(a.preferencias().tamano,3);
        // Lo guardado se recupera igual al volver a abrir la aplicación.
        p=Preferencias();p.tema="Petróleo y mandarina";p.letra="Cambria";p.tamano=2;p.grosor=2;p.esquinas=0;p.menuCompleto=false;p.fondo=6;p.tarjetas=1;p.botones=2;p.animaciones=false;
        a.usar(p);a.guardar();Apariencia otra;otra.cargar();
        QVERIFY(otra.preferencias()==a.preferencias());QVERIFY(otra.preferencias()==p);
        // Un número fuera de las opciones se ajusta a la más cercana.
        p.fondo=99;p.tarjetas=-5;p.botones=99;a.usar(p);
        QCOMPARE(a.preferencias().fondo,7);QCOMPARE(a.preferencias().tarjetas,0);QCOMPARE(a.preferencias().botones,2);
        // Antes solo se guardaba si había cinta o no: quien la quitó conserva el fondo liso.
        {QSettings archivo(QSettings::IniFormat,QSettings::UserScope,"FinancionantiMex","apariencia");archivo.clear();archivo.setValue("cinta",false);}
        otra.cargar();QCOMPARE(otra.preferencias().fondo,1);
        a.usar(Preferencias());a.guardar();
    }
    void pantallaApariencia() {
        for(bool administrador:{false,true}) {
            std::unique_ptr<QWidget> panel;
            if(administrador)panel=std::make_unique<PanelAdministrador>(bd,admin);
            else {auto cliente=std::make_unique<PanelPrincipal>();cliente->sesionActual.rol=Rol::Cliente;panel=std::move(cliente);}
            panel->resize(1180,820);panel->show();QVERIFY(QTest::qWaitForWindowExposed(panel.get()));
            auto *apartado=boton(panel.get(),"Apariencia");QVERIFY(apartado);apartado->click();QTest::qWait(100);
            auto *aplicar=panel->findChild<QPushButton*>("aplicarApariencia"),*restaurar=panel->findChild<QPushButton*>("restaurarApariencia");
            QVERIFY(aplicar && aplicar->isVisible());QVERIFY(!aplicar->isEnabled());QVERIFY(!restaurar->isEnabled());
            // Elegir solo cambia la vista previa; la aplicación cambia al aplicar.
            auto *previa=panel->findChild<QFrame*>("vistaPrevia");const QImage vistaAntes=previa->grab().toImage();
            QWidget *pantalla=previa;while(pantalla->objectName()!="pantallaApariencia")pantalla=pantalla->parentWidget();
            boton(pantalla,"Lavanda")->click();boton(pantalla,"Cambria")->click();
            // Las pestañas muestran un grupo de opciones a la vez.
            auto *menu=opcion(pantalla,"menuLateral","Solo iconos");QVERIFY(menu && !menu->isVisible());
            boton(pantalla,"Diseño")->click();QVERIFY(menu->isVisible());QVERIFY(!boton(pantalla,"Lavanda")->isVisible());
            // También se puede elegir con las flechas del teclado.
            auto *completo=opcion(pantalla,"menuLateral","Completo");completo->setFocus();QTest::keyClick(completo,Qt::Key_Right);
            QVERIFY(menu->isChecked());QVERIFY(!completo->isChecked());
            opcion(pantalla,"fondoPantallas","Ondas")->click();opcion(pantalla,"estiloTarjetas","Con sombra")->click();opcion(pantalla,"estiloBotones","Rellenos")->click();
            QVERIFY(previa->grab().toImage()!=vistaAntes);
            QCOMPARE(Apariencia::actual().preferencias().tema,QString("Cobre"));QVERIFY(aplicar->isEnabled());
            aplicar->click();
            const Preferencias nuevas=Apariencia::actual().preferencias();
            QCOMPARE(nuevas.tema,QString("Lavanda"));QCOMPARE(nuevas.letra,QString("Cambria"));QVERIFY(!nuevas.menuCompleto);QVERIFY(!aplicar->isEnabled());
            QVERIFY(apartado->text().isEmpty());QCOMPARE(apartado->toolTip(),QString("Apariencia"));QVERIFY(panel->findChild<QFrame*>("sidebar")->width()<100);
            QCOMPARE(nuevas.fondo,3);QCOMPARE(nuevas.tarjetas,1);QCOMPARE(nuevas.botones,1);
            // «Delgada» desaparece con una letra que no la tiene.
            QVERIFY(opcion(pantalla,"grosorLetra","Delgada")->isHidden());
            boton(pantalla,"Segoe UI")->click();QVERIFY(!opcion(pantalla,"grosorLetra","Delgada")->isHidden());
            QTest::qWait(150);panel->grab().save(QCoreApplication::applicationDirPath()+(administrador?"/apariencia-admin.png":"/apariencia-cliente.png"));
            // Con letra muy grande y poco espacio, la vista previa se desplaza en lugar de aplastar sus textos.
            boton(pantalla,"Cambria")->click();opcion(pantalla,"tamanoLetra","Muy grande")->click();opcion(pantalla,"grosorLetra","Gruesa")->click();
            panel->resize(760,520);QTest::qWait(150);
            for(auto *l:previa->findChildren<QLabel*>())QVERIFY2(l->height()>=(l->wordWrap()?l->heightForWidth(l->width()):l->sizeHint().height()),qPrintable(l->text()));
            for(auto *b:previa->findChildren<QPushButton*>())QVERIFY2(b->height()>=b->fontMetrics().height(),qPrintable(b->text()));
            // El ejemplo de animaciones se mueve sin cambiar la opción elegida.
            auto *ejemplo=pantalla->findChild<QPushButton*>("verAnimaciones");QVERIFY(ejemplo);
            QTest::mouseClick(ejemplo,Qt::LeftButton);QTest::qWait(150);const QImage inicio=previa->grab().toImage();QTest::qWait(700);
            QVERIFY(previa->grab().toImage()!=inicio);QVERIFY(opcion(pantalla,"animaciones","Completas")->isChecked());
            // Elegir otra cosa a medio ejemplo deja la miniatura completa.
            boton(pantalla,"Lavanda")->click();QCOMPARE(previa->findChild<QLabel*>("metricAccent")->text(),QString("$4,428"));
            panel->resize(1180,820);
            restaurar->click();
            QVERIFY(Apariencia::actual().preferencias()==Preferencias());QCOMPARE(apartado->text(),QString("Apariencia"));QVERIFY(!restaurar->isEnabled());
            Apariencia guardada;guardada.cargar();QVERIFY(guardada.preferencias()==Preferencias());
        }
    }
    // El diseño también se elige antes de entrar, desde cualquiera de los formularios de acceso.
    void aparienciaEnElAcceso() {
        VentanaAcceso acceso(bd);acceso.show();QVERIFY(QTest::qWaitForWindowExposed(&acceso));
        auto *paleta=acceso.findChild<QPushButton*>("aparienciaAcceso");QVERIFY(paleta);
        auto *formularios=acceso.findChild<QStackedWidget*>("authStack");
        for(int i=0;i<formularios->count();++i) {
            formularios->setCurrentIndex(i);QTest::qWait(60);
            // Quien recibe el clic en ese punto es el botón: ningún formulario lo tapa.
            QCOMPARE(acceso.childAt(paleta->mapTo(&acceso,paleta->rect().center())),static_cast<QWidget*>(paleta));
        }
        bool aplicado=false;
        QTimer::singleShot(300,this,[&]{auto *d=qobject_cast<QDialog*>(QApplication::activeModalWidget());if(!d)return;
            boton(d,"Antifaz")->click();d->findChild<QPushButton*>("aplicarApariencia")->click();aplicado=true;
            boton(d,"Volver al inicio de sesión")->click();});
        QTest::mouseClick(paleta,Qt::LeftButton);
        QVERIFY(aplicado);QCOMPARE(Apariencia::actual().preferencias().tema,QString("Antifaz"));
        Apariencia::actual().usar(Preferencias());Apariencia::actual().guardar();
    }
    // Con la letra más grande y la ventana más chica, nada se sale ni se corta.
    void todoCabe() {
        Preferencias grande;grande.letra="Comic Sans";grande.tamano=3;grande.grosor=2;
        for(bool administrador:{false,true}) {
            std::unique_ptr<QWidget> panel;
            if(administrador)panel=std::make_unique<PanelAdministrador>(bd,admin);
            else {auto cliente=std::make_unique<PanelPrincipal>();cliente->sesionActual.rol=Rol::Cliente;panel=std::move(cliente);}
            panel->setMinimumSize(760,520); // El mismo mínimo que la ventana de la aplicación.
            panel->resize(1180,820);panel->show();QVERIFY(QTest::qWaitForWindowExposed(panel.get()));
            auto *lateral=panel->findChild<QFrame*>("sidebar");QTRY_COMPARE(lateral->width(),206);
            Apariencia::actual().usar(grande);panel->resize(760,520);QTest::qWait(150);
            QCOMPARE(panel->size(),QSize(760,520));
            QVERIFY(lateral->width()<100); // El menú quedó solo con iconos.
            for(auto *apartado:lateral->findChildren<QPushButton*>()) {
                if(!apartado->isCheckable())continue;
                apartado->click();QTest::qWait(administrador?1500:300);
                // «Apariencia» tiene tres pestañas; los demás apartados se revisan una vez.
                QList<QPushButton*> pestanas;
                for(auto *b:panel->findChildren<QPushButton*>("pestanaApariencia"))if(b->isVisible())pestanas<<b;
                for(int i=0;i<qMax<int>(1,pestanas.size());++i) {
                    if(!pestanas.isEmpty()){pestanas[i]->click();QTest::qWait(100);}
                    for(auto *area:panel->findChildren<QScrollArea*>())
                        if(area->isVisible())QVERIFY2(area->horizontalScrollBar()->maximum()==0,qPrintable(apartado->accessibleName()+": se sale a lo ancho"));
                    for(auto *b:panel->findChildren<QPushButton*>())
                        if(b->isVisible() && b->text().size()>1)QVERIFY2(b->width()+2>=b->sizeHint().width(),qPrintable(apartado->accessibleName()+": se corta «"+b->text()+"»"));
                }
            }
            // Al volver a la ventana normal, el menú recupera sus textos.
            Apariencia::actual().usar(Preferencias());panel->resize(1180,820);
            QTRY_COMPARE(lateral->width(),206);QVERIFY(boton(panel.get(),"Apariencia"));
        }
        // Acceso: la ventana también se reduce y el cursor empieza en el correo.
        VentanaAcceso acceso(bd);acceso.show();QVERIFY(QTest::qWaitForWindowExposed(&acceso));
        QTRY_VERIFY(acceso.focusWidget());QCOMPARE(acceso.focusWidget()->objectName(),QString("correoLogin"));
        Apariencia::actual().usar(grande);acceso.resize(760,520);QTest::qWait(150);QCOMPARE(acceso.size(),QSize(760,520));
        auto *entrar=boton(&acceso,"Iniciar sesión");QVERIFY(entrar && entrar->width()>=entrar->sizeHint().width());
        Apariencia::actual().usar(Preferencias());
    }
    void cleanupTestCase(){QThreadPool::globalInstance()->waitForDone();bd=QSqlDatabase();}
};
QTEST_MAIN(PruebasPresentacion)
#include "PruebasPresentacion.moc"

