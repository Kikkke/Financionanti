#pragma once
#include <QWidget>
#include "PantallaCodigo.h"
#include <functional>

// «¿Olvidaste tu contraseña?» en dos pasos: pide el correo y, después de la pantalla del código,
// la contraseña nueva.
class PantallaRestablecer : public QWidget {
    Q_OBJECT
public:
    explicit PantallaRestablecer(QWidget *parent=nullptr);
    void abrir(const QString &correo) { if (preparar) preparar(correo); }
    // Olvida el correo, el código y las contraseñas escritas.
    void limpiar() { correoCuenta.clear(); codigo.clear(); codigoId = 0; if (restablecer) restablecer(); }
signals:
    void codigoSolicitado(const PeticionCodigo &peticion);
    // El código es correcto: toca escribir la contraseña nueva.
    void claveSolicitada();
    void claveCambiada(const QString &correo);
    void volverSolicitado();
private:
    QString correoCuenta, codigo;
    int codigoId = 0;
    std::function<void(const QString &)> preparar;
    std::function<void()> restablecer;
};
