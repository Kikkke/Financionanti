#include "PlantillaCorreo.h"
#include "MarcaFinancionanti.h"
#include <QBuffer>
#include <QImage>

namespace {
struct TextosCorreo { QString etiqueta, titulo, motivo, seguridad, regla = "No compartas este código con nadie."; };

TextosCorreo textosDe(ProcesoCodigo proceso) {
    switch (proceso) {
    case ProcesoCodigo::Registro:
        return {"Cuenta nueva", "Confirma tu cuenta", "crear tu cuenta",
                "Si no intentaste crear una cuenta, ignora este mensaje."};
    case ProcesoCodigo::InicioSesion:
        // Este código solo se envía si la contraseña fue correcta.
        return {"Inicio de sesión", "Inicia sesión", "iniciar sesión",
                "Si no intentaste entrar, alguien conoce tu contraseña: cámbiala lo antes posible."};
    case ProcesoCodigo::Restablecer:
        return {"Recuperar acceso", "Restablece tu contraseña", "restablecer tu contraseña",
                "Si no lo solicitaste, ignora este mensaje: tu contraseña no cambiará."};
    case ProcesoCodigo::CambioCorreo:
        // Si el cambio lo hace un administrador, el titular sí debe darle el código.
        return {"Correo nuevo", "Confirma tu correo", "usar este correo en tu cuenta",
                "Si lo está cambiando un administrador, dáselo solo a esa persona. Si no lo pediste, ignora este mensaje.",
                "Usa este código solo si pediste el cambio."};
    case ProcesoCodigo::RevelarFolio:
        // Solo puede pedirlo quien ya inició sesión con esta cuenta.
        return {"Folio administrativo", "Consulta tu folio", "ver tu folio de administrador",
                "Si no lo pediste, alguien está usando tu sesión: ciérrala y cambia tu contraseña."};
    }
    return {};
}

// QImage, a diferencia de QPixmap, puede usarse fuera del hilo gráfico.
QByteArray logoPng() {
    QImage imagen(192, 192, QImage::Format_ARGB32_Premultiplied);
    imagen.fill(Qt::transparent);
    QPainter p(&imagen);
    dibujarEmblema(p, 192);
    p.end();
    QByteArray png;
    QBuffer destino(&png);
    destino.open(QIODevice::WriteOnly);
    imagen.save(&destino, "PNG");
    return png;
}

// Los programas de correo ignoran las hojas de estilo: se usan tablas con el estilo en cada etiqueta.
// Lo escrito entre llaves se reemplaza en correoCodigo.
const char *const PLANTILLA = R"html(<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="color-scheme" content="{esquema}">
<title>FinancionantiMex</title>
</head>
<body style="margin:0;padding:0;background-color:{fondo};">
<table role="presentation" width="100%" cellpadding="0" cellspacing="0" border="0" bgcolor="{fondo}" style="background-color:{fondo};font-family:'Segoe UI',Roboto,Helvetica,Arial,sans-serif;">
<tr><td align="center" style="padding:28px 12px;">
<table role="presentation" width="100%" cellpadding="0" cellspacing="0" border="0" bgcolor="{tarjeta}" style="max-width:520px;background-color:{tarjeta};border:1px solid {borde};border-radius:20px;overflow:hidden;">

<!-- Encabezado con el logo -->
<tr><td height="5" bgcolor="{acento}" style="height:5px;font-size:0;line-height:0;background-color:{acento};">&nbsp;</td></tr>
<tr><td align="center" bgcolor="{realce}" style="padding:32px 24px 28px;background-color:{realce};background-image:linear-gradient(180deg,{borde},{realce} 55%,{tarjeta});">
<img src="cid:logo" width="96" height="96" alt="FinancionantiMex" style="display:block;border:0;">
<div style="padding-top:12px;font-size:22px;font-weight:600;color:{titulo};">FinancionantiMex</div>
</td></tr>

<!-- Para qué es el código -->
<tr><td align="center" style="padding:12px 32px 0;">
<span style="display:inline-block;padding:6px 14px;border:1px solid {acento};border-radius:14px;font-size:11px;font-weight:700;letter-spacing:1.5px;text-transform:uppercase;color:{acento};">{etiqueta}</span>
<h1 style="margin:18px 0 0;font-size:28px;line-height:34px;font-weight:600;color:{titulo};">{encabezado}</h1>
<p style="margin:12px 0 0;font-size:15px;line-height:23px;color:{texto};">Escribe este código en la aplicación para {motivo}:</p>
</td></tr>

<!-- El código -->
<tr><td align="center" style="padding:22px 28px 0;">
<table role="presentation" width="100%" cellpadding="0" cellspacing="0" border="0">
<tr><td align="center" bgcolor="{realce}" style="padding:22px 8px;background-color:{realce};border:2px solid {acento};border-radius:14px;">
<span style="font-family:Consolas,'Courier New',monospace;font-size:42px;line-height:48px;font-weight:700;letter-spacing:10px;margin-right:-10px;color:{acento};">{codigo}</span>
</td></tr>
</table>
<p style="margin:14px 0 0;font-size:13px;line-height:20px;color:{tenue};">Vence en <b style="color:{texto};">{minutos} minutos</b> y solo se usa una vez.</p>
</td></tr>

<!-- Aviso de seguridad -->
<tr><td style="padding:26px 28px 32px;">
<table role="presentation" width="100%" cellpadding="0" cellspacing="0" border="0">
<tr><td style="padding:14px 18px;border-left:3px solid {acento};background-color:{fondo};font-size:13px;line-height:20px;color:{texto};">
<b style="color:{titulo};">{regla}</b><br>{seguridad}
</td></tr>
</table>
</td></tr>

<!-- Pie -->
<tr><td align="center" style="padding:22px 28px 26px;border-top:1px solid {borde};">
<div style="font-size:15px;line-height:22px;font-weight:600;color:{acento};">Una forma impresionanti de obtener un préstamo</div>
<div style="padding-top:8px;font-size:12px;line-height:18px;color:{tenue};">Simulador de préstamos &middot; Mensaje automático, no es necesario responder.</div>
</td></tr>

</table>
</td></tr>
</table>
</body>
</html>
)html";
}

