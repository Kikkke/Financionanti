#include "ServicioClientes.h"
#include "CamposNombre.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QCryptographicHash>

QString ClienteAdministrado::completo() const {return nombreCompleto(nombre,paterno,materno);}
QString ClienteAdministrado::estado() const {
    if(suspendidoEn.isValid())return "Deshabilitada";
    return ultimo.isValid() && ultimo.date()>=QDate::currentDate().addMonths(-6)?"Activo":"Inactivo";
}
namespace {
const QString errorBD="No se pudo completar la operación. Revisa la conexión y vuelve a consultar los datos.";
ResultadoClientes fallo(const QString &s){ResultadoClientes r;r.error=s;return r;}
struct Operacion {
    QSqlDatabase bd;bool bloqueo=false,abierta=false;
    explicit Operacion(QSqlDatabase base):bd(base){
        // El mismo bloqueo que registro/perfil: evita correos duplicados entre esos flujos.
        QSqlQuery q(bd);bloqueo=q.exec("SELECT GET_LOCK(CONCAT(DATABASE(), ':registro'),5)") && q.next() && q.value(0).toInt()==1;
        if(bloqueo)abierta=bd.transaction();
    }
    ~Operacion(){if(abierta)bd.rollback();if(bloqueo){QSqlQuery q(bd);q.exec("DO RELEASE_LOCK(CONCAT(DATABASE(), ':registro'))");}}
    bool commit(){if(!bd.commit())return false;abierta=false;return true;}
};
bool autorizar(QSqlDatabase bd,const Sesion &s,const QString &folio,bool requiereFolio){
    if(!s.valida() || s.rol!=Rol::Administrador || s.restringida)return false;
    QSqlQuery q(bd);q.prepare("SELECT a.folio FROM usuario u JOIN administrador a ON a.usuario_id=u.id WHERE u.id=:id AND a.eliminado_en IS NULL AND NOT EXISTS(SELECT 1 FROM cliente WHERE usuario_id=u.id) FOR UPDATE");q.bindValue(":id",s.usuarioId);
    return q.exec() && q.next() && (!requiereFolio || (!folio.trimmed().isEmpty() && q.value(0).toString()==folio.trimmed().toUpper()));
}
QByteArray json(const QJsonObject &o){return QJsonDocument(o).toJson(QJsonDocument::Compact);}
QByteArray huella(const QByteArray &s){return QCryptographicHash::hash(s,QCryptographicHash::Sha256);}
QJsonObject perfil(const ClienteAdministrado &c){return {{"nombre",c.nombre},{"paterno",c.paterno},{"materno",c.materno},{"correo",c.correo},{"nacimiento",c.nacimiento.toString(Qt::ISODate)}};}
QJsonObject prestamo(const DetalleAmortizacion &s){
    QJsonArray cuotas;for(const auto &c:s.cuotas)cuotas.append(QJsonObject{{"numero",c.numero},{"interes",MotorPrestamo::decimal(c.interes)},{"capital",MotorPrestamo::decimal(c.capital)}});
    return {{"nombre",s.nombre},{"monto",MotorPrestamo::decimal(s.monto)},{"tasa_diezmilesimas",s.tasaDiezmilesimas},{"meses",s.meses},{"intereses",MotorPrestamo::decimal(s.intereses)},{"total",MotorPrestamo::decimal(s.total)},{"cuotas",cuotas},{"eliminada",false}};
}
bool auditar(QSqlDatabase bd,const Sesion &s,const QString &accion,const QString &entidad,int id,const QString &descripcion,const QJsonObject &antes,const QJsonObject &despues){
    QSqlQuery q(bd);q.prepare("INSERT INTO actividad_administrativa(administrador_id,accion,entidad,entidad_id,descripcion,antes,despues,creada_en) VALUES(:actor,:accion,:entidad,:id,:descripcion,:antes,:despues,NOW())");
    q.bindValue(":actor",s.usuarioId);q.bindValue(":accion",accion);q.bindValue(":entidad",entidad);q.bindValue(":id",id);q.bindValue(":descripcion",descripcion);q.bindValue(":antes",QString::fromUtf8(json(antes)));q.bindValue(":despues",QString::fromUtf8(json(despues)));return q.exec();
}
ClienteAdministrado registro(const QSqlQuery &q){
    ClienteAdministrado c;c.id=q.value(0).toInt();c.nombre=q.value(1).toString();c.paterno=q.value(2).toString();c.materno=q.value(3).toString();c.correo=q.value(4).toString();c.nacimiento=q.value(5).toDate();c.foto=q.value(6).toString();c.ultimo=q.value(7).toDateTime();return c;
}
const QString columnas="SELECT u.id,u.nombre,u.apellido_paterno,u.apellido_materno,u.correo,u.nacimiento,u.foto_ruta,u.ultimo_acceso";
}
ResultadoClientes ServicioClientes::listar(const Sesion &s){return ejecutar(s,{},0,"LISTAR");}
ResultadoClientes ServicioClientes::consultar(const Sesion &s,int id){return ejecutar(s,{},id,"CONSULTAR");}
ResultadoClientes ServicioClientes::editarPerfil(const Sesion &s,const QString &f,int id,const QByteArray &r,const DatosRegistro &d,const CodigoCorreo &codigo){
    // El código del correo nuevo se revisa aquí y se gasta al guardar.
    if(codigo.id){const auto c=ServicioVerificacion(bd).comprobar(codigo.id,d.correo,ProcesoCodigo::CambioCorreo,codigo.codigo,false);if(!c.correcto())return fallo(c.error);}
    return ejecutar(s,f,id,"EDITAR_CLIENTE",r,d,0,{},{},codigo.id);
}
ResultadoClientes ServicioClientes::deshabilitar(const Sesion &s,const QString &f,int id,const QString &m){return ejecutar(s,f,id,"DESHABILITAR_CLIENTE",{},{},0,{},m);}
ResultadoClientes ServicioClientes::editarSimulacion(const Sesion &s,const QString &f,int id,int sim,const QByteArray &r,const CondicionesPrestamo &d){return ejecutar(s,f,id,"EDITAR_SIMULACION",r,{},sim,d);}
ResultadoClientes ServicioClientes::eliminarSimulacion(const Sesion &s,const QString &f,int id,int sim,const QByteArray &r){return ejecutar(s,f,id,"ELIMINAR_SIMULACION",r,{},sim);}
ResultadoClientes ServicioClientes::ejecutar(const Sesion &s,const QString &folio,int id,const QString &accion,const QByteArray &revision,const DatosRegistro &datos,int simId,const CondicionesPrestamo &condiciones,const QString &motivo,int codigoId){
    Operacion tx(bd);if(!tx.abierta)return fallo(errorBD);
    if(!autorizar(bd,s,folio,accion!="LISTAR" && accion!="CONSULTAR"))return fallo("No se pudo autorizar la operación. Usa el folio del administrador de la sesión vigente.");
    QSqlQuery q(bd);ResultadoClientes r;
    if(accion=="LISTAR"){
        if(!q.exec(columnas+",(SELECT COUNT(*) FROM simulacion WHERE cliente_id=u.id AND eliminada_en IS NULL),(SELECT MAX(creada_en) FROM deshabilitacion WHERE cliente_id=u.id AND reactivada_en IS NULL) FROM usuario u JOIN cliente c ON c.usuario_id=u.id WHERE NOT EXISTS(SELECT 1 FROM administrador WHERE usuario_id=u.id) ORDER BY u.id"))return fallo(errorBD);
        while(q.next()){auto c=registro(q);c.simulaciones=q.value(8).toInt();c.suspendidoEn=q.value(9).toDateTime();r.clientes.append(c);}if(q.lastError().isValid())return fallo(errorBD);return r;
    }
    q.prepare(columnas+",u.password_hash FROM usuario u JOIN cliente c ON c.usuario_id=u.id WHERE u.id=:id AND NOT EXISTS(SELECT 1 FROM administrador WHERE usuario_id=u.id) FOR UPDATE");q.bindValue(":id",id);
    if(!q.exec())return fallo(errorBD);if(!q.next())return fallo("El cliente ya no está disponible.");
    auto cliente=registro(q);QString hash=q.value(8).toString();cliente.revision=huella(json(perfil(cliente))+hash.toUtf8());q.finish();
    q.prepare("SELECT motivo,creada_en FROM deshabilitacion WHERE cliente_id=:id AND reactivada_en IS NULL ORDER BY id DESC FOR UPDATE");q.bindValue(":id",id);if(!q.exec())return fallo(errorBD);
    if(q.next()){cliente.motivo=q.value(0).toString();cliente.suspendidoEn=q.value(1).toDateTime();}q.finish();
    if(accion=="CONSULTAR"){
        q.prepare("SELECT id FROM simulacion WHERE cliente_id=:id AND eliminada_en IS NULL ORDER BY id FOR UPDATE");q.bindValue(":id",id);if(!q.exec())return fallo(errorBD);QVector<int> ids;while(q.next())ids.append(q.value(0).toInt());if(q.lastError().isValid())return fallo(errorBD);q.finish();
        for(int sim:ids){auto d=ServicioAmortizacion(bd).leerGuardada(sim,id);if(!d.correcto())return fallo(d.error);r.simulaciones.append({d.detalle,huella(json(prestamo(d.detalle)))});}
        cliente.simulaciones=ids.size();r.ficha=cliente;return r;
    }
    QJsonObject antes,despues;QString entidad="cliente";int objetivo=id;
    if(accion=="EDITAR_CLIENTE"){
        QString error=Validaciones::perfil(datos);bool cambiaClave=!datos.clave.isEmpty() || !datos.confirmacion.isEmpty();
        if(error.isEmpty() && cambiaClave){error=Validaciones::clave(datos.clave);if(error.isEmpty() && datos.clave!=datos.confirmacion)error="Las contraseñas no coinciden.";}if(!error.isEmpty())return fallo(error);
        if(revision!=cliente.revision)return fallo("Los datos del cliente cambiaron. Cierra y vuelve a consultar la ficha antes de editar.");
        antes=perfil(cliente);const QString correoAnterior=cliente.correo.trimmed().toLower();auto normalizar=[](const QString &v){return v.normalized(QString::NormalizationForm_C).simplified();};
        cliente.nombre=normalizar(datos.nombre);cliente.paterno=normalizar(datos.paterno);cliente.materno=normalizar(datos.materno);cliente.correo=datos.correo.trimmed().toLower();cliente.nacimiento=datos.nacimiento;despues=perfil(cliente);
        if(cambiaClave){if(Claves::verificar(datos.clave,hash))return fallo("La nueva contraseña debe ser diferente de la actual.");hash=Claves::proteger(datos.clave);if(hash.isEmpty())return fallo(errorBD);}
        if(antes==despues && !cambiaClave)return fallo("No hay cambios para guardar.");
        q.prepare("SELECT id FROM usuario WHERE LOWER(TRIM(correo))=:correo AND id<>:id FOR UPDATE");q.bindValue(":correo",cliente.correo);q.bindValue(":id",id);if(!q.exec())return fallo(errorBD);if(q.next())return fallo("Ese correo ya está registrado en otra cuenta.");q.finish();
        if(cliente.correo!=correoAnterior && !ServicioVerificacion(bd).marcarUsado(codigoId))return fallo("Confirma el correo nuevo con el código que llega a él.");
        q.prepare("UPDATE usuario SET nombre=:n,apellido_paterno=:p,apellido_materno=:m,correo=:c,nacimiento=:f,password_hash=:h WHERE id=:id");q.bindValue(":n",cliente.nombre);q.bindValue(":p",cliente.paterno);q.bindValue(":m",cliente.materno);q.bindValue(":c",cliente.correo);q.bindValue(":f",cliente.nacimiento);q.bindValue(":h",hash);q.bindValue(":id",id);if(!q.exec())return fallo(errorBD);
        despues.insert("contrasena_modificada",cambiaClave);
    }else if(accion=="DESHABILITAR_CLIENTE"){
        if(motivo!="Inactividad" && motivo!="Uso inapropiado")return fallo("Selecciona un motivo válido.");if(cliente.suspendidoEn.isValid())return fallo("El cliente ya está deshabilitado.");
        antes={{"estado",cliente.estado()}};despues={{"estado","Deshabilitada"},{"motivo",motivo}};
        q.prepare("INSERT INTO deshabilitacion(cliente_id,motivo,creada_en) VALUES(:id,:motivo,NOW())");q.bindValue(":id",id);q.bindValue(":motivo",motivo);if(!q.exec())return fallo(errorBD);
    }else{
        auto lectura=ServicioAmortizacion(bd).leerGuardada(simId,id);if(!lectura.correcto())return fallo(lectura.error);
        antes=prestamo(lectura.detalle);if(revision!=huella(json(antes)))return fallo("La simulación cambió. Cierra y vuelve a consultar la ficha antes de continuar.");entidad="simulacion";objetivo=simId;
        if(accion=="ELIMINAR_SIMULACION"){
            despues=antes;despues.insert("eliminada",true);q.prepare("UPDATE simulacion SET eliminada_en=NOW(),actualizada_en=NOW() WHERE id=:sim AND cliente_id=:cliente AND eliminada_en IS NULL");q.bindValue(":sim",simId);q.bindValue(":cliente",id);if(!q.exec() || q.numRowsAffected()!=1)return fallo(errorBD);
        }else{
            const auto calculo=MotorPrestamo::calcular(condiciones);if(!calculo.valido())return fallo(calculo.error);
            const auto &d=calculo.condiciones;const auto &vieja=lectura.detalle;
            if(d.nombre==vieja.nombre && d.monto==vieja.monto && d.tasa*100==vieja.tasaDiezmilesimas && d.meses==vieja.meses)return fallo("No hay cambios para guardar.");
            q.prepare("UPDATE simulacion SET nombre=:n,monto=:m,tasa_anual=:t,meses=:p,actualizada_en=NOW() WHERE id=:sim AND cliente_id=:cliente AND eliminada_en IS NULL");q.bindValue(":n",d.nombre);q.bindValue(":m",MotorPrestamo::decimal(d.monto));q.bindValue(":t",MotorPrestamo::decimal(d.tasa));q.bindValue(":p",d.meses);q.bindValue(":sim",simId);q.bindValue(":cliente",id);if(!q.exec() || q.numRowsAffected()!=1)return fallo(errorBD);
            q.prepare("DELETE FROM cuota WHERE simulacion_id=:id");q.bindValue(":id",simId);if(!q.exec())return fallo(errorBD);
            q.prepare("INSERT INTO cuota(simulacion_id,numero,interes,abono_capital) VALUES(:id,:n,:i,:c)");for(const auto &c:calculo.cuotas){q.bindValue(":id",simId);q.bindValue(":n",c.numero);q.bindValue(":i",MotorPrestamo::decimal(c.interes));q.bindValue(":c",MotorPrestamo::decimal(c.capital));if(!q.exec())return fallo(errorBD);}
            auto nueva=ServicioAmortizacion(bd).leerGuardada(simId,id);if(!nueva.correcto())return fallo(nueva.error);despues=prestamo(nueva.detalle);
        }
    }
    if(!auditar(bd,s,accion,entidad,objetivo,"Gestión del cliente: "+cliente.completo(),antes,despues) || !tx.commit())return fallo(errorBD);
    return r;
}
