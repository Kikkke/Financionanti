#pragma once
#include "FichaPersona.h"
#include "PantallaCodigo.h"
#include "TareaAcceso.h"
#include <QPushButton>

// Muestra la pantalla del código en una ventana. Con «Volver» devuelve un código con id 0.
inline CodigoCorreo pedirCodigo(QWidget *padre, const char *nombre, const QString &titulo, PeticionCodigo peticion)
{
    DialogoGuardado d(padre);
    d.setObjectName(nombre);
    d.setWindowTitle(titulo);
    auto *raiz = new QVBoxLayout(&d);
    raiz->setContentsMargins(0,0,0,0);
    auto *fondo = new FondoAcceso;
    raiz->addWidget(fondo);
    auto *contenido = new QVBoxLayout(fondo);
    contenido->setContentsMargins(32,20,32,20);
    auto *pantalla = new PantallaCodigo;
    contenido->addWidget(pantalla);
    pantalla->findChild<QLabel *>("title")->setText(titulo);
    // Enter ya lo atiende el campo del código; así el diálogo no pulsa el botón otra vez.
    for (auto *b : pantalla->findChildren<QPushButton *>()) b->setAutoDefault(false);
    QObject::connect(pantalla, &PantallaCodigo::volverSolicitado, &d, &QDialog::reject);

    CodigoCorreo confirmado;
    peticion.alComprobar = [&](int id, const QString &codigo) { confirmado = {id, codigo}; d.accept(); };
    pantalla->abrir(peticion);
    ajustarVentana(&d, medida(480), medida(540));
    return d.exec() == QDialog::Accepted ? confirmado : CodigoCorreo{};
}

// Al cambiar el correo de una cuenta se comprueba que el nuevo exista: se le envía un código y se
// pide en una ventana. Lo comparten «Editar mi cuenta» y los editores de clientes y administradores.
// «actual» es la contraseña, que solo hace falta si la cuenta es propia.
// Si el correo no cambió, «continuar» se llama de inmediato con un código vacío.
inline void confirmarCorreoNuevo(QDialog *editor, QLabel *error, const Sesion &sesion, int usuarioId,
                                 const QString &anterior, const QString &nuevo, const QString &actual,
                                 std::function<void(const CodigoCorreo &)> continuar)
{
    const QString correo = nuevo.trimmed().toLower();
    if (correo == anterior.trimmed().toLower()) { continuar({}); return; }

    PeticionCodigo peticion;
    peticion.correo = correo;
    peticion.explicacion = sesion.usuarioId == usuarioId
        ? "Para confirmar tu correo nuevo, escribe el código de 6 dígitos que enviamos a:"
        : "Pide a la persona el código de 6 dígitos que enviamos a su correo nuevo:";
    peticion.reenviar = [=](ServicioAcceso &servicio) { return servicio.iniciarCambioCorreo(sesion, usuarioId, correo, actual); };
    peticion.confirmar = [correo](ServicioAcceso &servicio, int id, const QString &codigo) {
        return servicio.comprobarCambioCorreo(correo, id, codigo);
    };
    error->setText("Enviando un código al correo nuevo…");
    ejecutarAcceso(editor, peticion.reenviar, [=](ResultadoAcceso r) mutable {
        error->setText(r.error);
        if (!r.requiereCodigo) return;
        peticion.codigo = r.codigo;
        const auto confirmado = pedirCodigo(editor, "confirmarCorreo", "Confirma el correo nuevo", peticion);
        if (confirmado.id) continuar(confirmado);
    });
}
