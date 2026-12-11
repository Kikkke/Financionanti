#pragma once
#include "Apariencia.h"
#include "FondoAcceso.h"

class QLabel;
class QPushButton;
class SelectorIconos;
class VistaPrevia;

// Apartado «Apariencia», igual para clientes y administradores: opciones a la izquierda y vista
// previa a la derecha. La aplicación cambia hasta pulsar «Aplicar cambios».
class PantallaApariencia : public FondoAcceso
{
public:
    explicit PantallaApariencia(QWidget *parent = nullptr);
protected:
    void showEvent(QShowEvent *e) override;
    void resizeEvent(QResizeEvent *e) override;
private:
    void mostrar(); // Marca lo elegido y actualiza la vista previa.
    void aplicar(const QString &aviso);
    void ajustarVistaPrevia();

    Preferencias elegidas; // Todavía sin aplicar.
    QList<QPushButton *> temas, letras;
    SelectorIconos *tamano, *grosor, *fondo, *tarjetas, *botones, *esquinas, *menu, *animaciones;
    QWidget *derecha;
    VistaPrevia *vista;
    QLabel *estado;
    QPushButton *botonAplicar, *botonRestaurar;
};

// Las mismas opciones en una ventana aparte, para usarlas desde el inicio de sesión.
void abrirApariencia(QWidget *padre);
