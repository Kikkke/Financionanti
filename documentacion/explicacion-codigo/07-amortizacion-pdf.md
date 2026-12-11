# 07 · Consulta de amortización y PDF

Fuentes: [Amortizacion.h](../../Amortizacion.h), [Amortizacion.cpp](../../Amortizacion.cpp), [VentanaAmortizacion.h](../../VentanaAmortizacion.h), [VentanaAmortizacion.cpp](../../VentanaAmortizacion.cpp).

## Datos y diferencia con el motor

`DetalleAmortizacion` reúne ID, nombre, monto, tasa, plazo, fechas, cuotas, intereses y total del registro guardado. La moneda se valida como MXN al leer, pero no es un atributo de esta estructura. `ResultadoDetalle` añade error y exige ID/cuotas para considerar éxito. `ResultadoPdf` reúne consulta, error, número de páginas y bandera de cancelación; `correcto()` exige no cancelado, sin error y páginas positivas.

Aquí la tasa se lee como `tasa_anual * 10000`: 12 % produce 120000. Permite representar los cuatro decimales de la columna SQL, aunque el formulario de nuevos cálculos captura dos. `CondicionesPrestamo::tasa` utiliza centésimas: 12 % = 1200. Confundir escalas alteraría cien veces una conversión.

El motor calcula nuevas cuotas; este servicio **lee las cuotas ya almacenadas**. No reemplaza silenciosamente una tabla antigua por el resultado del algoritmo actual.

## ServicioAmortizacion: interfaz y amistad

`consultar` y `exportar` son públicas; `leer`, `leerGuardada` y `bd` son privadas. `ServicioComparador` y `ServicioClientes` están declaradas amigas para reutilizar las lecturas privadas bajo sus propios flujos controlados. El detalle POO está en [expo-poo.md](expo-poo.md).

### leer(sesion,id)

Valida cliente habilitado e ID positivo; consulta la identidad real de cliente exclusivo y la ausencia de suspensión con bloqueos. Después llama a `leerGuardada(id,clienteId)`.

### leerGuardada(id,clienteId)

Busca una simulación no eliminada del propietario indicado y bloquea su lectura. Comprueba columnas obligatorias, rangos de monto/tasa/plazo, fechas y moneda. Lee cuotas por número con `FOR UPDATE`.

Por cada cuota valida secuencia, valores no negativos y capital no superior al saldo. Reconstruye el saldo inicial desde el saldo anterior, pago como interés más capital y saldo final como resta del capital. Acumula totales.

Al terminar exige cantidad de filas igual al plazo, saldo cero, capital acumulado igual al monto y total igual a monto más intereses. Rechaza errores de consulta, huecos o datos inconsistentes. Esta es integridad contable de los componentes guardados, no una recertificación de cada interés contra la fórmula original.

### consultar

El auxiliar `Lectura` abre una transacción. Si no puede, devuelve error; si puede, llama a `leer`. Su destructor hace rollback para terminar la lectura y liberar bloqueos. No se intenta guardar cambios de usuario.

### exportar

Si la ruta está vacía se considera cancelación/error de destino según el resultado; no escribe. Abre transacción de lectura, **vuelve a comprobar acceso e integridad**, añade extensión PDF si falta y usa `QSaveFile` con escritura directa de respaldo desactivada.

Llama a `dibujarPdf`. Si no puede completar, cancela la escritura; si puede, confirma el archivo. Los bloqueos de la lectura se mantienen durante esa operación para que el documento represente la tabla leída. Los objetos de pintura se cierran antes de confirmar el archivo.

## dibujarPdf: bloques del documento

Prepara `QPdfWriter` en A4, resolución 96 y márgenes; abre QPainter y define posiciones, fuentes y columnas. Distribuye hasta 22 cuotas por página, por lo que una tabla de 480 meses genera todas las páginas necesarias.

Cada página contiene identidad visual, título, datos del préstamo y encabezados de columnas. Se dibujan número, saldos, pago, interés y capital con formato monetario. Las fechas distinguen creación, actualización y emisión del documento. La última página incluye totales; el pie aclara el alcance informativo e incorpora numeración de páginas.

Las funciones/lambdas internas de dibujo agrupan texto, posiciones y formato; no realizan nuevas consultas SQL por cada celda. El logo se dibuja con `dibujarEmblema`, igual que en las ventanas.

**Color y letra del tema.** La hoja siempre es blanca. El encabezado usa `colorTema("impreso")` y las filas, `filaImpresa`, que es blanco con 10 % de ese color. `Apariencia::actual().fuente(puntos)` da la letra elegida.

**`escribir(zona, opciones, texto, letra)`** es una función lambda: si el texto no cabe en su rectángulo, baja el tamaño de medio en medio punto hasta que quepa. Así ninguna letra corta una cantidad ni agrega páginas.

## VentanaAmortizacion: cada método

| Método | Explicación |
|---|---|
| Constructor | Recibe sesión e ID; prepara scroll/fondo, título, condiciones, fechas, tres métricas y tabla de seis columnas (con `pulirTabla`: cifras y encabezados a la derecha), mensajes, ayuda, actualización, PDF y cierre. |
| `resizeEvent` | Llama a la base y coloca las métricas verticales por debajo de 780 de ancho. |
| `limpiar` | Marca el detalle como no válido, deshabilita PDF, vacía tabla y cifras y muestra indisponibilidad. |
| `actualizarDatos(silencioso)` | Evita tareas simultáneas; consulta con conexión propia; muestra resultado o limpia si falla. El modo silencioso reduce los mensajes durante las revisiones periódicas. |
| `mostrar` | Presenta datos y cuotas, agrega una fila de totales, conserva desplazamiento de tabla, informa último pago y habilita exportación. |
| `exportar` | Selecciona ruta, controla cancelación/sobrescritura y genera el PDF en segundo plano con revalidación del servicio. Si sale bien, además del mensaje con la ruta muestra el aviso breve «PDF guardado correctamente». |

La ventana usa un `QTimer` de **5000 ms** mientras es visible, además del botón manual. Eso pertenece al detalle de amortización; **el comparador no tiene esta actualización periódica**.

La bandera `ocupado` también protege el tiempo durante el selector de archivo. Si el archivo ya existe se pide reemplazar con No como opción predeterminada. Durante la generación se deshabilita el diálogo; `DialogoGuardado` impide cerrarlo mientras termina. La respuesta actualiza la consulta mostrada o la limpia y explica éxito/error.

El botón de ayuda abre `PantallaAyuda` directamente en la interpretación de la tabla. Las pruebas cubren lectura sin recalcular, permisos, cancelación, registros eliminados y documentos multipágina.

**Fase 3:** el encabezado de la tabla mide 44 px, como en Historial y Comparador.
