#pragma once
#include "ServicioActividad.h"
#include "Presentacion.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QLocale>
#include <QMap>

inline QString valorActividad(const QString &clave,const QJsonValue &v){
    if(v.isUndefined() || v.isNull())return "—";
    if(v.isBool())return v.toBool()?"Sí":"No";
    // Las instantáneas pueden contener importes como texto o como número JSON.
    // No redondear a enteros antes de aplicar el formato monetario.
    QString s=v.isString()?v.toString():QString::number(v.toDouble(),'g',17);
    if(clave=="nacimiento"){const auto d=QDate::fromString(s,Qt::ISODate);if(d.isValid())return d.toString("dd/MM/yyyy");}
    if(clave=="tasa_diezmilesimas")return QLocale(QLocale::Spanish,QLocale::Mexico).toString(s.toDouble()/10000.0,'f',2)+" % anual";
    if(QStringList{"monto","intereses","total","capital","interes"}.contains(clave)){bool ok;double n=s.toDouble(&ok);if(ok)return QLocale(QLocale::Spanish,QLocale::Mexico).toCurrencyString(n,"$")+" MXN";}
    if(s=="PENDIENTE")return "Pendiente";if(s=="APROBADA")return "Aprobada";if(s=="RECHAZADA")return "Rechazada";
    if(clave=="meses")s+=" meses";return s;
}
inline QString contenidoDetalleActividad(const EventoAdministrativo &e){
    const auto antes=QJsonDocument::fromJson(e.antes.toUtf8()).object(),despues=QJsonDocument::fromJson(e.despues.toUtf8()).object();
    QString h="<p><small>"+escaparTexto(e.fecha.toString("dd/MM/yyyy · HH:mm:ss"))+"</small></p><table width='100%' cellspacing='0' bgcolor='{realceFuerte}'><tr><td><small>RESPONSABLE</small><br><b>"+escaparTexto(e.responsable)+"</b></td></tr>";
    if(!e.autorizador.isEmpty())h+="<tr><td><small>AUTORIZÓ</small><br>"+escaparTexto(e.autorizador)+"</td></tr>";h+="</table><h3>Elemento afectado</h3><p>"+escaparTexto(e.objetivo)+"</p><h3>Descripción</h3><p>"+escaparTexto(e.descripcion)+"</p>";
    const QList<QPair<QString,QString>> campos={{"nombre","Nombre"},{"paterno","Apellido paterno"},{"materno","Apellido materno"},{"correo","Correo electrónico"},{"nacimiento","Nacimiento"},{"estado","Estado"},{"motivo","Motivo"},{"monto","Monto"},{"tasa_diezmilesimas","Tasa"},{"meses","Plazo"},{"intereses","Intereses totales"},{"total","Total por pagar"},{"suspension_abierta","Suspensión vigente"},{"eliminado","Cuenta dada de baja"},{"eliminada","Simulación eliminada"},{"contrasena_modificada","Cambio de contraseña"},{"autorizado","Autorización confirmada"},{"respuesta","Respuesta al cliente"}};
    QString filas;int cambios=0;for(const auto &c:campos){if(!antes.contains(c.first) && !despues.contains(c.first))continue;if(antes.value(c.first)==despues.value(c.first))continue;++cambios;filas+="<tr><td width='28%'><b>"+c.second+"</b></td><td width='36%' bgcolor='{realce}'>"+escaparTexto(valorActividad(c.first,antes.value(c.first)))+"</td><td width='36%' bgcolor='{acentoFondo}'>"+escaparTexto(valorActividad(c.first,despues.value(c.first)))+"</td></tr>";}
    h+="<h2>Cambios registrados</h2>";if(cambios)h+="<table width='100%' cellspacing='2'><tr><th>Dato</th><th>Antes</th><th>Después</th></tr>"+filas+"</table>";else h+="<p><small>Este evento no incluye cambios de campos para comparar. Consulta la descripción para conocer la acción realizada.</small></p>";
    const auto a=antes.value("cuotas").toArray(),d=despues.value("cuotas").toArray();if(!a.isEmpty() || !d.isEmpty()){
        h+="<h3>Cuotas registradas</h3><p><small>Importes en MXN · se conservan todas las cuotas de la operación.</small></p><table width='100%' cellspacing='2'><tr><th>Mes</th><th>Interés anterior</th><th>Capital anterior</th><th>Interés nuevo</th><th>Capital nuevo</th></tr>";
        for(int i=0;i<qMax(a.size(),d.size());++i){const auto x=i<a.size()?a[i].toObject():QJsonObject(),y=i<d.size()?d[i].toObject():QJsonObject();h+="<tr bgcolor='{realce}'><td>"+QString::number(i+1)+"</td>";for(const auto &v:{valorActividad("interes",x.value("interes")),valorActividad("capital",x.value("capital")),valorActividad("interes",y.value("interes")),valorActividad("capital",y.value("capital"))})h+="<td>"+escaparTexto(v)+"</td>";h+="</tr>";}h+="</table>";}
    return documentoVisual(h);
}
