#pragma once
#include "EstructuraPanel.h"
#include "FondoAcceso.h"
#include "MarcaFinancionanti.h"
#include "Tema.h"
#include <QEasingCurve>
#include <QGraphicsOpacityEffect>
#include <QLineEdit>
#include <QLocale>
#include <QScrollArea>
#include <QTimer>
#include <QVariantAnimation>

// Pantalla en miniatura con el diseño que se está eligiendo. Tiene su propia Apariencia: así la
// aplicación no cambia hasta pulsar «Aplicar cambios». Si no cabe, se desplaza.
class VistaPrevia : public QScrollArea
{
public:
    explicit VistaPrevia(QWidget *parent = nullptr) : QScrollArea(parent)
    {
        setObjectName("vistaPrevia");
        setAccessibleName("Vista previa del diseño");
        setWidgetResizable(true);
        auto *contenido = new QWidget;
        setWidget(contenido);
        contenido->setAttribute(Qt::WA_TransparentForMouseEvents); // Solo se mira.
        auto *raiz = new QHBoxLayout(contenido);
        raiz->setContentsMargins(0, 0, 0, 0);
        raiz->setSpacing(0);

        auto *menu = new QFrame;
        menu->setObjectName("sidebar");
        auto *columna = new QVBoxLayout(menu);
        columna->setContentsMargins(Espacio::xs, Espacio::l, Espacio::xs, Espacio::l);
        logo = new QLabel;
        logo->setFixedSize(40, 40);
        columna->addWidget(logo);
        columna->addSpacing(Espacio::s);
        for (int tipo : {3, 13, 25}) {
            auto *b = new QPushButton;
            b->setCheckable(true);
            b->setChecked(tipo == 3);
            b->setIconSize(QSize(23, 20));
            botones << qMakePair(b, tipo);
            columna->addWidget(b);
        }
        columna->addStretch();
        raiz->addWidget(menu);

        fondo = new FondoAcceso(nullptr, muestra);
        fondo->setObjectName("page");
        auto *pagina = new QVBoxLayout(fondo);
        pagina->setContentsMargins(Espacio::s, Espacio::l, Espacio::s, Espacio::l);
        pagina->setSpacing(Espacio::s);
        etiqueta = texto("EJEMPLO", "eyebrow");
        pagina->addWidget(etiqueta);
        pagina->addWidget(texto("Tu préstamo", "title"));
        pagina->addWidget(texto("Así se verán los textos.", "muted"));
        tarjeta = new QFrame;
        tarjeta->setObjectName("card");
        auto *l = new QVBoxLayout(tarjeta);
        l->setContentsMargins(Espacio::m, Espacio::m, Espacio::m, Espacio::m);
        l->setSpacing(Espacio::s);
        l->addWidget(texto("Primer pago", "caption"));
        cantidad = texto("$4,428", "metricAccent");
        l->addWidget(cantidad);
        l->addWidget(new QLineEdit("Automóvil"));
        auto *principal = new QPushButton("Aceptar");
        usarRol(principal, "principal");
        l->addWidget(principal);
        pagina->addWidget(tarjeta);
        pagina->addStretch();
        raiz->addWidget(fondo, 1);

        connect(&animacion, &QVariantAnimation::valueChanged, this, [this](const QVariant &v) { avanzar(v.toDouble()); });
        connect(&animacion, &QVariantAnimation::finished, this, [this] { terminar(); });
        setFocusPolicy(Qt::NoFocus);
        for (auto *w : findChildren<QWidget *>()) w->setFocusPolicy(Qt::NoFocus);
    }

    // Muestra cómo aparece la tarjeta: de 0 a 1 con animaciones completas y de 1 a 2, reducidas.
    void mostrarAnimaciones(int desde, int hasta)
    {
        // Espera a que se acomode lo que se acaba de elegir.
        QTimer::singleShot(0, this, [this, desde, hasta] {
            terminar();
            verticalScrollBar()->setValue(0);
            ensureWidgetVisible(cantidad); // Si hay poco espacio, baja solo lo necesario.
            lugar = tarjeta->pos();
            tarjeta->setGraphicsEffect(new QGraphicsOpacityEffect);
            animacion.setStartValue(double(desde));
            animacion.setEndValue(double(hasta));
            animacion.setDuration(2200 * (hasta - desde));
            animacion.start();
        });
    }

    void mostrar(const Preferencias &preferencias)
    {
        terminar();
        const Preferencias antes = muestra.preferencias();
        // Con otro tema o letra se vuelve arriba, donde están los textos.
        if (antes.tema != preferencias.tema || antes.letra != preferencias.letra) verticalScrollBar()->setValue(0);
        muestra.usar(preferencias);
        setStyleSheet(hojaEstilo(muestra));
        for (const auto &b : botones) b.first->setIcon(iconoNavegacion(b.second, muestra));
        acomodarMenu();
        QPixmap dibujo(120, 120);
        dibujo.fill(Qt::transparent);
        QPainter p(&dibujo);
        dibujarEmblema(p, 120, muestra.color("acento"), muestra.color("acentoSuave"));
        p.end();
        logo->setPixmap(dibujo.scaled(40, 40, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        update();
    }

protected:
    void resizeEvent(QResizeEvent *e) override { QScrollArea::resizeEvent(e); acomodarMenu(); }

private:
    void avanzar(double paso)
    {
        const bool completas = paso < 1;
        const double avance = completas ? paso : paso - 1;
        // Completas: la tarjeta sube poco a poco y después se cuenta la cantidad. Reducidas: de golpe.
        double aparece = avance < 0.25 ? 0 : 1, cuenta = 1;
        if (completas) {
            const QEasingCurve suave(QEasingCurve::OutCubic);
            aparece = suave.valueForProgress(qMin(1.0, avance / 0.4));
            cuenta = suave.valueForProgress(qBound(0.0, (avance - 0.4) / 0.45, 1.0));
        }
        etiqueta->setText(completas ? "COMPLETAS" : "REDUCIDAS");
        cantidad->setText("$" + QLocale(QLocale::English).toString(qRound(4428 * cuenta)));
        static_cast<QGraphicsOpacityEffect *>(tarjeta->graphicsEffect())->setOpacity(aparece);
        tarjeta->move(lugar + QPoint(0, qRound(30 * (1 - aparece))));
    }
    // Deja la miniatura como estaba antes del ejemplo.
    void terminar()
    {
        animacion.stop();
        if (!tarjeta->graphicsEffect()) return;
        tarjeta->setGraphicsEffect(nullptr);
        etiqueta->setText("EJEMPLO");
        cantidad->setText("$4,428");
        fondo->layout()->invalidate();
        fondo->update();
    }
    // Igual que en la aplicación: si no hay espacio, el menú queda solo con iconos.
    void acomodarMenu()
    {
        const bool completo = muestra.preferencias().menuCompleto && viewport()->width() >= muestra.medida(240);
        const QStringList nombres = {"Inicio", "Datos", "Estilo"};
        for (int i = 0; i < botones.size(); ++i) botones[i].first->setText(completo ? nombres[i] : QString());
    }
    static QLabel *texto(const QString &contenido, const char *tipo)
    {
        auto *l = new QLabel(contenido);
        l->setObjectName(tipo);
        l->setWordWrap(true);
        return l;
    }
    Apariencia muestra;
    QVariantAnimation animacion; // El ejemplo de las animaciones.
    QWidget *fondo;
    QFrame *tarjeta;
    QPoint lugar; // Dónde va la tarjeta.
    QLabel *logo, *etiqueta, *cantidad;
    QList<QPair<QPushButton *, int>> botones; // Cada botón con su icono.
};
