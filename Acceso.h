#pragma once
#include <QDate>
#include <QDateTime>
#include <QSqlDatabase>
#include <QString>
#include <QImage>
#include "ServicioVerificacion.h"

inline const QString VERSION_TERMINOS = QStringLiteral("1");

struct DatosRegistro {
    QString nombre, paterno, materno, correo, clave, confirmacion;
    QDate nacimiento;
    bool lecturaCompleta = false, aceptaTerminos = false;
};

enum class Rol { Ninguno, Cliente, Administrador };
struct Sesion {
    int usuarioId = 0;
    Rol rol = Rol::Ninguno;
    QString nombre, paterno, materno, correo, fotoRuta;
    QDate nacimiento;
    bool restringida = false;
    QString motivo;
    QDateTime deshabilitadaEn;
    bool valida() const { return usuarioId > 0 && rol != Rol::Ninguno; }
};
Q_DECLARE_METATYPE(Sesion)
struct ResultadoAcceso {
    Sesion sesion;
    QString error;
    bool requiereFolio = false;
    // El correo ya tiene un código y falta comprobarlo: todavía no hay sesión.
    bool requiereCodigo = false;
    ResultadoCodigo codigo;
    bool correcto() const { return error.isEmpty() && sesion.valida(); }
};

namespace Validaciones {
QString correo(const QString &valor);
QString perfil(const DatosRegistro &datos);
QString clave(const QString &valor);
QString registro(const DatosRegistro &datos);
}
namespace Claves {
QString proteger(const QString &clave);
bool verificar(const QString &clave, const QString &almacenado);
}

// No depende de widgets. Cada instancia se usa con la conexión de su propio hilo.
class ServicioAcceso {
public:
    explicit ServicioAcceso(QSqlDatabase base, ServicioCorreo *servicioCorreo = nullptr)
        : bd(base), correos(servicioCorreo) {}
    // Registro e inicio de sesión tienen dos pasos: el primero revisa los datos y envía un código
    // al correo; solo el segundo, con ese código, crea la cuenta o entrega una sesión.
    ResultadoAcceso iniciarRegistro(const DatosRegistro &datos);
    ResultadoAcceso registrar(const DatosRegistro &datos, int codigoId, const QString &codigo);
    ResultadoAcceso iniciarIngreso(const QString &correo, const QString &clave, const QString &folio = {});
    ResultadoAcceso ingresar(const QString &correo, const QString &clave, const QString &folio,
                             int codigoId, const QString &codigo);
    // Restablecer la contraseña: enviar el código, revisarlo y, con él, guardar la nueva. Ninguno
    // entrega una sesión; todo salió bien si «error» está vacío.
    ResultadoAcceso iniciarRestablecer(const QString &correo);
    ResultadoAcceso comprobarRestablecer(const QString &correo, int codigoId, const QString &codigo);
    ResultadoAcceso restablecer(const QString &correo, int codigoId, const QString &codigo,
                                const QString &clave, const QString &confirmacion);
    // Cambiar el correo de una cuenta, propia o administrada: el código llega al correo nuevo.
    // Si es la propia, pide además la contraseña actual.
    ResultadoAcceso iniciarCambioCorreo(const Sesion &sesion, int usuarioId, const QString &correo, const QString &actual = {});
    ResultadoAcceso comprobarCambioCorreo(const QString &correo, int codigoId, const QString &codigo);
    // «actual» hace falta si cambia el correo o la contraseña; «codigo», solo si cambia el correo.
    ResultadoAcceso actualizarPerfil(const Sesion &, const DatosRegistro &, const QString &actual, const CodigoCorreo &codigo = {});
    ResultadoAcceso guardarFoto(const Sesion &, const QImage &);
    // Revelar el folio propio: el código llega al correo de la cuenta, que se devuelve en
    // «sesion.correo». Después, ServicioAdministradores::revelarPropio gasta el código.
    ResultadoAcceso iniciarRevelarFolio(const Sesion &sesion);
    ResultadoAcceso comprobarRevelarFolio(const Sesion &sesion, int codigoId, const QString &codigo);
private:
    ResultadoAcceso pedirCodigo(const QString &correo, ProcesoCodigo proceso, bool hayCuenta = true);
    QString comprobarCodigo(const QString &correo, ProcesoCodigo proceso, int id, const QString &codigo, bool gastar = true);
    // «registrarAcceso» solo es verdadero después de comprobar el código.
    ResultadoAcceso comprobarCredenciales(const QString &correo, const QString &clave, const QString &folio, bool registrarAcceso);
    QSqlDatabase bd;
    ServicioCorreo *correos;
};
