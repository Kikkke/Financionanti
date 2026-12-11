#include "ServicioVerificacion.h"
#include "PlantillaCorreo.h"
#include "Apariencia.h"
#include "ConexionBD.h"
#include <QtTest>
#include <QSqlQuery>
#include <QSslSocket>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <atomic>
#include <memory>
#include <thread>

// Sustituye a CorreoSmtp: guarda el mensaje en lugar de enviarlo.
class CorreoSimulado : public ServicioCorreo {
public:
    QString error;
    QVector<MensajeCorreo> mensajes;
    QString enviar(const MensajeCorreo &mensaje) override {
        if (error.isEmpty()) mensajes.append(mensaje);
        return error;
    }
    QString codigo() const {
        return mensajes.isEmpty() ? QString() : QRegularExpression("\\b[0-9]{6}\\b").match(mensajes.last().texto).captured();
    }
};
class SmtpAccesible : public CorreoSmtp {
public:
    using CorreoSmtp::CorreoSmtp;
    using CorreoSmtp::conversar;
};

class PruebasVerificacion : public QObject {
    Q_OBJECT
    ConexionBD conexion;
    QSqlDatabase bd;
    int serie = 0;
    QString correoNuevo() {
        return "codigo" + QString::number(QDateTime::currentMSecsSinceEpoch()) + QString::number(++serie) + "@example.com";
    }
    QVariant dato(const QString &sql) {
        QSqlQuery q(bd);
        return q.exec(sql) && q.next() ? q.value(0) : QVariant();
    }
    bool cambiar(const QString &sql) { QSqlQuery q(bd); return q.exec(sql); }
    // Retrocede los envíos de un correo para no esperar de verdad.
    bool envejecer(const QString &correo, int segundos) {
        return cambiar("UPDATE codigo_verificacion SET creado_en=creado_en - INTERVAL " + QString::number(segundos)
            + " SECOND,vence_en=vence_en - INTERVAL " + QString::number(segundos) + " SECOND WHERE correo='" + correo + "'");
    }
    static QString otro(const QString &codigo) { return codigo == "000000" ? "111111" : "000000"; }

