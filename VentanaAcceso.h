#pragma once
#include <QWidget>
#include <QSqlDatabase>
#include "Acceso.h"
class VentanaAcceso : public QWidget {
public:
    explicit VentanaAcceso(QSqlDatabase base, QWidget *parent=nullptr);
protected:
    void resizeEvent(QResizeEvent *e) override;
private:
    void acomodar();
    Sesion sesion;
    QWidget *marca=nullptr; // Ilustración del inicio de sesión.
    QWidget *origenCodigo=nullptr; // Formulario al que regresa «Volver» desde el código.
};
