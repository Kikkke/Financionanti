#include "ConexionBD.h"
#include "Correo.h"
#include "PlantillaCorreo.h"
#include <QMessageBox>
#include <cstdio>
#include <QThreadPool>
#include <QApplication>
#include <QStyleHints>
#include "VentanaAcceso.h"
#include "Tema.h"
#include "MarcaFinancionanti.h"
#include "SelectorDesplegable.h"
#include "ComponentesVisuales.h"
#include "Animaciones.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("FinancionantiMex");
    app.setStyle(new EstiloSelectores);
    Apariencia::actual().cargar();
    alCambiarApariencia(&app, [&app] {
        // La barra de título de Windows también se pone clara u oscura.
        app.styleHints()->setColorScheme(Apariencia::actual().temaClaro() ? Qt::ColorScheme::Light : Qt::ColorScheme::Dark);
        app.setStyleSheet(hojaEstilo());
        app.setWindowIcon(iconoFinancionanti()); // Ventanas, mensajes y barra de tareas.
    });
    activarFocoTeclado(app);
    activarAnimaciones(app);
    if (app.arguments().contains("--comprobar-correo")) {
        // La cuenta configurada se escribe a sí misma, con un código de muestra.
        CorreoSmtp correo;
        MensajeCorreo muestra = correoCodigo(correo.remitente(), ProcesoCodigo::InicioSesion, "123456");
        muestra.asunto = "Prueba de FinancionantiMex";
        const QString error = correo.enviar(muestra);
        if (error.isEmpty()) QMessageBox::information(nullptr, "Correo de prueba", "El correo se envió a " + correo.remitente() + ". Revisa tu bandeja de entrada.");
        else QMessageBox::critical(nullptr, "Correo de prueba", error);
        return error.isEmpty() ? 0 : 1;
    }
    ConexionBD base;
    QString error;
    const bool conectado = base.abrir(error);
    if (app.arguments().contains("--comprobar-bd")) {
        fprintf(conectado ? stdout : stderr, "%s\n", conectado ? "Conexion MySQL y lectura de usuario correctas." : error.toUtf8().constData());
        return conectado ? 0 : 1;
    }
    if (!conectado) {
        QMessageBox::critical(nullptr, "Conexión a MySQL", error);
        return 1;
    }
    VentanaAcceso ventana(base.base());
    ventana.show();
    const int resultado=app.exec();
    QThreadPool::globalInstance()->waitForDone();
    return resultado;
}
