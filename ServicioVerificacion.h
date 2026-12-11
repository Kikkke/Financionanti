#pragma once
#include "Correo.h"
#include <QSqlDatabase>

// Un código solo sirve para el proceso que lo pidió.
enum class ProcesoCodigo { Registro, InicioSesion, Restablecer, CambioCorreo, RevelarFolio };

struct ResultadoCodigo {
    int id = 0;             // Identifica el código enviado; no es el código.
    QString error;
    int esperaSegundos = 0; // Tiempo que falta para poder pedir otro.
    bool yaEnviado = false; // Todavía no puede pedirse otro, pero el anterior sigue sirviendo.
    bool correcto() const { return error.isEmpty(); }
};

// Código que el usuario escribió en la pantalla. Con id 0, todavía no hay código.
struct CodigoCorreo {
    int id = 0;
    QString codigo;
};

// Códigos de seis dígitos que llegan al correo del usuario. No depende de widgets.
class ServicioVerificacion {
public:
    static constexpr int MINUTOS_VIGENCIA = 10;
    static constexpr int MAXIMO_INTENTOS = 5;
    static constexpr int SEGUNDOS_REENVIO = 60;
    static constexpr int MAXIMO_POR_HORA = 5;

    // Sin servicio de correo solo se pueden comprobar códigos, no enviarlos.
    explicit ServicioVerificacion(QSqlDatabase base, ServicioCorreo *servicioCorreo = nullptr)
        : bd(base), correos(servicioCorreo) {}
    // Crea un código, anula los anteriores del mismo proceso y lo envía. Si aún no puede pedirse
    // otro, devuelve el código vigente. Los límites no cuentan los códigos usados correctamente.
    // Con «hayCuenta» falso hace lo mismo pero sin mandar el correo, para no revelar que no existe.
    ResultadoCodigo enviar(const QString &correo, ProcesoCodigo proceso, bool hayCuenta = true);
    // Acepta el código una sola vez; cada código equivocado cuenta como intento.
    // Con «gastar» falso solo lo revisa: se podrá usar después.
    ResultadoCodigo comprobar(int id, const QString &correo, ProcesoCodigo proceso, const QString &codigo, bool gastar = true);
    // Gasta un código ya comprobado dentro de la transacción de quien llama: si esta se revierte,
    // el código todavía sirve. Devuelve falso si no existe o ya se había usado.
    bool marcarUsado(int id);
private:
    ResultadoCodigo guardar(const QString &correo, const QString &proceso, const QString &hash);
    QSqlDatabase bd;
    ServicioCorreo *correos;
};
