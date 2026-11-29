#pragma once
#include "Acceso.h"
#include <QVector>

struct ApelacionGuardada {
    int id=0, clienteId=0, suspensionId=0;
    QString nombre, correo, motivo, mensaje, estado, respuesta, responsable;
    QDateTime suspendidaEn, creadaEn, resueltaEn, reactivadaEn;
    QByteArray revision;
};
struct ResultadoApelaciones {
    QString error, motivo;
    QVector<ApelacionGuardada> registros;
    int suspensionId=0;
    QDateTime suspendidaEn;
    bool pendiente=false;
    bool correcto() const {return error.isEmpty();}
};
class ServicioApelaciones {
public:
    explicit ServicioApelaciones(QSqlDatabase base):bd(base){}
    ResultadoApelaciones listar(const Sesion &);
    ResultadoApelaciones enviar(const Sesion &,int suspension,const QString &mensaje);
    ResultadoApelaciones resolver(const Sesion &,const QString &folio,int apelacion,const QByteArray &revision,bool aprobar,const QString &respuesta);
    static QString validarMensaje(const QString &);
private:
    QSqlDatabase bd;
    ResultadoApelaciones ejecutar(const Sesion &,const QString &accion,int id=0,const QString &texto={},const QString &folio={},const QByteArray &revision={});
};
