#pragma once
#include <QWidget>
#include "Acceso.h"
#include <functional>

// Lo que falta para terminar un registro, un inicio de sesión o un cambio de contraseña cuando el
// código ya se envió.
struct PeticionCodigo {
    QString correo, explicacion;
    ResultadoCodigo codigo;
    std::function<ResultadoAcceso(ServicioAcceso &)> reenviar;
    std::function<ResultadoAcceso(ServicioAcceso &, int id, const QString &codigo)> confirmar;
    // Si está, sigue otro paso al comprobar el código; si no, se espera una sesión.
    std::function<void(int id, const QString &codigo)> alComprobar;
};

// Pide el código de seis dígitos que llegó al correo. La comparten todos los procesos.
class PantallaCodigo : public QWidget {
    Q_OBJECT
public:
    explicit PantallaCodigo(QWidget *parent=nullptr);
    void abrir(const PeticionCodigo &datos) { if (preparar) preparar(datos); }
    // Olvida también la contraseña y los datos que esperaban la confirmación.
    void limpiar() { peticion = {}; if (restablecer) restablecer(); }
signals:
    void accesoCompletado(const Sesion &sesion);
    void volverSolicitado();
private:
    PeticionCodigo peticion;
    std::function<void(const PeticionCodigo &)> preparar;
    std::function<void()> restablecer;
};
