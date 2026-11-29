#pragma once
#include "Acceso.h"
#include <QVector>
struct AdministradorGestion {
    int id=0;
    QString nombre,paterno,materno,correo,foto;
    QDate nacimiento;
    QByteArray revision;
    QString completo() const;
};
struct ResultadoAdministradores {
    QString error;
    QVector<AdministradorGestion> registros;
    AdministradorGestion ficha;
    // Solo se entrega después del commit de alta o revelación propia.
    QString folioEntregado;
    bool correcto() const {return error.isEmpty();}
};
class ServicioAdministradores {
public:
    explicit ServicioAdministradores(QSqlDatabase base):bd(base){}
    ResultadoAdministradores listar(const Sesion &);
    ResultadoAdministradores consultar(const Sesion &,const QString &folio,int id);
    ResultadoAdministradores crear(const Sesion &,const QString &folio,const DatosRegistro &);
    ResultadoAdministradores editar(const Sesion &,const QString &folio,int id,const QByteArray &revision,const DatosRegistro &);
    ResultadoAdministradores eliminar(const Sesion &,const QString &folio,int id);
    ResultadoAdministradores revelarPropio(const Sesion &,const QString &folioOtro);
    static QString validarDatos(const DatosRegistro &,bool alta);
private:
    ResultadoAdministradores ejecutar(const Sesion &,const QString &,const QString &,int=0,const QByteArray & = {},const DatosRegistro & = {});
    QSqlDatabase bd;
};
