#include "ServicioComparador.h"

ResultadoComparacion ServicioComparador::comparar(const Sesion &sesion,int a,int b) {
    ResultadoComparacion r;
    if(a<=0 || b<=0){r.error="Selecciona dos simulaciones guardadas.";return r;}
    if(a==b){r.error="Selecciona dos simulaciones distintas.";return r;}
    if(!bd.transaction()){r.error="No se pudo consultar la comparación. Revisa la conexión y pulsa Actualizar.";return r;}
    struct Lectura {QSqlDatabase bd;~Lectura(){bd.rollback();}} tx{bd};
    ServicioAmortizacion servicio(bd);
    // Orden fijo de bloqueos. Ambas lecturas comparten transacción y validaciones.
    const auto primero=servicio.leer(sesion,qMin(a,b));
    if(!primero.correcto()){r.error=primero.error;return r;}
    const auto segundo=servicio.leer(sesion,qMax(a,b));
    if(!segundo.correcto()){r.error=segundo.error;return r;}
    r.a=a<b?primero.detalle:segundo.detalle;r.b=a<b?segundo.detalle:primero.detalle;
    return r;
}
