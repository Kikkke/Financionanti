#pragma once
#include "Amortizacion.h"

struct ResultadoComparacion {
    DetalleAmortizacion a,b;
    QString error;
    bool correcto() const {return error.isEmpty() && a.id>0 && b.id>0 && a.id!=b.id;}
};
class ServicioComparador {
public:
    explicit ServicioComparador(QSqlDatabase base):bd(base){}
    ResultadoComparacion comparar(const Sesion &sesion,int opcionA,int opcionB);
private:
    QSqlDatabase bd;
};
