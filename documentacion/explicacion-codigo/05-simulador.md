# 05 · Motor del simulador y guardado

Fuentes: [Simulador.h](../../Simulador.h), [Simulador.cpp](../../Simulador.cpp) y bloque de Inicio en [PanelPrincipal.cpp](../../PanelPrincipal.cpp).

## Estructuras y unidades

| Estructura | Contenido y finalidad |
|---|---|
| `EntradaPrestamo` | Los cuatro textos del formulario: nombre, monto, tasa y meses. Todavía pueden ser inválidos. |
| `CondicionesPrestamo` | Nombre, monto en centavos `qint64`, tasa anual en centésimas de punto porcentual y meses enteros. `operator==` compara todas las condiciones. |
| `CuotaPrestamo` | Número, saldo inicial, interés, capital, pago y saldo final, con importes en centavos. |
| `CalculoPrestamo` | Condiciones, vector de cuotas, cuota regular, intereses, total, error y aviso. `valido()` exige ausencia de error y cuotas no vacías. |
| `GuardadoSimulacion` | ID nuevo o error; `correcto()` exige un ID válido y ausencia de error. |

Ejemplo: $12000.00 se representa como `1200000`; 12.00 % anual, como `1200`. El valor `tasaDiezmilesimas` de los lectores de registros guardados utiliza otra escala, explicada en [07](07-amortizacion-pdf.md).

## Funciones auxiliares

`leerDecimal` acepta dígitos con punto opcional y una o dos cifras decimales. Rechaza coma, signos, exponentes, formatos especiales, exceso de longitud y magnitudes incompatibles. Separa parte entera/fracción y rellena a la derecha un decimal faltante: `12.5` equivale a `12.50`. Entrega un entero escalado por 100 sin depender de sumar decimales binarios.

`interesMensual(saldo,tasa)` calcula `(saldo * tasa + 60000) / 120000`. El denominador incorpora 100 de escala de tasa, 100 de porcentaje y 12 meses; la suma de medio denominador redondea a centavos con mitad hacia arriba para valores no negativos.

`fallo` devuelve un cálculo con mensaje de error.

## MotorPrestamo: todas sus operaciones

**`decimal`:** convierte centavos no negativos a texto con punto y dos decimales, apropiado para los valores SQL del modelo.

**`dinero`:** presenta la parte entera con configuración española de México y añade dos decimales. Los llamadores agregan `$` o MXN cuando lo necesitan.

**`validar`:** nombre no vacío de hasta 50, letras/marcas/números/espacios/guion bajo y contenido identificable; monto entre $1 y $10000000; tasa entre 0 y 200 % anual; plazo de 1 a 480 meses.

**`calcular(const EntradaPrestamo &)`:** normaliza el nombre y comprueba también su longitud original; interpreta monto/tasa, exige plazo formado por dígitos y convierte a condiciones tipadas. Delega en la otra sobrecarga. Esto es sobrecarga de funciones, no despacho virtual.

**`calcular(const CondicionesPrestamo &)`:** valida otra vez porque podría llamarse directamente; calcula la cuota y construye todas las filas.

### Fórmula y bucle de cuotas

Para tasa positiva se aplica el sistema francés: pago teórico = P × i / (1 − (1 + i)^−n). Aquí `i = tasa / 120000`; P está expresado en centavos. El código usa `log1p` y `expm1` para evaluar el denominador con buena precisión en tasas pequeñas. Para tasa cero divide monto entre meses, evitando dividir por un denominador cero.

Comprueba que el resultado sea finito y no negativo, y redondea la cuota regular con `llround`. En cada mes:

1. Calcula interés sobre el saldo inicial.
2. Si es el último mes, todo el saldo restante se vuelve capital de esa cuota.
3. En los demás, limita cuota regular menos interés entre cero y el saldo disponible.
4. Pago = capital + interés; saldo final = saldo inicial − capital.
5. Añade la fila y acumula capital, intereses y pagos.

Al final verifica saldo cero, suma de capital igual al monto y total igual a monto más intereses. Los indicadores `ajusteInteres` y `ceros` generan avisos si el redondeo obliga a cubrir un interés superior a la cuota regular o produce pagos cero en casos pequeños/extremos. No oculta esos casos.

Ejemplo sencillo: $12000 a 0 % durante 3 meses genera tres abonos de $4000, interés cero y saldo final cero. No se modelan comisiones, seguros, impuestos, atraso ni pagos extraordinarios.

## ServicioSimulaciones::guardar

