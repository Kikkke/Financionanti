#pragma once
#include "Apariencia.h"
#include <QLabel>
#include <QPointer>
#include <QPushButton>
#include <QWidget>
#include <functional>

class QApplication;
class QScrollBar;
class QTableWidget;
class QVariantAnimation;

// Animaciones de la Entrega A. Son solo visuales: el dato cambia al instante (las pruebas lo leen
// en seguida) y la animación lo acompaña. Duraciones cortas (150–250 ms; 420 ms las cifras).

// Falso si en «Apariencia» se eligieron reducidas, si Windows tiene apagados los «Efectos de animación» (Accesibilidad), si la variable
// FINANCIONANTI_ANIMACIONES vale 0 o si corre un ejecutable de pruebas (Pruebas…). Con
// FINANCIONANTI_ANIMACIONES=1 se fuerzan siempre.
bool animacionesActivas();

// Instala, una vez en main.cpp, la aparición suave de los diálogos (fundido) y, en la Entrega B,
// el fundido de desplegables y descripciones emergentes que Qt ya trae.
void activarAnimaciones(QApplication &app);

// Entrada de una página o bloque: fundido de 0 a 1 y un leve deslizamiento hacia arriba.
void entradaSuave(QWidget *w, int desplazamiento = 12, int duracion = 180);

// Entrega B: lo mismo, pero entrando de lado (dx > 0 desde la derecha; dx < 0 desde la izquierda).
void entradaLateral(QWidget *w, int dx, int duracion = 200);

// Entrega B: la fila se desvanece y se cierra; al terminar llama a «despues» (p. ej. recargar).
// Sin animaciones, «despues» se llama en el acto.
void salidaSuave(QWidget *fila, std::function<void()> despues, int duracion = 220);
// Igual para una fila de QTableWidget: su altura baja a 0 antes de «despues».
void colapsarFilaTabla(QTableWidget *tabla, int fila, std::function<void()> despues, int duracion = 200);

// Entrega B: un velo cobre que se apaga en unos dos segundos para señalar lo recién guardado.
void resaltar(QWidget *w);
void resaltarFilaTabla(QTableWidget *tabla, int fila);

// Entrega B: al pulsar «Actualizar», su icono gira al menos una vuelta y sigue mientras el botón
// (o la pantalla) esté deshabilitado por la consulta.
void girarIconoAlPulsar(QPushButton *b);

// Entrega B: mueve la barra hasta «valor» con un deslizamiento corto en lugar de un salto.
void desplazarSuave(QScrollBar *barra, int valor, int duracion = 260);

// Opcional 18: toma una imagen de «zona», ejecuta «cambio» (p. ej. volver al acceso) y deja esa imagen
// encima desvaneciéndose, así lo anterior se funde con lo nuevo. Sin animaciones solo ejecuta «cambio».
void fundidoAlCambiar(QWidget *zona, std::function<void()> cambio, int duracion = 300);

// Sacudida horizontal breve para señalar un dato incorrecto (folio, correo, contraseña…).
void sacudir(QWidget *w);

// Al pulsarlo, si la operación deshabilita el botón (o su diálogo) mientras trabaja, aparece un
// círculo girando dentro del botón; desaparece en cuanto vuelve a estar habilitado.
void ocupableAlPulsar(QPushButton *b);
// Lo mismo, a mano: para botones que siguen deshabilitados al terminar (p. ej. «Guardar simulación»).
void marcarOcupado(QPushButton *b, bool ocupado);

// Cifra que «cuenta» hasta su valor. text() devuelve siempre el valor final; solo el dibujo
// muestra los valores intermedios durante la animación.
class CifraAnimada : public QLabel
{
public:
    explicit CifraAnimada(const QString &texto = {}, QWidget *parent = nullptr);
    void animar(int duracion = 420);
protected:
    void paintEvent(QPaintEvent *e) override;
private:
    QPointer<QVariantAnimation> animacion;
    QString intermedio;
};
