#pragma once
#include <QWidget>
#include "PantallaCodigo.h"
#include <functional>
class PantallaRegistro : public QWidget {
    Q_OBJECT
public:
    explicit PantallaRegistro(QWidget *parent=nullptr);
    void limpiar() { if (restablecer) restablecer(); }
signals:
    // Los datos son correctos y el código ya va en camino al correo.
    void codigoSolicitado(const PeticionCodigo &peticion);
    void volverSolicitado();
private:
    std::function<void()> restablecer;
};
