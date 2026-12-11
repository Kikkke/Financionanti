#pragma once
#include <QWidget>
#include "PantallaCodigo.h"
#include <functional>
class PantallaLogin : public QWidget {
    Q_OBJECT
public:
    explicit PantallaLogin(QWidget *parent=nullptr);
    void limpiar() { if (restablecer) restablecer(); }
    void escribirCorreo(const QString &correo);
signals:
    // Los datos son correctos y el código ya va en camino al correo.
    void codigoSolicitado(const PeticionCodigo &peticion);
    void crearCuentaSolicitada();
    void olvidoSolicitado(const QString &correo);
private:
    std::function<void()> restablecer;
};
