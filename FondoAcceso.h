#pragma once
#include "Apariencia.h"
#include "DibujoFondo.h"
#include <QWidget>
#include <QPainter>
#include <QPainterPath>
#include <QCoreApplication>
#include <QDir>
#include <QBoxLayout>
#include <QScrollArea>

// Fondo decorativo independiente del formulario: no requiere imágenes externas.
class FondoAcceso : public QWidget
{
public:
    // La vista previa de «Apariencia» pasa la suya; los demás usan la de la aplicación.
    explicit FondoAcceso(QWidget *parent = nullptr, const Apariencia &apariencia = Apariencia::actual())
        : QWidget(parent), apariencia(apariencia) {}
protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.fillRect(rect(), apariencia.color("fondo"));
        p.save();
        dibujarFondo(p, size(), apariencia);
        p.restore();
        if (apariencia.preferencias().tarjetas == 1) dibujarSombras(p);
    }
private:
    // Las sombras se dibujan aquí, detrás de las tarjetas.
    void dibujarSombras(QPainter &p)
    {
        static const QStringList nombres = {"card", "authCard", "panelResultadosSimulador", "topicCard"};
        QList<QRect> actuales;
        for (auto *w : findChildren<QWidget *>()) {
            // Las tarjetas de un diálogo abierto encima no son de esta pantalla.
            if (!w->isVisible() || w->window() != window() || !nombres.contains(w->objectName())) continue;
            if (w->graphicsEffect()) continue; // Todavía está apareciendo.
            const QRect tarjeta(w->mapTo(this, QPoint(0, 0)), w->size());
            QRegion zona(rect());
            // En una página que se desplaza, la sombra no se sale de ella.
            for (auto *padre = w->parentWidget(); padre != this; padre = padre->parentWidget())
                if (auto *area = qobject_cast<QScrollArea *>(padre))
                    zona &= QRect(area->viewport()->mapTo(this, QPoint(0, 0)), area->viewport()->size()).adjusted(-24, 0, 24, 0);
            dibujarSombra(p, tarjeta, zona, apariencia);
            actuales << tarjeta;
        }
        // Si una tarjeta se movió, se vuelve a dibujar todo para no dejar restos de su sombra.
        if (actuales != tarjetas) { tarjetas = actuales; update(); }
    }
    QList<QRect> tarjetas; // Dónde estaban la última vez.
    const Apariencia &apariencia;
};

// Ancho máximo de lectura para los apartados de ambos paneles. En monitores amplios
// el contenido queda centrado en lugar de estirar tarjetas, filtros y tablas.
constexpr int anchoMaximoContenido = 1320;

// Crea dentro de un fondo una columna centrada y devuelve su layout vertical.
// Los espaciadores laterales solo reciben espacio cuando la columna llega al máximo.
inline QVBoxLayout *columnaCentrada(QWidget *fondo, int margen = 24, int ancho = anchoMaximoContenido)
{
    auto *fila = new QHBoxLayout(fondo);
    fila->setContentsMargins(margen, margen, margen, margen);
    fila->setSpacing(0);
    auto *columna = new QWidget(fondo);
    columna->setObjectName("page");
    columna->setMaximumWidth(ancho);
    fila->addStretch(1);
    fila->addWidget(columna, 1000);
    fila->addStretch(1);
    auto *layout = new QVBoxLayout(columna);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(16);
    return layout;
}

// Imagen del inicio de sesión con los colores del tema. Son tres capas: un círculo que se dibuja,
// la ropa y los detalles (acceso-acento.png, que se tiñen) y el resto de la figura, que no cambia.
class IlustracionAcceso : public QWidget
{
public:
    explicit IlustracionAcceso(QWidget *parent = nullptr)
        : QWidget(parent), figura(cargar("acceso-figura.png")), detalles(cargar("acceso-acento.png"))
    {
        setObjectName("assetIllustration");
        setMinimumHeight(180);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        setAccessibleName("Ilustración: una persona muestra un préstamo aprobado");
        alCambiarApariencia(this, [this] { pintarImagen(); });
    }
protected:
    void paintEvent(QPaintEvent *) override
    {
        if (imagen.isNull()) return;
        QPainter p(this);
        // Escalar a píxeles físicos evita perder detalle en pantallas HiDPI.
        const qreal densidad = devicePixelRatioF();
        auto ajustada = imagen.scaled(size() * densidad, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        ajustada.setDevicePixelRatio(densidad);
        const QSizeF logica = QSizeF(ajustada.size()) / densidad;
        p.drawPixmap(QPointF((width() - logica.width()) / 2,
                            (height() - logica.height()) / 2), ajustada);
    }
private:
    // Primero busca la imagen junto al ejecutable; después, en el proyecto.
    static QPixmap cargar(const QString &archivo)
    {
        QPixmap p(QCoreApplication::applicationDirPath() + "/assets/" + archivo);
        return p.isNull() ? QPixmap(QStringLiteral(ASSETS_DIR) + "/" + archivo) : p;
    }
    void pintarImagen()
    {
        if (figura.isNull() || detalles.isNull()) return;
        // SourceIn pinta solo donde ya había algo: así el color toma la forma de la ropa.
        QPixmap ropa = detalles;
        QPainter tinte(&ropa);
        tinte.setCompositionMode(QPainter::CompositionMode_SourceIn);
        tinte.fillRect(ropa.rect(), colorTema("ropa"));
        tinte.end();
        imagen = QPixmap(figura.size());
        imagen.fill(Qt::transparent);
        QPainter p(&imagen);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(Qt::NoPen);
        p.setBrush(colorTema("circulo"));
        p.drawEllipse(QRectF(107, 116, 1006, 1036));
        p.drawPixmap(0, 0, ropa);
        p.drawPixmap(0, 0, figura);
        p.end();
        update();
    }
    const QPixmap figura, detalles;
    QPixmap imagen; // Las tres capas ya unidas.
};
