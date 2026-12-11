#include "ServicioVerificacion.h"
#include "Acceso.h"
#include "PlantillaCorreo.h"
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QSqlError>
#include <QSqlQuery>
#include <QThread>
#include <QVariant>

namespace {
const QString errorBD = QStringLiteral("No se pudo completar la verificación en MySQL. Revisa la conexión y vuelve a intentarlo.");

QString errorConsulta(const QSqlQuery &q) {
    return q.lastError().nativeErrorCode() == "1146"
        ? QString("Falta la tabla codigo_verificacion en MySQL. Créala con la definición de bd/Financionanti.sql.") : errorBD;
}
ResultadoCodigo fallo(const QString &error, int espera = 0) {
    ResultadoCodigo r;
    r.error = error;
    r.esperaSegundos = espera;
    return r;
}
QString nombreProceso(ProcesoCodigo proceso) {
    switch (proceso) {
    case ProcesoCodigo::Registro: return "REGISTRO";
    case ProcesoCodigo::InicioSesion: return "INICIO_SESION";
    case ProcesoCodigo::Restablecer: return "RESTABLECER";
    case ProcesoCodigo::CambioCorreo: return "CAMBIO_CORREO";
    case ProcesoCodigo::RevelarFolio: return "REVELAR_FOLIO";
    }
    return {};
}
// Revierte los cambios si la operación termina antes de confirmarse.
struct Transaccion {
    QSqlDatabase bd;
    bool activa;
    explicit Transaccion(QSqlDatabase base) : bd(base), activa(bd.transaction()) {}
    ~Transaccion() { if (activa) bd.rollback(); }
    bool confirmar() { if (!activa || !bd.commit()) return false; activa = false; return true; }
};
// Dos solicitudes simultáneas se atienden una después de otra.
struct Turno {
    QSqlDatabase bd;
    bool obtenido = false;
    explicit Turno(QSqlDatabase base) : bd(base) {
        QSqlQuery q(bd);
        obtenido = q.exec("SELECT GET_LOCK(CONCAT(DATABASE(), ':codigo'), 5)") && q.next() && q.value(0).toInt() == 1;
    }
    ~Turno() { if (obtenido) { QSqlQuery q(bd); q.exec("DO RELEASE_LOCK(CONCAT(DATABASE(), ':codigo'))"); } }
};
}

ResultadoCodigo ServicioVerificacion::enviar(const QString &correo, ProcesoCodigo proceso, bool hayCuenta) {
    if (!correos) return fallo("El servicio de correo no está disponible.");
    const QString destino = correo.trimmed().toLower();
    if (const QString error = Validaciones::correo(destino); !error.isEmpty()) return fallo(error);

    const QString codigo = QString::number(QRandomGenerator::system()->bounded(1000000)).rightJustified(6, '0');
    const QString hash = Claves::proteger(codigo);
    if (hash.isEmpty()) return fallo("No se pudo proteger el código.");

    const auto guardado = guardar(destino, nombreProceso(proceso), hash);
    if (!guardado.correcto() || guardado.yaEnviado) return guardado;

    if (!hayCuenta) {
        // Tarda como un envío real: ni la rapidez delata que la cuenta no existe.
        QThread::msleep(QRandomGenerator::global()->bounded(1500, 2500));
        return guardado;
    }
    // El correo se envía con la base ya liberada: una red lenta no bloquea a otros usuarios.
    const QString error = correos->enviar(correoCodigo(destino, proceso, codigo));
    if (!error.isEmpty()) {
        // Un código que no llegó no debe hacer esperar al usuario.
        QSqlQuery q(bd);
        q.prepare("DELETE FROM codigo_verificacion WHERE id=:id");
        q.bindValue(":id", guardado.id);
        q.exec();
        return fallo(error);
    }
    return guardado;
}

