#pragma once
#include <QPushButton>
#include <functional>

class QButtonGroup;
class QGridLayout;

// Función que dibuja un icono, con el color indicado, en un espacio de 34 × 28.
using DibujoIcono = std::function<void(QPainter &, const QColor &)>;

// Botón con un icono arriba y su nombre abajo.
class BotonIcono : public QPushButton
{
public:
    BotonIcono(const QString &nombre, DibujoIcono dibujo);
    QSize sizeHint() const override { return minimumSizeHint(); }
    QSize minimumSizeHint() const override;
protected:
    void paintEvent(QPaintEvent *) override;
    void resizeEvent(QResizeEvent *e) override;
    void changeEvent(QEvent *e) override;
private:
    void ajustarAltura(); // Si el nombre ocupa dos renglones, el botón crece.
    DibujoIcono dibujo;
};

// Grupo de botones con icono: se elige uno. Se acomodan en varias filas si no caben en una.
class SelectorIconos : public QWidget
{
public:
    SelectorIconos(const QString &titulo, const QList<QPair<QString, DibujoIcono>> &opciones,
                   std::function<void(int)> elegir);
    void poner(int indice);
    void permitir(int indice, bool visible);
    QSize minimumSizeHint() const override;
protected:
    void resizeEvent(QResizeEvent *e) override;
private:
    void distribuir();
    QButtonGroup *botones;
    QGridLayout *rejilla;
    int columnas = 0, cantidad = 0;
};
