#pragma once
#include "Amortizacion.h"

struct ClienteAdministrado {
    int id=0,simulaciones=0;
    QString nombre,paterno,materno,correo,foto,motivo;
    QDate nacimiento;
    QDateTime ultimo,suspendidoEn;
    QByteArray revision;
    QString completo() const;
    QString estado() const;
};
struct SimulacionAdministrada {DetalleAmortizacion detalle;QByteArray revision;};
struct ResultadoClientes {
    QString error;
    QVector<ClienteAdministrado> clientes;
    ClienteAdministrado ficha;
    QVector<SimulacionAdministrada> simulaciones;
    bool correcto() const {return error.isEmpty();}
};
class ServicioClientes {
public:
    explicit ServicioClientes(QSqlDatabase base):bd(base){}
    // Ver no pide folio; todo lo que cambia datos del cliente, sí.
    ResultadoClientes listar(const Sesion &s);
    ResultadoClientes consultar(const Sesion &s,int id);
    ResultadoClientes editarPerfil(const Sesion &s,const QString &folio,int id,const QByteArray &revision,const DatosRegistro &datos,const CodigoCorreo &codigo={});
    ResultadoClientes deshabilitar(const Sesion &s,const QString &folio,int id,const QString &motivo);
    ResultadoClientes editarSimulacion(const Sesion &s,const QString &folio,int clienteId,int simId,const QByteArray &revision,const CondicionesPrestamo &datos);
    ResultadoClientes eliminarSimulacion(const Sesion &s,const QString &folio,int clienteId,int simId,const QByteArray &revision);
private:
    ResultadoClientes ejecutar(const Sesion &,const QString &,int,const QString &,const QByteArray & = {},const DatosRegistro & = {},int=0,const CondicionesPrestamo & = {},const QString & = {},int codigoId=0);
    QSqlDatabase bd;
};
