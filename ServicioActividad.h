#pragma once
#include "Acceso.h"
#include <QVector>

struct FiltroActividad {
    QString buscar,accion;
    int administradorId=0,pagina=0;
    QDate desde=QDate::currentDate().addDays(-30),hasta=QDate::currentDate();
};
struct EventoAdministrativo {
    int id=0,actorId=0,objetivoId=0;
    QDateTime fecha;
    QString responsable,autorizador,accion,entidad,objetivo,descripcion,antes,despues;
};
struct ActorActividad {int id=0;QString nombre;};
struct ResultadoActividad {
    QString error;
    QVector<EventoAdministrativo> eventos;
    QVector<ActorActividad> actores;
    QStringList acciones;
    EventoAdministrativo detalle;
    int total=0,participantes=0,resueltas=0,pagina=0;
    bool correcto() const {return error.isEmpty();}
};
class ServicioActividad {
public:
    explicit ServicioActividad(QSqlDatabase base):bd(base){}
    ResultadoActividad consultar(const Sesion &,const FiltroActividad &);
    ResultadoActividad detalle(const Sesion &,int id);
    static QString nombreAccion(const QString &);
private:
    QSqlDatabase bd;
    ResultadoActividad ejecutar(const Sesion &,const FiltroActividad &,int detalleId);
};
