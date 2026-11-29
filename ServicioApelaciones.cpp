#include "ServicioApelaciones.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QJsonDocument>
#include <QJsonObject>
#include <QCryptographicHash>

namespace {
const QString errorBD="No se pudo completar la operación. Revisa la conexión y pulsa Actualizar.";
ResultadoApelaciones fallo(const QString &e){ResultadoApelaciones r;r.error=e;return r;}
struct Operacion {
    QSqlDatabase bd;bool bloqueo=false,abierta=false;
    explicit Operacion(QSqlDatabase b):bd(b){QSqlQuery q(bd);bloqueo=q.exec("SELECT GET_LOCK(CONCAT(DATABASE(), ':registro'),5)") && q.next() && q.value(0).toInt()==1;if(bloqueo)abierta=bd.transaction();}
    ~Operacion(){if(abierta)bd.rollback();if(bloqueo){QSqlQuery q(bd);q.exec("DO RELEASE_LOCK(CONCAT(DATABASE(), ':registro'))");}}
    bool commit(){if(!bd.commit())return false;abierta=false;return true;}
};
const QString consulta=
    "SELECT a.id,d.cliente_id,d.id,u.nombre,u.apellido_paterno,u.apellido_materno,u.correo,d.motivo,d.creada_en,"
    "a.mensaje,a.estado,a.respuesta,a.creada_en,a.resuelta_en,d.reactivada_en,"
    "CONCAT_WS(' ',r.nombre,r.apellido_paterno,r.apellido_materno),a.resuelta_por "
    "FROM apelacion a JOIN deshabilitacion d ON d.id=a.deshabilitacion_id "
    "JOIN cliente c ON c.usuario_id=d.cliente_id JOIN usuario u ON u.id=c.usuario_id "
    "LEFT JOIN usuario r ON r.id=a.resuelta_por WHERE NOT EXISTS(SELECT 1 FROM administrador WHERE usuario_id=c.usuario_id)";
ApelacionGuardada leer(const QSqlQuery &q){
    ApelacionGuardada a;a.id=q.value(0).toInt();a.clienteId=q.value(1).toInt();a.suspensionId=q.value(2).toInt();
    a.nombre=QStringList{q.value(3).toString(),q.value(4).toString(),q.value(5).toString()}.join(' ').simplified();a.correo=q.value(6).toString();a.motivo=q.value(7).toString();a.suspendidaEn=q.value(8).toDateTime();a.mensaje=q.value(9).toString();a.estado=q.value(10).toString();a.respuesta=q.value(11).toString();a.creadaEn=q.value(12).toDateTime();a.resueltaEn=q.value(13).toDateTime();a.reactivadaEn=q.value(14).toDateTime();a.responsable=q.value(15).toString();
    QJsonObject datos;for(int i=0;i<17;++i)datos.insert(QString::number(i),q.value(i).isNull()?QJsonValue():QJsonValue(q.value(i).toString()));
    a.revision=QCryptographicHash::hash(QJsonDocument(datos).toJson(QJsonDocument::Compact),QCryptographicHash::Sha256);return a;
}
}
QString ServicioApelaciones::validarMensaje(const QString &t){
    if(t.trimmed().isEmpty())return "Escribe un mensaje; no se aceptan solo espacios.";
    if(t.size()>2000)return "El mensaje debe tener como máximo 2,000 caracteres.";
    for(auto c:t)if(c.category()==QChar::Other_Control && c!='\n' && c!='\r' && c!='\t')return "El mensaje contiene caracteres de control no permitidos.";
    return {};
}
ResultadoApelaciones ServicioApelaciones::listar(const Sesion &s){return ejecutar(s,"LISTAR");}
ResultadoApelaciones ServicioApelaciones::enviar(const Sesion &s,int id,const QString &t){return ejecutar(s,"ENVIAR",id,t);}
ResultadoApelaciones ServicioApelaciones::resolver(const Sesion &s,const QString &f,int id,const QByteArray &r,bool aprobar,const QString &t){return ejecutar(s,aprobar?"APROBAR_APELACION":"RECHAZAR_APELACION",id,t,f,r);}
ResultadoApelaciones ServicioApelaciones::ejecutar(const Sesion &s,const QString &accion,int id,const QString &texto,const QString &folio,const QByteArray &revision){
    const bool admin=s.rol==Rol::Administrador, lista=accion=="LISTAR", envio=accion=="ENVIAR";
    if(!s.valida() || (s.rol!=Rol::Cliente && !admin) || (admin && s.restringida) || (envio && (admin || !s.restringida)) || (!lista && !envio && !admin))return fallo("Tu sesión no tiene permiso para esta operación.");
    Operacion tx(bd);if(!tx.abierta)return fallo(errorBD);QSqlQuery q(bd);
    q.prepare(admin?"SELECT a.folio FROM administrador a JOIN usuario u ON u.id=a.usuario_id WHERE u.id=:id AND a.eliminado_en IS NULL AND NOT EXISTS(SELECT 1 FROM cliente WHERE usuario_id=u.id) FOR UPDATE":"SELECT u.id FROM usuario u JOIN cliente c ON c.usuario_id=u.id WHERE u.id=:id AND NOT EXISTS(SELECT 1 FROM administrador WHERE usuario_id=u.id) FOR UPDATE");q.bindValue(":id",s.usuarioId);
    if(!q.exec())return fallo(errorBD);if(!q.next())return fallo("La cuenta ya no está disponible. Vuelve a iniciar sesión.");
    if(admin && !lista && (folio.trimmed().isEmpty() || folio.trimmed().toUpper()!=q.value(0).toString()))return fallo("Ingresa el folio del administrador de tu sesión.");q.finish();
    ResultadoApelaciones resultado;
    // La suspensión se obtiene de MySQL, nunca del motivo o fecha guardados en la sesión.
    auto suspension=[&](int cliente)->QString{
        q.prepare("SELECT id,motivo,creada_en FROM deshabilitacion WHERE cliente_id=:id AND reactivada_en IS NULL ORDER BY id DESC FOR UPDATE");q.bindValue(":id",cliente);if(!q.exec())return errorBD;
        if(q.next()){resultado.suspensionId=q.value(0).toInt();resultado.motivo=q.value(1).toString();resultado.suspendidaEn=q.value(2).toDateTime();if(q.next())return "Hay más de una suspensión abierta. Revisa los datos antes de continuar.";}q.finish();return {};
    };
    if(!admin){const auto e=suspension(s.usuarioId);if(!e.isEmpty())return fallo(e);}
    if(lista){
        q.prepare(consulta+(admin?QString():" AND d.cliente_id=:cliente")+" ORDER BY a.creada_en DESC,a.id DESC");if(!admin)q.bindValue(":cliente",s.usuarioId);if(!q.exec())return fallo(errorBD);
        while(q.next()){auto a=leer(q);if(a.estado=="PENDIENTE")resultado.pendiente=true;resultado.registros.append(a);}if(q.lastError().isValid())return fallo(errorBD);return resultado;
    }
    const auto error=validarMensaje(texto);if(!error.isEmpty())return fallo(error);
    if(envio){
        if(id<=0 || resultado.suspensionId!=id)return fallo("La suspensión cambió o tu cuenta ya fue reactivada. Pulsa Actualizar.");
        q.prepare("SELECT a.id FROM apelacion a JOIN deshabilitacion d ON d.id=a.deshabilitacion_id WHERE d.cliente_id=:id AND a.estado='PENDIENTE' FOR UPDATE");q.bindValue(":id",s.usuarioId);if(!q.exec())return fallo(errorBD);if(q.next())return fallo("Ya tienes una apelación pendiente. Espera su resolución.");q.finish();
        q.prepare("INSERT INTO apelacion(deshabilitacion_id,mensaje,estado,creada_en) VALUES(:id,:mensaje,'PENDIENTE',NOW())");q.bindValue(":id",id);q.bindValue(":mensaje",texto.trimmed());if(!q.exec() || !tx.commit())return fallo(errorBD);return resultado;
    }
    q.prepare(consulta+" AND a.id=:id FOR UPDATE");q.bindValue(":id",id);if(!q.exec())return fallo(errorBD);if(!q.next())return fallo("La apelación ya no está disponible.");const auto a=leer(q);q.finish();
    if(a.estado!="PENDIENTE" || a.revision!=revision || a.resueltaEn.isValid() || a.reactivadaEn.isValid())return fallo("La solicitud cambió o ya fue resuelta. Cierra el diálogo y pulsa Actualizar.");
    const auto e=suspension(a.clienteId);if(!e.isEmpty())return fallo(e);if(resultado.suspensionId!=a.suspensionId)return fallo("La apelación no corresponde a la suspensión vigente. Pulsa Actualizar.");
    q.prepare("SELECT a.id FROM apelacion a JOIN deshabilitacion d ON d.id=a.deshabilitacion_id WHERE d.cliente_id=:id AND a.estado='PENDIENTE' FOR UPDATE");q.bindValue(":id",a.clienteId);if(!q.exec())return fallo(errorBD);int pendientes=0;while(q.next())++pendientes;if(q.lastError().isValid())return fallo(errorBD);q.finish();if(pendientes!=1)return fallo("Hay solicitudes pendientes inconsistentes. Revisa los datos antes de resolver.");
    const bool aprobar=accion=="APROBAR_APELACION";const QString estado=aprobar?"APROBADA":"RECHAZADA";
    q.prepare("UPDATE apelacion SET estado=:estado,respuesta=:respuesta,resuelta_en=NOW(),resuelta_por=:actor WHERE id=:id AND estado='PENDIENTE'");q.bindValue(":estado",estado);q.bindValue(":respuesta",texto.trimmed());q.bindValue(":actor",s.usuarioId);q.bindValue(":id",id);if(!q.exec() || q.numRowsAffected()!=1)return fallo(errorBD);
    if(aprobar){q.prepare("UPDATE deshabilitacion SET reactivada_en=NOW() WHERE id=:id AND reactivada_en IS NULL");q.bindValue(":id",a.suspensionId);if(!q.exec() || q.numRowsAffected()!=1)return fallo(errorBD);}
    const QJsonObject antes{{"estado",a.estado},{"deshabilitacion_id",a.suspensionId},{"cliente_id",a.clienteId},{"suspension_abierta",true}};
    auto despues=antes;despues.insert("estado",estado);despues.insert("suspension_abierta",!aprobar);despues.insert("respuesta",texto.trimmed());
    q.prepare("INSERT INTO actividad_administrativa(administrador_id,accion,entidad,entidad_id,descripcion,antes,despues,creada_en) VALUES(:actor,:accion,'apelacion',:id,:descripcion,:antes,:despues,NOW())");q.bindValue(":actor",s.usuarioId);q.bindValue(":accion",accion);q.bindValue(":id",id);q.bindValue(":descripcion",aprobar?"Apelación aprobada y suspensión cerrada":"Apelación rechazada; suspensión vigente");q.bindValue(":antes",QString::fromUtf8(QJsonDocument(antes).toJson(QJsonDocument::Compact)));q.bindValue(":despues",QString::fromUtf8(QJsonDocument(despues).toJson(QJsonDocument::Compact)));if(!q.exec() || !tx.commit())return fallo(errorBD);
    return resultado;
}
