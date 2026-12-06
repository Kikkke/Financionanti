#pragma once
#include <QEvent>
#include <QKeyEvent>
#include <QLineEdit>
#include <QString>
#include <QValidator>

// Campo de monto cómodo: el usuario solo escribe números y, si quiere centavos, un punto.
// Las comas de miles se ponen solas mientras escribe (10000 → 10,000; 10000.5 → 10,000.5).
// También limpia lo que se pega («$ 10,000.50 MXN» → 10,000.50). El cálculo recibe el
// número sin comas (montoSinComas), así MotorPrestamo sigue validando el formato estricto.
class ValidadorMonto : public QValidator
{
public:
    using QValidator::QValidator;

    // Hasta 8 cifras enteras (10,000,000) y 2 decimales: lo demás se ignora al teclear.
    static constexpr int maxEnteros = 8;

    // Reescribe el texto con comas y recoloca el cursor detrás de la misma cifra que tenía.
    State validate(QString &texto, int &cursor) const override
    {
        QString enteros, decimales;
        bool punto = false;
        int antesDelCursor = 0; // cifras (y el punto) que quedaban a la izquierda del cursor
        for (int i = 0; i < texto.size(); ++i) {
            const QChar c = texto.at(i);
            if (c.isDigit() && c.unicode() < 128) {
                if (!punto) enteros += c;
                else if (decimales.size() < 2) decimales += c;
                else continue;
            } else if (c == QLatin1Char('.') && !punto) {
                punto = true;
            } else {
                continue; // comas, espacios, «$», letras: se descartan
            }
            if (i < cursor) ++antesDelCursor;
        }
        // Ceros a la izquierda fuera («007» → «7»), pero «0.5» conserva su cero. Si el cursor está al
        // inicio (se acaba de borrar la primera cifra de «1,000») se conservan para escribir otra delante.
        int ceros = 0;
        while (ceros < enteros.size() - 1 && enteros.at(ceros) == QLatin1Char('0')) ++ceros;
        if (ceros && antesDelCursor > 0) {
            enteros.remove(0, ceros);
            antesDelCursor = qMax(0, antesDelCursor - ceros);
        }
        if (enteros.size() > maxEnteros) return Invalid; // la tecla no se acepta
        if (punto && enteros.isEmpty()) { // «.5» → «0.5»
            enteros = QStringLiteral("0");
            ++antesDelCursor;
        }

        QString salida;
        int nuevoCursor = 0, vistos = 0;
        // El cursor queda justo detrás de la última cifra que tenía a su izquierda (nunca tras una coma).
        auto agregar = [&](QChar c, bool significativo) {
            salida += c;
            if (significativo && ++vistos <= antesDelCursor) nuevoCursor = salida.size();
        };
        for (int i = 0; i < enteros.size(); ++i) {
            if (i > 0 && (enteros.size() - i) % 3 == 0) agregar(QLatin1Char(','), false);
            agregar(enteros.at(i), true);
        }
        if (punto) {
            agregar(QLatin1Char('.'), true);
            for (const QChar c : decimales) agregar(c, true);
        }
        texto = salida;
        cursor = nuevoCursor;
        return Acceptable; // los errores de rango los explica MotorPrestamo al calcular
    }

protected:
    // Retroceso o Suprimir sobre una coma: se salta la coma y se borra la cifra vecina.
    // Sin esto la coma «reaparecería» y el usuario sentiría que la tecla no hace nada.
    bool eventFilter(QObject *objeto, QEvent *evento) override
    {
        auto *campo = qobject_cast<QLineEdit *>(objeto);
        if (campo && evento->type() == QEvent::KeyPress && !campo->hasSelectedText()) {
            const int tecla = static_cast<QKeyEvent *>(evento)->key();
            const QString t = campo->text();
            const int c = campo->cursorPosition();
            if (tecla == Qt::Key_Backspace && c > 0 && t.at(c - 1) == QLatin1Char(',')) campo->setCursorPosition(c - 1);
            else if (tecla == Qt::Key_Delete && c < t.size() && t.at(c) == QLatin1Char(',')) campo->setCursorPosition(c + 1);
        }
        return QValidator::eventFilter(objeto, evento);
    }
};

inline void formatoMonto(QLineEdit *campo)
{
    auto *validador = new ValidadorMonto(campo);
    campo->setValidator(validador);
    campo->installEventFilter(validador);
    campo->setMaxLength(14); // «10,000,000.00» más margen para teclear
    campo->setText(campo->text()); // aplica el formato al valor inicial (p. ej. 24000.00 → 24,000.00)
}

// El número tal como lo espera MotorPrestamo: sin comas.
inline QString montoSinComas(const QLineEdit *campo)
{
    return campo->text().remove(QLatin1Char(','));
}
