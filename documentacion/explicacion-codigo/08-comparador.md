# 08 · Comparación de dos simulaciones

Fuentes: [ServicioComparador.h](../../ServicioComparador.h), [ServicioComparador.cpp](../../ServicioComparador.cpp), [ComparadorSimulaciones.h](../../ComparadorSimulaciones.h), [ComparadorSimulaciones.cpp](../../ComparadorSimulaciones.cpp).

## ServicioComparador

`ResultadoComparacion` contiene dos detalles completos, `a` y `b`, y un error. `ServicioComparador` guarda privada la conexión y expone `comparar(sesion,a,b)`.

Comprueba IDs positivos y diferentes. Inicia una transacción, crea un guardián `Lectura` que la termina con rollback, y construye `ServicioAmortizacion` con el mismo manejador.

Lee primero el menor ID y después el mayor con el método privado `leer`. Es legal porque fue declarada clase amiga. Cada lectura revalida permisos y cuotas. El orden fijo de IDs evita variar innecesariamente el orden de los bloqueos. Finalmente devuelve los detalles en el orden A/B escogido por la persona, aunque haya leído B primero.

No genera nuevas cuotas, no escribe una comparación en MySQL y no obtiene productos de Internet. Compara simulaciones guardadas de la misma cuenta.

## Estado de ComparadorSimulaciones

Sesión y revisión identifican el contexto actual; `ocupado` evita ejecutar dos tareas a la vez y `listarPendiente` indica que antes debe actualizarse el catálogo. Conserva dos selectores, primeros pagos, descripciones, cuatro criterios, mensajes y una tabla de detalle.

Los helpers `etiqueta` y `tarjeta` crean elementos consistentes; `dinero` y `tasa` dan formato; `icono` pinta lupa y símbolos de las métricas.

## Constructor

Crea botón de actualización con icono y dos tarjetas de selección. Los selectores son editables para buscar, pero `NoInsert` impide agregar productos inventados. El autocompletado encuentra coincidencias dentro del nombre sin distinguir mayúsculas.

Después crea cuatro tarjetas: menor primer pago, menores intereses, menor total y menor plazo. La tabla tiene siete conceptos: monto, tasa anual, plazo, primer pago, último pago, intereses y total. `pulirTabla` deja los conceptos a la izquierda y las dos opciones a la derecha, con su encabezado alineado igual. Es de lectura.

Los cambios de texto/índice llaman a `seleccionCambiada`. El botón de actualización llama a `recargar`. No existe temporizador periódico.

## Métodos, uno por uno

| Método | Explicación |
|---|---|
| `resizeEvent` | Cambia opciones entre fila/columna y distribuye métricas en 1, 2 o 4 columnas según ancho. |
| `seleccionado(i)` | Solo devuelve el ID si el texto coincide exactamente con el elemento seleccionado; una búsqueda incompleta produce 0. |
| `limpiar(mensaje)` | Restablece cifras/tabla y marca la propiedad `comparacionValida` como falsa. |
| `iniciar(identidad)` | Recarga cuando todavía no hay sesión válida o cambió usuario/rol. Volver a la pestaña con la misma cuenta no fuerza un refresco. |
| `recargar(identidad)` | Limpia selectores si cambió cuenta, incrementa revisión, marca lista pendiente y llama a `procesar`. |
| `seleccionCambiada` | Invalida resultados, incrementa revisión y procesa la nueva elección. |
| `poblar` | Reconstruye listas con nombre visible e ID en `currentData`; añade tooltip de monto/plazo/tasa, conserva selección por ID y bloquea señales durante el relleno. |
| `procesar` | Decide si toca listar, esperar, pedir dos opciones o consultar la comparación. |
| `mostrar` | Llena cifras, tabla, diferencias y mensajes interpretativos. |

### Dos fases de procesar

Si hay lista pendiente, bloquea selectores y consulta `ServicioHistorial` en segundo plano. Un resultado de revisión anterior se descarta y vuelve a procesar la solicitud vigente. Un error deja la lista vacía y un mensaje.

Con lista disponible, distingue cero, una o al menos dos simulaciones. Valida selección y diferencia de IDs. Entonces consulta `ServicioComparador` con una nueva conexión del trabajador. Al terminar verifica otra vez la revisión antes de mostrar.

### Cómo se interpretan los resultados

`mostrar` obtiene el primer y último pago de las cuotas reales. Evalúa cada criterio por separado mediante dos vectores de cuatro valores; calcula diferencia absoluta y expresa empate u opción A/B.

Si los montos son distintos, advierte que un total menor no demuestra por sí solo una mejor alternativa. Si todos los conceptos comparados coinciden informa igualdad. No declara un ganador global ni analiza capacidad de pago.

La lista muestra únicamente nombres, sin agregar `#ID`. El identificador sigue existiendo internamente, necesario para distinguir simulaciones con el mismo nombre. Cambiar la selección sí recalcula la comparación consultando sus datos; refrescar el **catálogo** después de cambios se hace mediante el icono.

## Cambios de la Fase 3

El constructor crea primero un renglón con la etiqueta «Elige dos simulaciones» (estilo `section`) y el botón `actualizarComparador` a la derecha, igual que el título «Comparación al detalle» de abajo. El botón sigue siendo hijo del comparador porque las pruebas lo buscan con `comparador->findChild`. Las tarjetas A y B son iguales (solo «OPCIÓN A/B», el selector y el primer pago). `limpiar` deja en `detalles` la ayuda «Elige una simulación para consultar sus pagos». La tabla tiene encabezado de 44 px.

**Ajuste final:** `limpiar(mensaje)` oculta el aviso si `mensaje` está vacío y `mostrar` lo vuelve a mostrar con el resultado. Sin las dos opciones elegidas no hay aviso (la instrucción ya está en el título). `seleccionCambiada` avisa «Selecciona dos simulaciones distintas.» en el acto cuando ambas opciones son la misma, incluso si `procesar` sale antes porque sigue otra consulta.
