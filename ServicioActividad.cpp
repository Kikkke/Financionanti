#include "ServicioActividad.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QSet>
#include <QMap>

namespace {
ResultadoActividad fallo(const QString &e){ResultadoActividad r;r.error=e;return r;}
const QString errorBD="No se pudo consultar la actividad. Revisa la conexión y pulsa Actualizar.";
struct Lectura {
    QSqlDatabase bd;bool abierta;
    explicit Lectura(QSqlDatabase b):bd(b),abierta(bd.transaction()){}
    ~Lectura(){if(abierta)bd.rollback();}
};
// Lista de campos de auditoría de los servicios actuales. Nunca muestra credenciales
// ni interpreta texto arbitrario como HTML o como una consulta al estado actual.
QJsonValue filtrarJson(const QJsonValue &v){
    static const QSet<QString> permitidos={"nombre","paterno","materno","correo","nacimiento","eliminado","eliminada","contrasena_modificada","autorizado","estado","motivo","monto","tasa_diezmilesimas","meses","intereses","total","cuotas","numero","interes","capital","cliente_id","deshabilitacion_id","suspension_abierta","respuesta"};
    if(v.isObject()){QJsonObject r;const auto o=v.toObject();for(auto i=o.begin();i!=o.end();++i)if(permitidos.contains(i.key()))r.insert(i.key(),filtrarJson(i.value()));return r;}
    if(v.isArray()){QJsonArray r;for(auto x:v.toArray())r.append(filtrarJson(x));return r;}
    return v;
}
QString instantanea(const QString &s){
    if(s.trimmed().isEmpty())return "Sin instantánea registrada.";
    QJsonParseError error;const auto doc=QJsonDocument::fromJson(s.toUtf8(),&error);
    if(error.error!=QJsonParseError::NoError || !doc.isObject())return "La instantánea no tiene un formato reconocido.";
    const auto limpio=filtrarJson(doc.object()).toObject();
    return limpio.isEmpty()?"Sin campos disponibles para mostrar.":QString::fromUtf8(QJsonDocument(limpio).toJson(QJsonDocument::Indented));
}
const QString uniones=
    " FROM actividad_administrativa e LEFT JOIN usuario actor ON actor.id=e.administrador_id "
    "LEFT JOIN administrador rolactor ON rolactor.usuario_id=e.administrador_id "
    "LEFT JOIN usuario autoriza ON autoriza.id=e.autorizador_id "
    "LEFT JOIN usuario cuenta ON e.entidad IN ('usuario','cliente','administrador') AND cuenta.id=e.entidad_id "
    "LEFT JOIN simulacion sim ON e.entidad='simulacion' AND sim.id=e.entidad_id "
    "LEFT JOIN apelacion ap ON e.entidad='apelacion' AND ap.id=e.entidad_id "
    "LEFT JOIN deshabilitacion suspension ON suspension.id=ap.deshabilitacion_id "
    "LEFT JOIN usuario titular ON titular.id=CASE WHEN e.entidad='simulacion' THEN sim.cliente_id WHEN e.entidad='apelacion' THEN suspension.cliente_id END ";
const QString nombreActor="COALESCE(NULLIF(TRIM(CONCAT_WS(' ',actor.nombre,actor.apellido_paterno,actor.apellido_materno)),''),'Administrador no disponible')";
const QString objetivo="COALESCE(NULLIF(TRIM(CONCAT_WS(' ',cuenta.nombre,cuenta.apellido_paterno,cuenta.apellido_materno)),''),NULLIF(TRIM(CONCAT_WS(' · ',sim.nombre,CONCAT_WS(' ',titular.nombre,titular.apellido_paterno,titular.apellido_materno))),''),CONCAT(COALESCE(e.entidad,'Registro'),' #',COALESCE(e.entidad_id,0)))";
const QString columnas="SELECT e.id,e.administrador_id,e.entidad_id,e.creada_en,"+nombreActor+",CONCAT_WS(' ',autoriza.nombre,autoriza.apellido_paterno,autoriza.apellido_materno),e.accion,e.entidad,"+objetivo+",e.descripcion";
EventoAdministrativo leer(const QSqlQuery &q){EventoAdministrativo e;e.id=q.value(0).toInt();e.actorId=q.value(1).toInt();e.objetivoId=q.value(2).toInt();e.fecha=q.value(3).toDateTime();e.responsable=q.value(4).toString();e.autorizador=q.value(5).toString();e.accion=q.value(6).toString();e.entidad=q.value(7).toString();e.objetivo=q.value(8).toString();e.descripcion=q.value(9).toString();return e;}
}
QString ServicioActividad::nombreAccion(const QString &s){
    static const QMap<QString,QString> nombres={{"ALTA_ADMINISTRADOR","Administrador creado"},{"EDITAR_ADMINISTRADOR","Administrador editado"},{"ELIMINAR_ADMINISTRADOR","Administrador eliminado"},{"EDITAR_CLIENTE","Cliente editado"},{"DESHABILITAR_CLIENTE","Cliente deshabilitado"},{"EDITAR_SIMULACION","Simulación editada"},{"ELIMINAR_SIMULACION","Simulación eliminada"},{"APROBAR_APELACION","Apelación aprobada"},{"RECHAZAR_APELACION","Apelación rechazada"},{"PERFIL","Perfil actualizado"},{"PERFIL_Y_CONTRASENA","Perfil y contraseña actualizados"},{"FOTO_PERFIL","Foto de perfil actualizada"},{"REVELAR_FOLIO","Folio propio consultado"}};
    return nombres.value(s,s.isEmpty()?"Acción sin identificar":s);
}
ResultadoActividad ServicioActividad::consultar(const Sesion &s,const FiltroActividad &f){return ejecutar(s,f,0);}
ResultadoActividad ServicioActividad::detalle(const Sesion &s,int id){if(id<=0)return fallo("Selecciona un registro de actividad válido.");return ejecutar(s,{},id);}
ResultadoActividad ServicioActividad::ejecutar(const Sesion &s,const FiltroActividad &f,int id){
    if(!s.valida() || s.rol!=Rol::Administrador || s.restringida)return fallo("Solo los administradores vigentes pueden consultar la actividad.");
    if(!id && (!f.desde.isValid() || !f.hasta.isValid() || f.desde>f.hasta || !f.hasta.addDays(1).isValid() || f.desde.year()<1000 || f.hasta.year()>9998))return fallo("Revisa las fechas: Desde no puede ser posterior a Hasta.");
    if(!id && (f.pagina<0 || f.administradorId<0 || f.buscar.size()>200 || f.accion.size()>64))return fallo("Los filtros de actividad no son válidos.");
    Lectura tx(bd);if(!tx.abierta)return fallo(errorBD);QSqlQuery q(bd);
    q.prepare("SELECT a.usuario_id FROM administrador a WHERE a.usuario_id=:id AND a.eliminado_en IS NULL AND NOT EXISTS(SELECT 1 FROM cliente WHERE usuario_id=a.usuario_id) FOR SHARE");q.bindValue(":id",s.usuarioId);if(!q.exec())return fallo(errorBD);if(!q.next())return fallo("Tu cuenta administrativa ya no está disponible. Vuelve a iniciar sesión.");q.finish();
    ResultadoActividad r;
    if(id){q.prepare(columnas+",e.antes,e.despues"+uniones+" WHERE e.id=:id");q.bindValue(":id",id);if(!q.exec())return fallo(errorBD);if(!q.next())return fallo("El evento ya no está disponible. Pulsa Actualizar.");r.detalle=leer(q);r.detalle.antes=instantanea(q.value(10).toString());r.detalle.despues=instantanea(q.value(11).toString());return r;}
    if(!q.exec("SELECT DISTINCT e.administrador_id,"+nombreActor+",rolactor.eliminado_en"+uniones+" WHERE e.administrador_id IS NOT NULL ORDER BY 2,1"))return fallo(errorBD);
    while(q.next())r.actores.append({q.value(0).toInt(),q.value(1).toString()+(q.value(2).isNull()?QString():" (baja)")});if(q.lastError().isValid())return fallo(errorBD);q.finish();
    if(!q.exec("SELECT DISTINCT accion FROM actividad_administrativa WHERE accion IS NOT NULL ORDER BY accion"))return fallo(errorBD);while(q.next())r.acciones.append(q.value(0).toString());if(q.lastError().isValid())return fallo(errorBD);q.finish();
    QString where=" WHERE e.creada_en>=:desde AND e.creada_en<:fin";
    if(f.administradorId)where+=" AND e.administrador_id=:actor";if(!f.accion.isEmpty())where+=" AND e.accion=:accion";
    if(!f.buscar.trimmed().isEmpty())where+=" AND LOCATE(:buscar,LOWER(CONCAT_WS(' ',"+nombreActor+",actor.correo,"+objetivo+",cuenta.correo,titular.correo,e.descripcion,e.accion)))>0";
    auto preparar=[&](const QString &sql){q.prepare(sql);q.bindValue(":desde",f.desde.toString(Qt::ISODate)+" 00:00:00");q.bindValue(":fin",f.hasta.addDays(1).toString(Qt::ISODate)+" 00:00:00");if(f.administradorId)q.bindValue(":actor",f.administradorId);if(!f.accion.isEmpty())q.bindValue(":accion",f.accion);if(!f.buscar.trimmed().isEmpty())q.bindValue(":buscar",f.buscar.trimmed().toLower());};
    preparar("SELECT COUNT(*),COUNT(DISTINCT e.administrador_id),COALESCE(SUM(e.accion IN ('APROBAR_APELACION','RECHAZAR_APELACION')),0)"+uniones+where);if(!q.exec() || !q.next())return fallo(errorBD);r.total=q.value(0).toInt();r.participantes=q.value(1).toInt();r.resueltas=q.value(2).toInt();q.finish();r.pagina=qMin(f.pagina,qMax(0,(r.total-1)/8));
    preparar(columnas+uniones+where+" ORDER BY e.creada_en DESC,e.id DESC LIMIT 8 OFFSET :offset");q.bindValue(":offset",qint64(r.pagina)*8);if(!q.exec())return fallo(errorBD);while(q.next())r.eventos.append(leer(q));if(q.lastError().isValid())return fallo(errorBD);return r;
}
