#pragma once
#include "ServicioVerificacion.h"

// Arma el correo del código: diseño en HTML con los colores del tema elegido y, para los programas
// que no lo muestran, texto simple.
MensajeCorreo correoCodigo(const QString &destino, ProcesoCodigo proceso, const QString &codigo);

// Aviso al correo que tenía una cuenta cuando su titular lo cambia por otro.
MensajeCorreo avisoCambioCorreo(const QString &anterior);