ResultadoCodigo ServicioVerificacion::guardar(const QString &correo, const QString &proceso, const QString &hash) {
    Turno turno(bd);
    if (!turno.obtenido) return fallo(errorBD);
    Transaccion tx(bd);
    if (!tx.activa) return fallo(errorBD);
    QSqlQuery q(bd);
    q.prepare("SELECT COUNT(*), TIMESTAMPDIFF(SECOND,MAX(creado_en),NOW()), TIMESTAMPDIFF(SECOND,MIN(creado_en),NOW())"
              " FROM codigo_verificacion WHERE correo=:correo AND proceso=:proceso AND usado_en IS NULL AND creado_en>NOW() - INTERVAL 1 HOUR");
    q.bindValue(":correo", correo);
    q.bindValue(":proceso", proceso);
    if (!q.exec() || !q.next()) return fallo(errorConsulta(q));
    const int enviados = q.value(0).toInt(), desdeUltimo = q.value(1).toInt(), desdePrimero = q.value(2).toInt();
    q.finish();
    const bool demasiados = enviados >= MAXIMO_POR_HORA;
    const int espera = demasiados ? qMax(1, 3600 - desdePrimero) : enviados > 0 ? SEGUNDOS_REENVIO - desdeUltimo : 0;
    if (espera > 0) {
        // Si el último código aún sirve, se continúa con él en lugar de detener al usuario.
        q.prepare("SELECT id FROM codigo_verificacion WHERE correo=:correo AND proceso=:proceso AND usado_en IS NULL"
                  " AND vence_en>NOW() AND intentos<:maximo ORDER BY id DESC LIMIT 1");
        q.bindValue(":correo", correo);
        q.bindValue(":proceso", proceso);
        q.bindValue(":maximo", MAXIMO_INTENTOS);
        if (!q.exec()) return fallo(errorBD);
        if (q.next()) {
            ResultadoCodigo r;
            r.id = q.value(0).toInt();
            r.esperaSegundos = espera;
            r.yaEnviado = true;
            return r;
        }
        return fallo(demasiados ? "Solicitaste demasiados códigos. Inténtalo en " + QString::number((espera + 59) / 60) + " min."
                                : "Espera " + QString::number(espera) + " s para solicitar otro código.", espera);
    }

    // Los anteriores vencen; «usado_en» queda solo para los que se comprobaron de verdad.
    q.prepare("UPDATE codigo_verificacion SET vence_en=NOW() WHERE correo=:correo AND proceso=:proceso AND usado_en IS NULL AND vence_en>NOW()");
    q.bindValue(":correo", correo);
    q.bindValue(":proceso", proceso);
    if (!q.exec()) return fallo(errorBD);
    q.prepare("INSERT INTO codigo_verificacion(correo,proceso,codigo_hash,intentos,creado_en,vence_en)"
              " VALUES(:correo,:proceso,:hash,0,NOW(),NOW() + INTERVAL " + QString::number(MINUTOS_VIGENCIA) + " MINUTE)");
    q.bindValue(":correo", correo);
    q.bindValue(":proceso", proceso);
    q.bindValue(":hash", hash);
    if (!q.exec()) return fallo(errorBD);
    ResultadoCodigo r;
    r.id = q.lastInsertId().toInt();
    r.esperaSegundos = SEGUNDOS_REENVIO;
    if (r.id <= 0 || !tx.confirmar()) return fallo(errorBD);
    return r;
}

ResultadoCodigo ServicioVerificacion::comprobar(int id, const QString &correo, ProcesoCodigo proceso, const QString &codigo, bool gastar) {
    // Un código mal escrito se avisa sin gastar un intento.
    const QString escrito = codigo.trimmed();
    static const QRegularExpression seisDigitos("\\A[0-9]{6}\\z");
    if (!seisDigitos.match(escrito).hasMatch()) return fallo("Escribe los 6 dígitos del código.");

    Transaccion tx(bd);
    if (!tx.activa) return fallo(errorBD);
    QSqlQuery q(bd);
    q.prepare("SELECT codigo_hash,intentos,usado_en,vence_en<=NOW() FROM codigo_verificacion"
              " WHERE id=:id AND correo=:correo AND proceso=:proceso FOR UPDATE");
    q.bindValue(":id", id);
    q.bindValue(":correo", correo.trimmed().toLower());
    q.bindValue(":proceso", nombreProceso(proceso));
    if (!q.exec()) return fallo(errorConsulta(q));
    if (!q.next() || !q.value(2).isNull()) return fallo("Este código ya no es válido. Solicita uno nuevo.");
    const QString hash = q.value(0).toString();
    const int intentos = q.value(1).toInt();
    const bool vencido = q.value(3).toBool();
    q.finish();
    if (vencido) return fallo("El código venció. Solicita uno nuevo.");
    if (intentos >= MAXIMO_INTENTOS) return fallo("Agotaste los intentos. Solicita un código nuevo.");

    const bool coincide = Claves::verificar(escrito, hash);
    if (coincide) {
        if (gastar && !marcarUsado(id)) return fallo(errorBD);
    } else {
        q.prepare("UPDATE codigo_verificacion SET intentos=intentos+1 WHERE id=:id");
        q.bindValue(":id", id);
        if (!q.exec()) return fallo(errorBD);
    }
    if (!tx.confirmar()) return fallo(errorBD);
    if (!coincide) {
        const int restantes = MAXIMO_INTENTOS - intentos - 1;
        return fallo(restantes == 0 ? QString("Agotaste los intentos. Solicita un código nuevo.")
            : restantes == 1 ? QString("Código incorrecto. Te queda 1 intento.")
            : "Código incorrecto. Te quedan " + QString::number(restantes) + " intentos.");
    }
    ResultadoCodigo r;
    r.id = id;
    return r;
}

bool ServicioVerificacion::marcarUsado(int id) {
    QSqlQuery q(bd);
    q.prepare("UPDATE codigo_verificacion SET usado_en=NOW() WHERE id=:id AND usado_en IS NULL");
    q.bindValue(":id", id);
    return q.exec() && q.numRowsAffected() == 1;
}
