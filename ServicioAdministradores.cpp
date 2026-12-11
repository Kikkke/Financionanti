#include "ServicioAdministradores.h"
#include "PlantillaCorreo.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QJsonDocument>
#include <QJsonObject>
#include <QCryptographicHash>
#include <QRandomGenerator>

QString AdministradorGestion::completo() const {return QStringList{nombre,paterno,materno}.join(' ').simplified();}
namespace {
const QString errorBD="No se pudo completar la operación. Revisa la conexión y vuelve a consultar los datos.";
ResultadoAdministradores fallo(const QString &s){ResultadoAdministradores r;r.error=s;return r;}
struct Transaccion {
    QSqlDatabase bd;bool abierta=false,bloqueo=false;
    explicit Transaccion(QSqlDatabase base):bd(base){QSqlQuery q(bd);bloqueo=q.exec("SELECT GET_LOCK(CONCAT(DATABASE(), ':registro'),5)") && q.next() && q.value(0).toInt()==1;if(bloqueo)abierta=bd.transaction();}
    ~Transaccion(){if(abierta)bd.rollback();if(bloqueo){QSqlQuery q(bd);q.exec("DO RELEASE_LOCK(CONCAT(DATABASE(), ':registro'))");}}
    bool commit(){if(!bd.commit())return false;abierta=false;return true;}
};
QString normalizar(const QString &s){return s.normalized(QString::NormalizationForm_C).simplified();}
QString prefijo(const QString &n){QString r;for(QChar c:n.normalized(QString::NormalizationForm_D).toUpper())if(c>='A' && c<='Z')r+=c;return r.left(3);}
QJsonObject datosJson(const AdministradorGestion &a){return {{"nombre",a.nombre},{"paterno",a.paterno},{"materno",a.materno},{"correo",a.correo},{"nacimiento",a.nacimiento.toString(Qt::ISODate)},{"eliminado",false}};}
QByteArray serializar(const QJsonObject &o){return QJsonDocument(o).toJson(QJsonDocument::Compact);}
QByteArray revision(const AdministradorGestion &a,const QString &hash){return QCryptographicHash::hash(serializar(datosJson(a))+hash.toUtf8(),QCryptographicHash::Sha256);}
AdministradorGestion registro(const QSqlQuery &q){AdministradorGestion a;a.id=q.value(0).toInt();a.nombre=q.value(1).toString();a.paterno=q.value(2).toString();a.materno=q.value(3).toString();a.correo=q.value(4).toString();a.nacimiento=q.value(5).toDate();a.foto=q.value(6).toString();return a;}
const QString columnas="SELECT u.id,u.nombre,u.apellido_paterno,u.apellido_materno,u.correo,u.nacimiento,u.foto_ruta";
const QString unionAdmin=" FROM usuario u JOIN administrador a ON a.usuario_id=u.id WHERE a.eliminado_en IS NULL AND NOT EXISTS(SELECT 1 FROM cliente WHERE usuario_id=u.id)";
bool evento(QSqlDatabase bd,int actor,const QString &accion,int id,const QJsonObject &antes,const QJsonObject &despues){
    QSqlQuery q(bd);q.prepare("INSERT INTO actividad_administrativa(administrador_id,accion,entidad,entidad_id,descripcion,antes,despues,creada_en) VALUES(:actor,:accion,'administrador',:id,:descripcion,:antes,:despues,NOW())");
    q.bindValue(":actor",actor);q.bindValue(":accion",accion);q.bindValue(":id",id);q.bindValue(":descripcion",accion=="REVELAR_FOLIO"?"Revelación del folio propio confirmada con un código enviado a su correo":"Gestión de cuenta administrativa");q.bindValue(":antes",QString::fromUtf8(serializar(antes)));q.bindValue(":despues",QString::fromUtf8(serializar(despues)));return q.exec();
}
}
QString ServicioAdministradores::validarDatos(const DatosRegistro &d,bool alta){
    QString e=Validaciones::perfil(d);if(e.isEmpty() && alta && prefijo(d.nombre).size()!=3)e="El nombre debe contener al menos tres letras que se puedan normalizar a A–Z para generar el folio.";
    if(e.isEmpty() && (alta || !d.clave.isEmpty() || !d.confirmacion.isEmpty())){e=Validaciones::clave(d.clave);if(e.isEmpty() && d.clave!=d.confirmacion)e="Las contraseñas no coinciden.";}return e;
}
ResultadoAdministradores ServicioAdministradores::listar(const Sesion &s){return ejecutar(s,{},"LISTAR");}
ResultadoAdministradores ServicioAdministradores::consultar(const Sesion &s,int id){return ejecutar(s,{},"CONSULTAR",id);}
ResultadoAdministradores ServicioAdministradores::crear(const Sesion &s,const QString &f,const DatosRegistro &d){return ejecutar(s,f,"ALTA_ADMINISTRADOR",0,{},d);}
ResultadoAdministradores ServicioAdministradores::editar(const Sesion &s,const QString &f,int id,const QByteArray &r,const DatosRegistro &d,const CodigoCorreo &codigo,const QString &actual){
    // El código del correo nuevo se revisa aquí y se gasta al guardar.
    if(codigo.id){const auto c=ServicioVerificacion(bd).comprobar(codigo.id,d.correo,ProcesoCodigo::CambioCorreo,codigo.codigo,false);if(!c.correcto())return fallo(c.error);}
    const auto resultado=ejecutar(s,f,"EDITAR_ADMINISTRADOR",id,r,d,codigo.id,actual);
    // El cambio ya está guardado: si el aviso no puede enviarse, no se deshace.
    if(correos && !resultado.correoAnterior.isEmpty())correos->enviar(avisoCambioCorreo(resultado.correoAnterior));
    return resultado;
}
ResultadoAdministradores ServicioAdministradores::eliminar(const Sesion &s,const QString &f,int id){return ejecutar(s,f,"ELIMINAR_ADMINISTRADOR",id);}
ResultadoAdministradores ServicioAdministradores::revelarPropio(const Sesion &s,const CodigoCorreo &codigo){
    const auto c=ServicioAcceso(bd).comprobarRevelarFolio(s,codigo.id,codigo.codigo);if(!c.error.isEmpty())return fallo(c.error);
    return ejecutar(s,{},"REVELAR_FOLIO",s.usuarioId,{},{},codigo.id);
}
ResultadoAdministradores ServicioAdministradores::ejecutar(const Sesion &s,const QString &folio,const QString &accion,int id,const QByteArray &esperada,const DatosRegistro &d,int codigoId,const QString &actual){
    if(!s.valida() || s.rol!=Rol::Administrador || s.restringida)return fallo("Tu sesión no tiene permisos administrativos.");
    Transaccion tx(bd);if(!tx.abierta)return fallo(errorBD);QSqlQuery q(bd);
    q.prepare("SELECT a.folio"+unionAdmin+" AND u.id=:id FOR UPDATE");q.bindValue(":id",s.usuarioId);if(!q.exec())return fallo(errorBD);if(!q.next())return fallo("Tu cuenta administrativa ya no está disponible. Vuelve a iniciar sesión.");const QString folioPropio=q.value(0).toString();q.finish();
    // Ver información y editar la cuenta propia no piden folio; lo que afecta a otra cuenta, sí.
    const bool propia=id==s.usuarioId;
    const bool pideFolio=accion=="ALTA_ADMINISTRADOR" || accion=="ELIMINAR_ADMINISTRADOR" || (accion=="EDITAR_ADMINISTRADOR" && !propia);
    if(pideFolio && (folio.trimmed().isEmpty() || folio.trimmed().toUpper()!=folioPropio))return fallo("Ingresa el folio del administrador que tiene la sesión activa.");
    ResultadoAdministradores r;
    if(accion=="LISTAR"){
        if(!q.exec(columnas+unionAdmin+" ORDER BY u.nombre,u.apellido_paterno,u.apellido_materno,u.id"))return fallo(errorBD);while(q.next())r.registros.append(registro(q));if(q.lastError().isValid())return fallo(errorBD);return r;
    }
    if(accion=="REVELAR_FOLIO"){
        if(!ServicioVerificacion(bd).marcarUsado(codigoId))return fallo("Confirma con el código que llega a tu correo.");
        if(!evento(bd,s.usuarioId,accion,s.usuarioId,{},{{"autorizado",true}}) || !tx.commit())return fallo(errorBD);r.folioEntregado=folioPropio;return r;
    }
    AdministradorGestion a;QString hash;QJsonObject antes,despues;
    if(accion!="ALTA_ADMINISTRADOR"){
        q.prepare(columnas+",u.password_hash"+unionAdmin+" AND u.id=:id FOR UPDATE");q.bindValue(":id",id);if(!q.exec())return fallo(errorBD);if(!q.next())return fallo("El administrador ya no está disponible.");a=registro(q);hash=q.value(7).toString();a.revision=revision(a,hash);q.finish();
        if(accion=="CONSULTAR"){r.ficha=a;return r;}
        antes=datosJson(a);
    }
    if(accion=="ELIMINAR_ADMINISTRADOR"){
        if(propia)return fallo("No puedes eliminar tu propia cuenta administrativa.");
        if(!q.exec("SELECT usuario_id FROM administrador WHERE eliminado_en IS NULL ORDER BY usuario_id FOR UPDATE"))return fallo(errorBD);int total=0;while(q.next())++total;if(q.lastError().isValid())return fallo(errorBD);q.finish();if(total<=1)return fallo("Debe conservarse al menos un administrador vigente.");
        q.prepare("UPDATE administrador SET eliminado_en=NOW() WHERE usuario_id=:id AND eliminado_en IS NULL");q.bindValue(":id",id);if(!q.exec() || q.numRowsAffected()!=1)return fallo(errorBD);despues=antes;despues.insert("eliminado",true);
    }else{
        const bool alta=accion=="ALTA_ADMINISTRADOR",cambiaClave=alta || !d.clave.isEmpty() || !d.confirmacion.isEmpty();const auto error=validarDatos(d,alta);if(!error.isEmpty())return fallo(error);
        if(!alta && esperada!=a.revision)return fallo("Los datos cambiaron. Cierra y vuelve a consultar la ficha antes de editar.");
        const QString correoAnterior=a.correo.trimmed().toLower();a.nombre=normalizar(d.nombre);a.paterno=normalizar(d.paterno);a.materno=normalizar(d.materno);a.correo=d.correo.trimmed().toLower();a.nacimiento=d.nacimiento;despues=datosJson(a);
        const bool cambiaCorreo=!alta && a.correo!=correoAnterior;
        if(propia && (cambiaClave || cambiaCorreo) && !Claves::verificar(actual,hash))return fallo("La contraseña actual no es correcta.");
        if(propia && cambiaCorreo)r.correoAnterior=correoAnterior;
        if(!alta && antes==despues && !cambiaClave)return fallo("No hay cambios para guardar.");
        q.prepare("SELECT id FROM usuario WHERE LOWER(TRIM(correo))=:correo AND id<>:id FOR UPDATE");q.bindValue(":correo",a.correo);q.bindValue(":id",alta?0:id);if(!q.exec())return fallo(errorBD);if(q.next())return fallo("Ese correo ya está registrado en otra cuenta.");q.finish();
        if(cambiaCorreo && !ServicioVerificacion(bd).marcarUsado(codigoId))return fallo("Confirma el correo nuevo con el código que llega a él.");
        if(cambiaClave){if(!alta && Claves::verificar(d.clave,hash))return fallo("La nueva contraseña debe ser diferente de la actual.");hash=Claves::proteger(d.clave);if(hash.isEmpty())return fallo(errorBD);}
        QString generado;
        if(alta){
            for(int intento=0;intento<100;++intento){generado=prefijo(a.nombre)+a.nacimiento.toString("ddMMyy");for(int i=0;i<2;++i)generado+=QChar('A'+QRandomGenerator::system()->bounded(26));for(int i=0;i<2;++i)generado+=QChar('0'+QRandomGenerator::system()->bounded(10));q.prepare("SELECT usuario_id FROM administrador WHERE folio=:folio FOR UPDATE");q.bindValue(":folio",generado);if(!q.exec())return fallo(errorBD);if(!q.next())break;generado.clear();}q.finish();if(generado.isEmpty())return fallo("No se pudo generar un folio único. Intenta de nuevo.");
            q.prepare("INSERT INTO usuario(nombre,apellido_paterno,apellido_materno,correo,nacimiento,password_hash,creado_en) VALUES(:n,:p,:m,:c,:f,:h,NOW())");
        }else q.prepare("UPDATE usuario SET nombre=:n,apellido_paterno=:p,apellido_materno=:m,correo=:c,nacimiento=:f,password_hash=:h WHERE id=:id");
        q.bindValue(":n",a.nombre);q.bindValue(":p",a.paterno);q.bindValue(":m",a.materno);q.bindValue(":c",a.correo);q.bindValue(":f",a.nacimiento);q.bindValue(":h",hash);if(!alta)q.bindValue(":id",id);if(!q.exec())return fallo(errorBD);
        if(alta){id=q.lastInsertId().toInt();a.id=id;q.prepare("INSERT INTO administrador(usuario_id,folio) VALUES(:id,:folio)");q.bindValue(":id",id);q.bindValue(":folio",generado);if(!q.exec())return fallo(errorBD);r.folioEntregado=generado;}
        a.revision=revision(a,hash);despues.insert("contrasena_modificada",cambiaClave);
    }
    if(!evento(bd,s.usuarioId,accion,id,antes,despues) || !tx.commit())return fallo(errorBD);
    r.ficha=a;return r;
}