Conserva privada la conexión. Recibe sesión y condiciones, **no confía en cuotas enviadas por la pantalla**: recalcula con el motor.

Comprueba cliente válido y no restringido, abre transacción y crea un guardián que revierte si no se confirma. Revalida en MySQL que el usuario sea cliente exclusivo y que no tenga una deshabilitación abierta.

Inserta la cabecera de `simulacion` con moneda MXN y fechas, obtiene el ID, prepara una inserción de `cuota` y la ejecuta para cada fila con número, interés y abono a capital. Confirma solo al terminar todas. La base conserva los componentes; los lectores reconstruyen pago y saldo.

Un fallo de cuota revierte también la cabecera. El servicio permite simulaciones con nombres repetidos: el ID identifica cada registro.

## Inicio en PanelPrincipal.cpp: bloques de interfaz

`campoIcono` une icono, etiqueta y entrada. El formulario define nombre y límites visibles, monto, tasa y meses. Los botones rápidos 3/6/12/24 rellenan el plazo y sincronizan su marca incluso al pulsar el que ya estaba activo.

Se crean tres tarjetas de resultados y una tabla con seis columnas y ayudas en encabezados; `pulirTabla` centra «Mes» y alinea los importes (y sus encabezados) a la derecha. Al comenzar muestran guiones y Guardar está deshabilitado.

`EstadoCalculo` contiene el último resultado, un `optional` de las últimas condiciones guardadas, el ID MySQL de ese guardado (`guardadoId`) y banderas `vigente`/`ocupado`. Se comparte entre callbacks con `shared_ptr`.

- `leer` recoge los cuatro textos.
- `invalidar` marca el cálculo como obsoleto, vacía tabla/métricas y deshabilita guardar. Se conecta a cualquier cambio de entrada.
- **Calcular:** evita operar durante un guardado, calcula, invalida la presentación anterior y, si es correcto, rellena resultados y todas las filas. Decide si ese resultado ya se guardó desde este formulario.
- **Guardar:** verifica estado vigente, vuelve a comparar entradas y condiciones y bloquea dobles envíos. Deshabilita el panel, crea un observador y ejecuta el servicio con conexión propia.
- **Monto con comas (Entrega B):** `formatoMonto(monto)` ([CampoMonto.h](../../CampoMonto.h)) pone las comas al escribir y `leer` entrega `montoSinComas(monto)` al motor, que conserva su formato estricto.
- **Animaciones (Entrega A):** las cifras de resultados son `CifraAnimada`: `setText` deja el valor final (las pruebas lo leen al instante) y `animar()` lo hace «contar» en 420 ms; la tabla entra con `entradaSuave`. Durante el guardado, `marcarOcupado(guardar, true)` muestra el círculo en «Guardar simulación» y se retira al terminar, porque el botón sigue deshabilitado tras un guardado correcto.
- **Terminación:** restablece interfaz; en error informa y permite reintentar; en éxito recuerda las condiciones y el ID guardado, emite `simulacionGuardada`, informa en el formulario y muestra el aviso breve «Simulación guardada en tu historial».
- **Eliminación desde Historial:** al recibir `simulacionEliminada(id)`, si el ID coincide con `guardadoId`, olvida ese guardado y, si el cálculo sigue vigente, habilita Guardar con un aviso. Otro ID no cambia nada.

La prevención de guardado repetido es local al estado del formulario y al último guardado recordado. No es una restricción global de unicidad en MySQL. Las pruebas del motor y la pantalla están en `PruebasSimulador.cpp`.

## Cambios de la Fase 3

- **Panel único de resultados:** `tarjeta(metricas)` crea un solo marco `panelResultadosSimulador` con el encabezado «RESUMEN · MXN». Dentro, cada cifra va en su propio `QVBoxLayout`; la primera (cuota) conserva el estilo grande y cobre, las otras dos usan 24 px. `metricas->addStretch()` deja el panel arriba de la columna.
- **Unidades dentro del campo:** `agregarUnidad(monto,"$")` y `agregarUnidad(tasa,{},"%")` (de [FichaPersona.h](../../FichaPersona.h)) dibujan etiquetas encima del `QLineEdit` y reservan su espacio con `setTextMargins`; el texto del campo no cambia, así que `ValidadorMonto` y `leer` funcionan igual.

- **Ajuste final:** las etiquetas ya no repiten «(MXN)» ni «(%)»; la unidad se conserva en el nombre accesible de cada campo (`setAccessibleName`).
