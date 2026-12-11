#pragma once
#include "Acceso.h"
#include "Correo.h"
#include "PantallaCodigo.h"
#include <QtTest>
#include <QHash>
#include <QLineEdit>
#include <QMutex>
#include <QPushButton>
#include <QRegularExpression>

// Guarda los correos en lugar de enviarlos. El buzón es común porque las pantallas trabajan en otro hilo.
class CorreoSimulado : public ServicioCorreo {
    inline static QMutex candado;
    inline static QHash<QString, QString> codigos;
    inline static int total = 0;
    inline static QString error;
public:
    QString enviar(const MensajeCorreo &mensaje) override {
        QMutexLocker bloqueo(&candado);
        if (!error.isEmpty()) return error;
        codigos[mensaje.destino] = QRegularExpression("[0-9]{6}").match(mensaje.texto).captured();
        ++total;
        return {};
    }
    // Último código enviado a ese correo.
    static QString codigo(const QString &correo) { QMutexLocker bloqueo(&candado); return codigos.value(correo.trimmed().toLower()); }
    static int enviados() { QMutexLocker bloqueo(&candado); return total; }
    static void fallarCon(const QString &mensaje) { QMutexLocker bloqueo(&candado); error = mensaje; }
};
// Con solo incluir este archivo, las pantallas de la prueba usan el correo simulado.
inline const bool correoSimuladoActivo = [] {
    crearServicioCorreo = [] { return std::make_unique<CorreoSimulado>(); };
    return true;
}();

// Registro e inicio de sesión completos: pide el código y lo confirma, como haría el usuario.
class AccesoPruebas : public ServicioAcceso {
    inline static CorreoSimulado correo;
public:
    explicit AccesoPruebas(QSqlDatabase base) : ServicioAcceso(base, &correo) {}
    ResultadoAcceso registrar(const DatosRegistro &d) {
        const auto r = iniciarRegistro(d);
        return r.requiereCodigo ? ServicioAcceso::registrar(d, r.codigo.id, CorreoSimulado::codigo(d.correo)) : r;
    }
    ResultadoAcceso ingresar(const QString &email, const QString &clave, const QString &folio = {}) {
        const auto r = iniciarIngreso(email, clave, folio);
        return r.requiereCodigo ? ServicioAcceso::ingresar(email, clave, folio, r.codigo.id, CorreoSimulado::codigo(email)) : r;
    }
};

inline bool esperarPantallaCodigo(QWidget &ventana) {
    auto *pantalla = ventana.findChild<PantallaCodigo *>();
    return pantalla && QTest::qWaitFor([&] { return pantalla->isVisible() && pantalla->isEnabled(); }, 30000);
}
// Espera la pantalla del código, escribe el que «llegó» al correo y lo envía.
inline bool completarCodigo(QWidget &ventana, const QString &email) {
    if (!esperarPantallaCodigo(ventana)) return false;
    auto *pantalla = ventana.findChild<PantallaCodigo *>();
    pantalla->findChild<QLineEdit *>("codigoVerificacion")->setText(CorreoSimulado::codigo(email));
    pantalla->findChild<QPushButton *>("primary")->click();
    return true;
}
