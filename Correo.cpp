#include "Correo.h"
#include "Acceso.h"
#include "ConexionBD.h"
#include <QDateTime>
#include <QDeadlineTimer>
#include <QSettings>
#include <QSslSocket>
#include <QUuid>

namespace {
constexpr int esperaMs = 15000;
const QString errorRed = QStringLiteral("No se pudo contactar al servidor de correo. Revisa tu conexión a internet e inténtalo de nuevo.");

// Código de tres cifras de la respuesta (250, 334…); 0 si el servidor no contestó.
int leerRespuesta(QAbstractSocket &conexion) {
    const QDeadlineTimer limite(esperaMs);
    while (true) {
        while (!conexion.canReadLine())
            if (limite.hasExpired() || !conexion.waitForReadyRead(int(limite.remainingTime()))) return 0;
        const QByteArray linea = conexion.readLine(1024);
        // «250-…» anuncia que siguen más líneas; «250 …» es la última.
        if (linea.size() > 3 && linea[3] == '-') continue;
        return linea.left(3).toInt();
    }
}
bool escribir(QAbstractSocket &conexion, const QByteArray &datos) {
    if (conexion.write(datos) != datos.size()) return false;
    const QDeadlineTimer limite(esperaMs);
    while (conexion.bytesToWrite() > 0)
        if (limite.hasExpired() || !conexion.waitForBytesWritten(int(limite.remainingTime()))) return false;
    return true;
}
bool ordenar(QAbstractSocket &conexion, const QByteArray &orden, int esperado) {
    return escribir(conexion, orden + "\r\n") && leerRespuesta(conexion) == esperado;
}
// Base64 permite acentos y evita que el texto se confunda con órdenes del protocolo.
QByteArray enBase64(const QByteArray &datos) {
    const QByteArray codificado = datos.toBase64();
    QByteArray lineas;
    for (int i = 0; i < codificado.size(); i += 76) lineas += codificado.mid(i, 76) + "\r\n";
    return lineas;
}
QByteArray parte(const QByteArray &tipo, const QByteArray &datos, const QByteArray &extra = {}) {
    return "Content-Type: " + tipo + "\r\n" + extra + "Content-Transfer-Encoding: base64\r\n\r\n" + enBase64(datos);
}
// El programa de correo elige entre dos versiones: texto simple, o el diseño junto con su logo.
QByteArray cuerpo(const MensajeCorreo &m) {
    const QByteArray texto = parte("text/plain; charset=UTF-8", m.texto.toUtf8());
    if (m.html.isEmpty()) return texto;
    const QByteArray id = QUuid::createUuid().toByteArray(QUuid::WithoutBraces), versiones = "versiones-" + id, diseno = "diseno-" + id;
    return "Content-Type: multipart/alternative; boundary=\"" + versiones + "\"\r\n\r\n"
        "--" + versiones + "\r\n" + texto
        + "--" + versiones + "\r\nContent-Type: multipart/related; boundary=\"" + diseno + "\"\r\n\r\n"
        "--" + diseno + "\r\n" + parte("text/html; charset=UTF-8", m.html.toUtf8())
        + "--" + diseno + "\r\n" + parte("image/png; name=\"logo.png\"", m.logo,
            "Content-ID: <logo>\r\nContent-Disposition: inline; filename=\"logo.png\"\r\n")
        + "--" + diseno + "--\r\n--" + versiones + "--\r\n";
}
}

ConfiguracionCorreo ConfiguracionCorreo::leer(QString &error) {
    error.clear();
    QSettings ajustes(ConexionBD::rutaConfiguracion(), QSettings::IniFormat);
    ajustes.beginGroup("correo");
    ConfiguracionCorreo c;
    c.servidor = ajustes.value("servidor", "smtp.gmail.com").toString().trimmed();
    c.puerto = ajustes.value("puerto", 465).toInt();
    c.usuario = ajustes.value("usuario").toString().trimmed();
    // Google muestra la contraseña de aplicación en grupos separados por espacios.
    c.clave = ajustes.value("clave").toString().remove(' ');
    if (c.usuario.isEmpty() || c.clave.isEmpty())
        error = "Falta configurar el correo que envía los códigos en conexion.local.ini.";
    else if (!Validaciones::correo(c.usuario).isEmpty())
        error = "El correo que envía los códigos no es válido. Revisa conexion.local.ini.";
    return c;
}

QString CorreoSmtp::enviar(const MensajeCorreo &mensaje) {
    if (!errorConfiguracion.isEmpty()) return errorConfiguracion;
    if (!QSslSocket::supportsSsl()) return "Este equipo no tiene disponible la conexión segura para enviar correos.";
    QSslSocket conexion;
    // Qt comprueba el certificado del servidor antes de dar la conexión por segura.
    conexion.connectToHostEncrypted(configuracion.servidor, quint16(configuracion.puerto));
    if (!conexion.waitForEncrypted(esperaMs)) return errorRed;
    return conversar(conexion, mensaje);
}

QString CorreoSmtp::conversar(QAbstractSocket &conexion, const MensajeCorreo &mensaje) const {
    // Un correo validado no contiene saltos de línea: nadie puede añadir destinatarios ni órdenes.
    const QString destino = mensaje.destino.trimmed().toLower();
    if (const QString error = Validaciones::correo(destino); !error.isEmpty()) return error;

    if (leerRespuesta(conexion) != 220 || !ordenar(conexion, "EHLO localhost", 250)) return errorRed;
    if (!ordenar(conexion, "AUTH LOGIN", 334)
        || !ordenar(conexion, configuracion.usuario.toUtf8().toBase64(), 334)) return errorRed;
    if (!escribir(conexion, configuracion.clave.toUtf8().toBase64() + "\r\n")) return errorRed;
    const int acceso = leerRespuesta(conexion);
    if (acceso == 535 || acceso == 534)
        return "El servidor rechazó la cuenta que envía los códigos. Revisa el correo y la contraseña de aplicación en conexion.local.ini.";
    if (acceso != 235) return errorRed;

    if (!ordenar(conexion, "MAIL FROM:<" + configuracion.usuario.toUtf8() + ">", 250)) return errorRed;
    if (!ordenar(conexion, "RCPT TO:<" + destino.toUtf8() + ">", 250))
        return "El servidor de correo no aceptó la dirección del destinatario.";
    if (!ordenar(conexion, "DATA", 354)) return errorRed;
    const QByteArray contenido =
        "From: FinancionantiMex <" + configuracion.usuario.toUtf8() + ">\r\n"
        "To: <" + destino.toUtf8() + ">\r\n"
        "Subject: =?UTF-8?B?" + mensaje.asunto.toUtf8().toBase64() + "?=\r\n"
        "Date: " + QDateTime::currentDateTime().toString(Qt::RFC2822Date).toUtf8() + "\r\n"
        "Message-ID: <" + QUuid::createUuid().toByteArray(QUuid::WithoutBraces) + "@financionantimex.local>\r\n"
        "MIME-Version: 1.0\r\n"
        + cuerpo(mensaje) + ".";
    if (!ordenar(conexion, contenido, 250)) return "El servidor de correo no aceptó el mensaje. Inténtalo más tarde.";
    // El mensaje ya fue aceptado: la despedida no cambia el resultado.
    escribir(conexion, "QUIT\r\n");
    return {};
}
