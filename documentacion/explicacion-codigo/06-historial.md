# 06 · Historial de simulaciones

Fuentes: [ServicioHistorial.h](../../ServicioHistorial.h), [ServicioHistorial.cpp](../../ServicioHistorial.cpp), [HistorialSimulaciones.h](../../HistorialSimulaciones.h), [HistorialSimulaciones.cpp](../../HistorialSimulaciones.cpp).

## Datos y servicio

`RegistroHistorial` contiene ID, nombre, monto en centavos, tasa anual en diezmilésimas de punto porcentual y meses. No incluye todas las cuotas porque una lista no las necesita.

`ResultadoHistorial` transporta registros, error, indicador `accesoDenegado` e ID eliminado. Este indicador permite distinguir un fallo de operación de un caso en que ya no debe mostrarse información de la cuenta.

`ServicioHistorial` conserva `bd` privada:

- `listar` delega a `ejecutar(sesion,0)`.
- `eliminar` rechaza ID no positivo y delega a `ejecutar` con ese ID.
- `ejecutar` es el recorrido compartido de autorización, operación y lectura actualizada.

El helper `fallo` construye el resultado y puede marcar acceso denegado; `errorConexion` centraliza el mensaje. Un guardián local de transacción revierte en las salidas por error.

### Recorrido SQL de ejecutar

Rechaza sesión no cliente o restringida. Abre transacción, busca la identidad exclusiva de cliente con `FOR UPDATE` y vuelve a consultar suspensiones abiertas.

Si se solicitó eliminar, hace un UPDATE con **ID de simulación, ID propietario y fecha de eliminación nula**. Establece `eliminada_en` y `actualizada_en`, y exige exactamente una fila afectada. No borra las cuotas.

Después lista las simulaciones no eliminadas de ese cliente, ordenadas por creación e ID descendentes. Multiplica DECIMAL por 100 o 10000 al leer para conservar la escala entera. Comprueba errores del recorrido y confirma. El resultado puede incluir el ID eliminado y la lista posterior en la misma operación.

## HistorialSimulaciones: estado

Hereda `QFrame`. Guarda identidad, lista cargada y controles; banderas evitan tareas o confirmaciones duplicadas. Un contador de revisión identifica a qué sesión/solicitud corresponde un resultado. El ID de negocio se conserva separado de la posición visual.

## Auxiliares de presentación

`normalizar` descompone Unicode, ignora diferencias de mayúsculas y elimina marcas de acento para búsquedas. `CeldaHistorial` hereda `QTableWidgetItem`; sus roles internos guardan ID y valor numérico. Su `operator<` virtual permite ordenar por el dato numérico cuando corresponde en lugar del texto con comas o signo monetario. Para nombres utiliza comparación textual normalizada y criterios de desempate del código.

Los iconos y las celdas de acciones se construyen para abrir detalle o eliminar. Sus callbacks capturan el ID real: ordenar una fila no cambia el destinatario de la acción.

## Cada método de la pantalla

| Método | Responsabilidad |
|---|---|
| Constructor | Crea búsqueda, actualización con icono, mensajes y tabla de cinco columnas; configura ordenación y conecta las acciones. |
| `resizeEvent` | En ventanas angostas oculta las columnas de tasa y plazo. |
| `limpiar` | Vacía registros, filas y mensajes asociados a datos anteriores. |
| `recargar` | Recibe sesión; detecta cambio de cuenta, invalida resultados anteriores y, cuando corresponde, limpia la búsqueda. Inicia consulta si puede. |
| `ejecutar` | Deshabilita controles, ejecuta listar/eliminar en trabajador con conexión propia y procesa el resultado. |
| `mostrar` | Conserva la preferencia de ordenación, suspende el ordenamiento durante el relleno y crea ítems/celdas con ID y dato numérico. |
| `filtrar` | Oculta localmente filas que no coinciden con el nombre normalizado y actualiza el contador. Sin filas visibles, oculta la tabla y muestra `vacioHistorial` (un `MensajeVacio`): «Aún no tienes simulaciones guardadas» con el botón «Crear simulación», o «No encontramos simulaciones con ese nombre» sin botón. |
| `confirmarEliminacion` | Busca nombre por ID, abre una confirmación `QMessageBox` en texto plano con el icono de papelera de la app, explicación aparte, botón «Eliminar» con rol `peligroLleno` y cancelación predeterminada; comprueba que siga vigente la revisión antes de ejecutar. |
| `abrirAmortizacion` | Abre `VentanaAmortizacion` para el ID y sesión actuales; recarga al regresar. |

### Resultado de una tarea

El observador se elimina con `deleteLater` y libera la condición de ocupado. Si la revisión cambió, el resultado anterior se descarta y se atiende la solicitud vigente. En un fallo de lectura o pérdida de acceso se vacían datos; un fallo de eliminación que no revoca acceso puede conservar el listado anterior para que el usuario entienda qué intentaba hacer.

## Relación con el resto

El panel solicita recargar al entrar a Historial y tras guardar una simulación. La señal `crearSimulacion` (botón del estado vacío) lleva a Inicio. Cuando MySQL confirma una eliminación, `HistorialSimulaciones` emite la señal `simulacionEliminada(id)` y muestra el aviso breve «Simulación eliminada del historial»; el simulador la usa para permitir volver a guardar el cálculo que se acaba de eliminar. Buscar u ordenar actúa sobre la lista ya recibida. Abrir el detalle vuelve a comprobar propiedad y estado en su servicio. Una simulación eliminada deja de aparecer en historial, comparador y exportación, aunque sus filas físicas se conserven.

## Cambios de la Entrega B

- **Eliminar:** cuando MySQL confirma, la fila se cierra (`colapsarFilaTabla`) y luego se redibuja la tabla. Mientras se cierra, `ocupado` sigue en verdadero y «Actualizar» se reactiva junto con la tabla nueva, para que nadie vea datos viejos como listos.
- **Resaltar lo nuevo:** `resaltarAlMostrar(id)` guarda la simulación recién guardada (la llama `PanelPrincipal` al emitirse `simulacionGuardada`). `aplicarResalte` actúa solo con la tabla cargada, sin consulta en curso y a la vista; `showEvent` lo intenta un ciclo después, porque al abrir Historial el panel pide recargar justo después de mostrarlo.
- **Actualizar:** su icono gira mientras recarga (`girarIconoAlPulsar`, desde `usarIconoActualizar`).

- **Fase 3:** el encabezado de la tabla mide 44 px, igual que en Amortización y Comparador; `altoTabla` lo aumenta con letras más grandes.