MensajeCorreo correoCodigo(const QString &destino, ProcesoCodigo proceso, const QString &codigo) {
    const TextosCorreo textos = textosDe(proceso);
    const QString minutos = QString::number(ServicioVerificacion::MINUTOS_VIGENCIA);

    MensajeCorreo mensaje;
    mensaje.destino = destino;
    mensaje.asunto = "Tu código de verificación de FinancionantiMex";
    mensaje.texto = "Hola:\n\nTu código para " + textos.motivo + " es:\n\n    " + codigo
        + "\n\nVence en " + minutos + " minutos y solo se usa una vez."
          "\n\n" + textos.regla + " " + textos.seguridad + "\n\nFinancionantiMex";
    mensaje.logo = logoPng();

    QString html = QString::fromUtf8(PLANTILLA);
    auto color = [](const char *nombre) { return colorTema(nombre).name(); };
    const QPair<QString, QString> reemplazos[] = {
        {"fondo", color("fondo")}, {"tarjeta", color("tarjeta")}, {"realce", color("acentoFondo")}, {"borde", color("acentoMedio")},
        {"acento", color("acento")}, {"titulo", color("titulo")}, {"texto", color("texto")}, {"tenue", color("tenue")},
        {"esquema", Apariencia::actual().temaClaro() ? "light" : "dark"},
        {"etiqueta", textos.etiqueta}, {"encabezado", textos.titulo}, {"motivo", textos.motivo},
        {"seguridad", textos.seguridad}, {"regla", textos.regla}, {"codigo", codigo}, {"minutos", minutos}};
    for (const auto &[nombre, valor] : reemplazos) html.replace("{" + nombre + "}", valor);
    mensaje.html = html;
    return mensaje;
}

MensajeCorreo avisoCambioCorreo(const QString &anterior) {
    MensajeCorreo mensaje;
    mensaje.destino = anterior;
    mensaje.asunto = "El correo de tu cuenta de FinancionantiMex cambió";
    mensaje.texto = "Hola:\n\nEl correo de tu cuenta se cambió por otro, así que este ya no sirve para entrar."
                    "\n\nSi fuiste tú, ignora este mensaje. Si no, avisa cuanto antes a un administrador para"
                    " recuperar tu cuenta.\n\nFinancionantiMex";
    return mensaje;
}
