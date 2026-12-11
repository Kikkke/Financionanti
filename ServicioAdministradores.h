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
    // Si la cuenta propia cambió de correo, el que tenía antes.
    QString correoAnterior;
    bool correcto() const {return error.isEmpty();}
};
class ServicioAdministradores {
public:
    // El servicio de correo solo se usa para avisar que cambió el correo de la cuenta propia.
    explicit ServicioAdministradores(QSqlDatabase base,ServicioCorreo *servicioCorreo=nullptr):bd(base),correos(servicioCorreo){}
    ResultadoAdministradores listar(const Sesion &);
    ResultadoAdministradores consultar(const Sesion &,int id);
    ResultadoAdministradores crear(const Sesion &,const QString &folio,const DatosRegistro &);
    // El folio solo hace falta si la cuenta es de otro administrador. En la propia, cambiar la
    // contraseña o el correo pide la contraseña actual.
    ResultadoAdministradores editar(const Sesion &,const QString &folio,int id,const QByteArray &revision,const DatosRegistro &,const CodigoCorreo &codigo={},const QString &actual={});
    ResultadoAdministradores eliminar(const Sesion &,const QString &folio,int id);
    // «codigo» es el que llegó al correo de la cuenta (ServicioAcceso::iniciarRevelarFolio).
    ResultadoAdministradores revelarPropio(const Sesion &,const CodigoCorreo &codigo);
    static QString validarDatos(const DatosRegistro &,bool alta);
private:
    ResultadoAdministradores ejecutar(const Sesion &,const QString &folio,const QString &accion,int=0,const QByteArray & = {},const DatosRegistro & = {},int codigoId=0,const QString &actual={});
    QSqlDatabase bd;
    ServicioCorreo *correos;
};
