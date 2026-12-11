#pragma once
#include <QByteArray>
#include <QString>
#include <functional>
#include <memory>

class QAbstractSocket;

struct MensajeCorreo {
    QString destino, asunto, texto;
    QString html = {};    // Versión con diseño; vacía si el mensaje es solo texto.
    QByteArray logo = {}; // Imagen PNG que el diseño muestra con «cid:logo».
};

// Interfaz común para enviar correos. La aplicación usa CorreoSmtp; las pruebas,
// un correo simulado que hereda de esta misma clase y no escribe a nadie.
class ServicioCorreo {
public:
    virtual ~ServicioCorreo() = default;
    // Devuelve un texto vacío si el correo se envió, o la explicación del error.
    virtual QString enviar(const MensajeCorreo &mensaje) = 0;
};

// Cuenta que envía los códigos. Se lee del grupo [correo] de conexion.local.ini.
struct ConfiguracionCorreo {
    QString servidor, usuario, clave;
    int puerto = 465;
    static ConfiguracionCorreo leer(QString &error);
};

// Envía por SMTP con conexión cifrada. Espera la respuesta del servidor:
// debe usarse fuera del hilo gráfico.
class CorreoSmtp : public ServicioCorreo {
public:
    CorreoSmtp() { configuracion = ConfiguracionCorreo::leer(errorConfiguracion); }
    explicit CorreoSmtp(const ConfiguracionCorreo &datos) : configuracion(datos) {}
    QString remitente() const { return configuracion.usuario; }
    QString enviar(const MensajeCorreo &mensaje) override;
protected:
    // Protocolo SMTP sobre una conexión ya abierta. Las pruebas lo usan con un servidor local.
    QString conversar(QAbstractSocket &conexion, const MensajeCorreo &mensaje) const;
private:
    ConfiguracionCorreo configuracion;
    QString errorConfiguracion;
};

// Servicio que usan las pantallas. Las pruebas lo cambian por uno simulado.
inline std::function<std::unique_ptr<ServicioCorreo>()> crearServicioCorreo = [] { return std::make_unique<CorreoSmtp>(); };