    // Servidor SMTP local: responde a cada orden y guarda todo lo recibido.
    struct Conversacion { QString error; QByteArray recibido; };
    Conversacion conversarConServidor(const MensajeCorreo &mensaje, const QByteArray &respuestaClave = "235 ok", const QByteArray &respuestaDestino = "250 ok") {
        Conversacion r;
        std::atomic<int> puerto{0};
        std::thread servidor([&] {
            QTcpServer s;
            s.listen(QHostAddress::LocalHost);
            puerto = s.serverPort();
            if (!s.waitForNewConnection(5000)) return;
            std::unique_ptr<QTcpSocket> c(s.nextPendingConnection());
            auto responder = [&](const QByteArray &t) { c->write(t + "\r\n"); c->waitForBytesWritten(2000); };
            responder("220 listo");
            int claves = 0;
            bool datos = false;
            while (true) {
                while (!c->canReadLine()) if (!c->waitForReadyRead(3000)) return;
                const QByteArray linea = c->readLine().trimmed();
                r.recibido += linea + "\n";
                if (datos) { if (linea == ".") { datos = false; responder("250 aceptado"); } }
                else if (claves > 0) { --claves; responder(claves ? "334 clave" : respuestaClave); }
                else if (linea.startsWith("EHLO")) responder("250-hola\r\n250 AUTH LOGIN");
                else if (linea == "AUTH LOGIN") { claves = 2; responder("334 usuario"); }
                else if (linea.startsWith("RCPT")) responder(respuestaDestino);
                else if (linea == "DATA") { datos = true; responder("354 adelante"); }
                else if (linea == "QUIT") return;
                else responder("250 ok");
            }
        });
        while (puerto == 0) QThread::msleep(5);
        {
            QTcpSocket cliente;
            cliente.connectToHost(QHostAddress::LocalHost, quint16(puerto.load()));
            if (!cliente.waitForConnected(3000)) r.error = "sin conexión local";
            else {
                ConfiguracionCorreo c;
                c.usuario = "remitente@example.com";
                c.clave = "clavedeprueba";
                r.error = SmtpAccesible(c).conversar(cliente, mensaje);
            }
        }
        servidor.join();
        return r;
    }
private slots:
    void initTestCase() {
        QString error;
        QVERIFY2(conexion.abrir(error), qPrintable(error));
        bd = conexion.base();
        QCOMPARE(bd.databaseName(), QString("financionantimex_pruebas_acceso_20261126"));
        // Crea la tabla con la definición del instalador, para probar exactamente esa.
        if (bd.tables().contains("codigo_verificacion")) return;
        QFile instalador(QString(PROYECTO_DIR) + "/bd/Financionanti.sql");
        QVERIFY(instalador.open(QIODevice::ReadOnly));
        const auto tabla = QRegularExpression("CREATE TABLE codigo_verificacion \\(.*?\\n\\);", QRegularExpression::DotMatchesEverythingOption)
            .match(QString::fromUtf8(instalador.readAll()).remove('\r'));
        QVERIFY(tabla.hasMatch());
        QVERIFY(cambiar(tabla.captured()));
    }
    void envioYUsoUnico() {
        CorreoSimulado simulado;
        ServicioVerificacion s(bd, &simulado);
        const QString correo = correoNuevo();
        const auto r = s.enviar("  " + correo.toUpper() + " ", ProcesoCodigo::Registro);
        QVERIFY2(r.correcto(), qPrintable(r.error));
        QCOMPARE(simulado.mensajes.size(), 1);
        QCOMPARE(simulado.mensajes[0].destino, correo);
        const QString codigo = simulado.codigo();
        QCOMPARE(codigo.size(), 6);
        QVERIFY(simulado.mensajes[0].texto.contains("crear tu cuenta"));
        const QString hash = dato("SELECT codigo_hash FROM codigo_verificacion WHERE id=" + QString::number(r.id)).toString();
        QVERIFY(hash.startsWith("pbkdf2-sha256$"));
        QVERIFY(s.comprobar(r.id, correo, ProcesoCodigo::Registro, " " + codigo + " ").correcto());
        QVERIFY(!s.comprobar(r.id, correo, ProcesoCodigo::Registro, codigo).correcto());
    }
    void codigoLigadoACorreoYProceso() {
        CorreoSimulado simulado;
        ServicioVerificacion s(bd, &simulado);
        const QString correo = correoNuevo();
        const auto r = s.enviar(correo, ProcesoCodigo::Restablecer);
        QVERIFY(r.correcto());
        QVERIFY(!s.comprobar(r.id, correo, ProcesoCodigo::InicioSesion, simulado.codigo()).correcto());
        QVERIFY(!s.comprobar(r.id, correoNuevo(), ProcesoCodigo::Restablecer, simulado.codigo()).correcto());
        QVERIFY(!s.comprobar(r.id + 100000, correo, ProcesoCodigo::Restablecer, simulado.codigo()).correcto());
        QVERIFY(s.comprobar(r.id, correo, ProcesoCodigo::Restablecer, simulado.codigo()).correcto());
    }
    void intentosLimitados() {
        CorreoSimulado simulado;
        ServicioVerificacion s(bd, &simulado);
        const QString correo = correoNuevo();
        const auto r = s.enviar(correo, ProcesoCodigo::InicioSesion);
        QVERIFY(r.correcto());
        // Los códigos mal escritos no gastan intentos.
        for (const QString &malo : QStringList{"", "12345", "1234567", "12a456", "1' OR 1"})
            QVERIFY(s.comprobar(r.id, correo, ProcesoCodigo::InicioSesion, malo).error.contains("6 dígitos"));
        const QString incorrecto = otro(simulado.codigo());
        for (int i = 1; i <= ServicioVerificacion::MAXIMO_INTENTOS; ++i) {
            const auto error = s.comprobar(r.id, correo, ProcesoCodigo::InicioSesion, incorrecto).error;
            QVERIFY(error.contains(i < 5 ? "incorrecto" : "Agotaste"));
        }
        // Ni el código correcto sirve después de agotarlos.
        QVERIFY(s.comprobar(r.id, correo, ProcesoCodigo::InicioSesion, simulado.codigo()).error.contains("Agotaste"));
    }
    void vencimiento() {
        CorreoSimulado simulado;
        ServicioVerificacion s(bd, &simulado);
        const QString correo = correoNuevo();
        const auto r = s.enviar(correo, ProcesoCodigo::Registro);
        QVERIFY(envejecer(correo, ServicioVerificacion::MINUTOS_VIGENCIA * 60 + 1));
        QVERIFY(s.comprobar(r.id, correo, ProcesoCodigo::Registro, simulado.codigo()).error.contains("venció"));
    }
    void reenvioAnulaAnteriorYRespetaLimites() {
        CorreoSimulado simulado;
        ServicioVerificacion s(bd, &simulado);
        const QString correo = correoNuevo();
        const auto primero = s.enviar(correo, ProcesoCodigo::Registro);
        const QString codigoPrimero = simulado.codigo();
        // Antes de un minuto no se envía otro, pero se puede continuar con el que ya llegó.
        const auto pronto = s.enviar(correo, ProcesoCodigo::Registro);
        QVERIFY(pronto.correcto() && pronto.yaEnviado);
        QCOMPARE(pronto.id, primero.id);
        QVERIFY(pronto.esperaSegundos > 0 && pronto.esperaSegundos <= 60);
        QCOMPARE(simulado.mensajes.size(), 1);
        // Otro proceso del mismo correo no tiene que esperar.
        QVERIFY(s.enviar(correo, ProcesoCodigo::Restablecer).correcto());
        QVERIFY(envejecer(correo, 61));
        const auto segundo = s.enviar(correo, ProcesoCodigo::Registro);
        QVERIFY(segundo.correcto());
        QVERIFY(!s.comprobar(primero.id, correo, ProcesoCodigo::Registro, codigoPrimero).correcto());
        QVERIFY(s.comprobar(segundo.id, correo, ProcesoCodigo::Registro, simulado.codigo()).correcto());
        // Un código usado correctamente no cuenta para los límites: se puede pedir otro enseguida.
        QVERIFY(!s.enviar(correo, ProcesoCodigo::Registro).yaEnviado);
        for (int i = 3; i <= ServicioVerificacion::MAXIMO_POR_HORA; ++i) {
            QVERIFY(envejecer(correo, 61));
            const auto otroEnvio = s.enviar(correo, ProcesoCodigo::Registro);
            QVERIFY(otroEnvio.correcto() && !otroEnvio.yaEnviado);
        }
        // Alcanzado el máximo por hora, el último sigue sirviendo hasta que venza.
        QVERIFY(envejecer(correo, 61));
        QVERIFY(s.enviar(correo, ProcesoCodigo::Registro).yaEnviado);
        QVERIFY(envejecer(correo, 600));
        const auto exceso = s.enviar(correo, ProcesoCodigo::Registro);
        QVERIFY(exceso.error.contains("demasiados"));
        QVERIFY(exceso.esperaSegundos > 60);
        QVERIFY(envejecer(correo, 3600));
        QVERIFY(s.enviar(correo, ProcesoCodigo::Registro).correcto());
    }
    void falloDeEnvio() {
        CorreoSimulado simulado;
        simulado.error = "sin internet";
        ServicioVerificacion s(bd, &simulado);
        const QString correo = correoNuevo();
        const auto r = s.enviar(correo, ProcesoCodigo::Registro);
        QCOMPARE(r.error, QString("sin internet"));
        QCOMPARE(dato("SELECT COUNT(*) FROM codigo_verificacion WHERE correo='" + correo + "'").toInt(), 0);
        simulado.error.clear();
        QVERIFY(s.enviar(correo, ProcesoCodigo::Registro).correcto());
        QVERIFY(!s.enviar("sin-arroba", ProcesoCodigo::Registro).correcto());
    }
    void protocoloSmtp() {
        const QString texto = "Código 012345 con acentos: áéíóú ñ.\n.\nQUIT";
        const auto r = conversarConServidor({"destino@example.com", "Verificación", texto});
        QVERIFY2(r.error.isEmpty(), qPrintable(r.error));
        QVERIFY(r.recibido.contains("MAIL FROM:<remitente@example.com>"));
        QVERIFY(r.recibido.contains("RCPT TO:<destino@example.com>"));
        QVERIFY(r.recibido.contains("Subject: =?UTF-8?B?" + QString("Verificación").toUtf8().toBase64() + "?="));
        const QByteArray cuerpo = r.recibido.mid(r.recibido.indexOf("\n\n") + 2).split('.').first();
        QCOMPARE(QString::fromUtf8(QByteArray::fromBase64(cuerpo)), texto);
    }
    void disenoDelCorreo() {
        const ProcesoCodigo procesos[] = {ProcesoCodigo::Registro, ProcesoCodigo::InicioSesion, ProcesoCodigo::Restablecer, ProcesoCodigo::CambioCorreo, ProcesoCodigo::RevelarFolio};
        const QString titulos[] = {"Confirma tu cuenta", "Inicia sesión", "Restablece tu contraseña", "Confirma tu correo", "Consulta tu folio"};
        for (int i = 0; i < 5; ++i) {
            const auto m = correoCodigo("destino@example.com", procesos[i], "012345");
            QVERIFY(m.texto.contains("012345") && m.html.contains(">012345<") && m.html.contains(titulos[i]));
            // No queda ningún dato sin reemplazar.
            QVERIFY(!m.html.contains('{') && !m.html.contains('}'));
            QVERIFY(QImage::fromData(m.logo, "PNG").width() == 192);
            QFile vista(QCoreApplication::applicationDirPath() + "/correo-" + QString::number(i + 1) + ".html");
            QVERIFY(vista.open(QIODevice::WriteOnly));
            vista.write(QString(m.html).replace("cid:logo", "data:image/png;base64," + m.logo.toBase64()).toUtf8());
        }
        // Los colores y el logo son los del tema elegido.
        const auto cobre = correoCodigo("a@example.com", ProcesoCodigo::Registro, "012345");
        Preferencias p; p.tema = "Lavanda"; Apariencia::actual().usar(p);
        const auto lavanda = correoCodigo("a@example.com", ProcesoCodigo::Registro, "012345");
        Apariencia::actual().usar(Preferencias());
        QVERIFY(cobre.html.contains("#ed916f") && cobre.html.contains("content=\"dark\""));
        QVERIFY(lavanda.html.contains("#6941c6") && lavanda.html.contains("content=\"light\"") && !lavanda.html.contains("#ed916f"));
        QVERIFY(cobre.logo != lavanda.logo);

        const auto m = correoCodigo("destino@example.com", ProcesoCodigo::Registro, "012345");
        const auto r = conversarConServidor(m);
        QVERIFY2(r.error.isEmpty(), qPrintable(r.error));
        auto contenido = [&](const QByteArray &tipo) {
            const int i = r.recibido.indexOf("\n\n", r.recibido.indexOf("Content-Type: " + tipo)) + 2;
            return QByteArray::fromBase64(r.recibido.mid(i, r.recibido.indexOf("--", i) - i));
        };
        QCOMPARE(QString::fromUtf8(contenido("text/plain")), m.texto);
        QCOMPARE(QString::fromUtf8(contenido("text/html")), m.html);
        QCOMPARE(contenido("image/png"), m.logo);
        QVERIFY(r.recibido.contains("Content-ID: <logo>"));
    }
    void erroresSmtp() {
        const MensajeCorreo m{"destino@example.com", "Asunto", "Texto"};
        QVERIFY(conversarConServidor(m, "535 no").error.contains("contraseña de aplicación"));
        QVERIFY(conversarConServidor(m, "235 ok", "550 no existe").error.contains("destinatario"));
        // Un destinatario con salto de línea nunca llega al servidor.
        const auto inyeccion = conversarConServidor({"a@example.com>\r\nRCPT TO:<b@example.com", "Asunto", "Texto"});
        QVERIFY(!inyeccion.error.isEmpty());
        QVERIFY(!inyeccion.recibido.contains("RCPT"));
    }
    void configuracionIncompleta() {
        struct Restaurar { QByteArray v = qgetenv("FINANCIONANTI_CONFIG"); ~Restaurar() { qputenv("FINANCIONANTI_CONFIG", v); } } restaurar;
        QTemporaryDir carpeta;
        const QString ruta = carpeta.filePath("prueba.ini");
        auto escribir = [&](const QByteArray &t) { QFile f(ruta); return f.open(QIODevice::WriteOnly) && f.write(t) == t.size(); };
        qputenv("FINANCIONANTI_CONFIG", ruta.toUtf8());
        QString error;
        QVERIFY(escribir("[mysql]\nhost=x\n"));
        ConfiguracionCorreo::leer(error);
        QVERIFY(error.contains("Falta configurar"));
        QVERIFY(!CorreoSmtp().enviar({"a@example.com", "x", "x"}).isEmpty());
        QVERIFY(escribir("[correo]\nusuario=prueba@example.com\nclave=abcd efgh ijkl mnop\n"));
        const auto c = ConfiguracionCorreo::leer(error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(c.clave, QString("abcdefghijklmnop"));
        QCOMPARE(c.servidor, QString("smtp.gmail.com"));
        QCOMPARE(c.puerto, 465);
    }
    // Solo abre la conexión cifrada con Gmail; no inicia sesión ni envía nada.
    void conexionSeguraReal() {
        if (!qEnvironmentVariableIsSet("FINANCIONANTI_PROBAR_RED")) QSKIP("Define FINANCIONANTI_PROBAR_RED para probar con internet.");
        QSslSocket s;
        s.connectToHostEncrypted("smtp.gmail.com", 465);
        QVERIFY2(s.waitForEncrypted(15000), qPrintable(s.errorString()));
        QVERIFY(s.waitForReadyRead(10000));
        QVERIFY(s.readLine().startsWith("220"));
    }
};
QTEST_MAIN(PruebasVerificacion)
#include "PruebasVerificacion.moc"
