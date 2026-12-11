# 09 · Gestión administrativa de clientes

Fuentes: [ServicioClientes.h](../../ServicioClientes.h), [ServicioClientes.cpp](../../ServicioClientes.cpp), [GestionClientes.h](../../GestionClientes.h), [GestionClientes.cpp](../../GestionClientes.cpp), [FiltrosClientes.h](../../FiltrosClientes.h).

## Estructuras

`ClienteAdministrado` reúne ID, número de simulaciones, nombre/apellidos, correo, foto, motivo, nacimiento, último acceso, suspensión y revisión. `completo()` compone el nombre. `estado()` devuelve Deshabilitada si hay suspensión; de otro modo Activo si existe acceso desde el límite de seis meses, e Inactivo en los demás casos. Inactivo no significa automáticamente suspendido.

`SimulacionAdministrada` agrupa detalle de amortización y revisión. `ResultadoClientes` puede entregar lista, ficha, simulaciones y error; `correcto()` examina el error.

Una revisión es una huella del contenido consultado. Se devuelve a la pantalla y se compara al editar para detectar que alguien modificó los datos entre consulta y guardado.

## ServicioClientes: interfaz pública

| Método | Acción solicitada al ejecutor |
|---|---|
| `listar` | LISTAR; consulta general sin pedir folio otra vez. |
| `consultar` | CONSULTAR; ficha y simulaciones, sin folio. |
| `editarPerfil` | EDITAR_CLIENTE; datos nuevos y revisión esperada. |
| `deshabilitar` | DESHABILITAR_CLIENTE; cliente y motivo. |
| `editarSimulacion` | EDITAR_SIMULACION; cliente, simulación, revisión y condiciones. |
| `eliminarSimulacion` | ELIMINAR_SIMULACION; cliente, simulación y revisión. |

Todos delegan a `ejecutar`, privado, y comparten la conexión privada `bd`.

## Auxiliares del servicio

`Operacion` adquiere el bloqueo nombrado compartido con registro/perfil y abre transacción; su destructor revierte y libera. `autorizar` exige administrador vigente y exclusivo, no restringido, y folio en toda acción distinta de LISTAR y CONSULTAR.

`json` serializa objetos compactos; `huella` obtiene SHA-256; `perfil` construye la instantánea de datos personales; `prestamo` construye la instantánea de condiciones, totales y todas las cuotas. La revisión del cliente incluye también su hash de contraseña para detectar un cambio, pero ese hash **no se escribe en la instantánea visible**.

`auditar` inserta actor, acción, entidad, objetivo, descripción y antes/después. `registro` transforma columnas SQL en `ClienteAdministrado`. `columnas` evita repetir el SELECT de los datos comunes. `fallo` y `errorBD` concentran resultados fallidos.

## ejecutar: cada rama

**Comienzo común:** abre operación y autoriza. LISTAR obtiene los clientes exclusivos, cuenta simulaciones no eliminadas y busca fecha de suspensión abierta; recorre filas y revisa errores.

**Ficha común:** para otras acciones lee el cliente y hash con bloqueo, calcula revisión y consulta la suspensión vigente. Si el cliente desapareció devuelve error.

**CONSULTAR:** reúne IDs de simulaciones vigentes y llama a `ServicioAmortizacion::leerGuardada(sim,id)`. La amistad permite esa lectura privada porque este recorrido ya autorizó al administrador. Añade huellas de cada simulación y entrega ficha y detalles íntegros.

**EDITAR_CLIENTE:** valida perfil y cambio opcional de clave; compara revisión; normaliza; rechaza misma contraseña o ausencia de cambios; comprueba correo contra todas las otras cuentas; si cambió, exige su código ([ConfirmarCorreo.h](../../ConfirmarCorreo.h)); actualiza usuario y añade `contrasena_modificada` a la instantánea.

**DESHABILITAR_CLIENTE:** solo acepta Inactividad o Uso inapropiado; rechaza suspensión ya abierta; registra una nueva deshabilitación y el cambio de estado. No altera el último acceso.

**ELIMINAR_SIMULACION:** lee y verifica pertenencia e integridad, compara revisión y establece fecha de eliminación/actualización; conserva las cuotas.

**EDITAR_SIMULACION:** vuelve a calcular desde condiciones; rechaza condiciones iguales; actualiza cabecera, elimina las cuotas anteriores e inserta todas las nuevas dentro de la transacción. Relee el resultado para validar integridad y construir la instantánea posterior.

Toda modificación termina con auditoría y commit. Si falla el evento, también se revierte la modificación. Las lecturas terminan al destruir el guardián sin confirmar escrituras.

## GestionClientes: helpers de interfaz

`texto` y `boton` construyen elementos en texto plano y evitan activaciones predeterminadas accidentales. `normalizar` facilita buscar sin diferencias de acentos/mayúsculas. `acceso` presenta fecha o «Sin acceso».

`ejecutar` es el adaptador asíncrono de `ResultadoClientes`: deshabilita, abre conexión en trabajador y vuelve al callback de interfaz.

`conFolio` construye el diálogo de autorización para **una operación**. Recibe una `Confirmacion` (título, explicación, filas de resumen, icono y rol del botón) y la arma con [DialogoConfirmacion.h](../../DialogoConfirmacion.h): icono, título, resumen, campo de folio de 13 con ojito y Enter, y la barra fija con el error. Normaliza el código, ejecuta y devuelve si se aceptó. No guarda el folio en la ficha para futuras acciones. Deshabilitar y eliminar usan el rol `peligroLleno` (rojo relleno); el texto del botón sigue siendo «Confirmar».

`editarCliente` usa `armarDialogoPersona` de [FichaPersona.h](../../FichaPersona.h):
- Encabezado «EDITANDO» con el avatar del cliente.
- Dos secciones de formulario: «Datos personales» y «Contraseña (opcional)», con la nota de conservarla y las reglas.
- El error (`errorEditorCliente`) y los botones Cancelar/Guardar van en la barra fija.

Precarga el perfil, limita los nombres, reutiliza el calendario y deja la clave opcional; valida y pide autorización antes de llamar al servicio. `editarSimulacion` recibe también el nombre del cliente y usa `armarDialogoPersona`:
- Encabezado «EDITANDO» con el icono de dinero, el nombre de la simulación y «Simulación de …».
- Tarjeta «Condiciones del préstamo»: nombre; monto y tasa lado a lado; plazo con atajos de 3 a 48 meses (`plazoRapido`). `agregarUnidad` muestra «$ … MXN», «% anual» y «meses» dentro de los campos.
- Tarjeta «Vista previa»: primer pago, intereses, total y plazo guardados frente a los nuevos. Se recalcula con `MotorPrestamo::calcular` en cada cambio; los valores distintos se pintan en cobre (`valorCambiado`).
- Error `errorSimCliente` y botones en la barra fija. Al guardar, la confirmación con folio lista todas las condiciones y los importes nuevos.

El motivo de deshabilitación se elige en un diálogo compacto (`motivoDeshabilitar`, título de ventana «Deshabilitar cuenta») con el selector `motivoSuspension`; después se confirma con folio.

## GestionClientes: métodos y estado

La clase conserva sesión, error de consulta, registros, `orden` (índices que pasan los filtros, ya ordenados), búsqueda, filtros, contador, la lista en filas, su pie de paginación y la página vigente. Desde la Fase 2 los clientes se ven como una tabla de filas, 25 por página (piezas en [14](14-componentes-visuales.md)).

- **Constructor:** prepara la fila superior como la del Historial (búsqueda, contador «Mostrando…» y Actualizar), la fila de filtros activos (`resumenFiltrosClientes` y `limpiarFiltrosClientes`, visible solo con filtro o búsqueda), la `ListaFilas` con sus encabezados interactivos (`FiltrosClientes::instalar`), el estado vacío y el pie (`anteriorClientes`, `siguienteClientes`); conecta búsqueda y selectores; «Limpiar filtros» vacía la búsqueda y restablece estado, simulaciones y orden. `singleShot(0)` difiere una carga inicial, no programa refrescos continuos. Columnas: Cliente (avatar, nombre y correo recortados con «…»), Estado (pastilla de color, 150 px), Último acceso (140 px) y Simulaciones (130 px) (secundarias: se ocultan si la lista mide menos de 820 px; el dato sigue en la ficha) y «Ver información →».
- **`recargar`:** evita otra operación con el widget deshabilitado, solicita lista y entrega registros/error a `mostrar`. En la primera carga (`cargado` aún falso) muestra las filas «fantasma» (`lista->mostrarCarga()`) en lugar de «Consultando clientes…»; `pintar` las retira con `limpiar()`. `GestionAdministradores::recargar` hace lo mismo.
- **Sacudida del folio:** en `autorizar`, si el folio falta o es incorrecto, el campo se sacude (`sacudir(folio)`) junto al mensaje de error. El botón «Confirmar» muestra el círculo de ocupado porque `botonesConfirmacion` le aplica `ocupableAlPulsar`.
- **`mostrar`:** tras una consulta, vuelve a ordenar y pinta **conservando la página** (por ejemplo, tras editar un cliente de la página 2).
- **`filtrar`:** al cambiar búsqueda o filtros, vuelve a la página 1, ordena y pinta.
- **`ordenar`:** combina nombre/correo, estado y presencia de simulaciones. Ordena por nombre, acceso o cantidad, con ID para desempates.
- **`pintar`:** limpia la lista y construye **solo las filas de la página visible**; cada «Ver información →» lleva su `clienteId`. Actualiza el contador («Mostrando 3 de 10 clientes» o, con varias páginas, «Mostrando 26–50 de 80 clientes»). `estadoClientes` queda para «Consultando…» y errores, y se oculta vacía para no dejar hueco. También escribe la fila «Filtros: …» (búsqueda, estado y simulaciones elegidos). Sin coincidencias, la lista **conserva su encabezado** (así el filtro se cambia ahí mismo) y debajo aparece `vacioClientes` (un `MensajeVacio` con lupa); la lista solo se oculta si no hay ningún cliente o hubo error. `cargado` evita mostrar el estado vacío antes de la primera consulta. Al cerrar la ficha tras un cambio, un aviso breve confirma qué se hizo (datos, deshabilitación, simulación editada o eliminada).
- Ya no hay `resizeEvent`: la `ListaFilas` decide sola qué columnas caben.
- **`abrirFicha` y `mostrarFicha`:** la primera consulta en segundo plano, sin folio; si falla, muestra el error sobre la lista. La segunda muestra perfil y simulaciones, edición, suspensión por motivo y eliminación. Cada cambio solicita nuevamente su propia autorización y revisión. Si se modifica, cierra la ficha y recarga. La ficha (compacta desde la Fase 2) se arma con `armarDialogoPersona`:
  - encabezado con avatar de 80 px, estado, nombre y correo;
  - aviso «CUENTA DESHABILITADA» si corresponde;
  - una sola tarjeta «Datos de la cuenta» (`datosCompactos`) con pares etiqueta/valor: correo, nombre(s), fecha de nacimiento, apellido paterno, apellido materno (cada apellido por separado), último acceso y simulaciones guardadas;
  - las simulaciones en filas (`ListaFilas`): nombre con «monto · tasa · plazo» debajo, total por pagar con sus intereses y los botones «Editar» y «Eliminar» (descripción emergente con el nombre de la simulación). Sin simulaciones aparece un `MensajeVacio` (`vacioSimCliente`).

  En la barra fija, «Deshabilitar cuenta» se inserta a la izquierda; «Cerrar ficha» y «Editar datos» (principal) quedan a la derecha. «Deshabilitar cuenta» y «Eliminar» llevan el rol de peligro y los botones de guardar/confirmar el rol principal (ver [14](14-componentes-visuales.md)). Los nombres de objeto que usan las pruebas (`editarSimCliente`, `eliminarSimCliente`, con su `simulacionId`) no cambiaron.

## FiltrosClientes: filtros dentro de la tabla (06/12/2026)

Antes había una fila de desplegables sobre la lista («Estado: Todos», «Orden: Nombre A–Z», «Simulaciones: Todos» y «Limpiar filtros»). Ahora, como en el Historial, todo se hace desde los encabezados de la tabla:
- **Ordenar:** un clic en «Cliente», «Último acceso» o «Simulaciones» ordena por esa columna; otro clic invierte el orden. La flecha ↑/↓ marca la columna vigente y su texto se ve más claro. Por defecto, «Cliente ↑» (A–Z). «Último acceso» empieza por el más reciente y «Simulaciones» por quien tiene más.
- **Filtrar:** «Estado ▾» abre un menú (Todos, Activo, Inactivo, Deshabilitada); con un filtro el encabezado se pinta cobre y dice, por ejemplo, «Estado: Inactivo ▾». El embudo junto a «Simulaciones» abre Todos, Con simulaciones o Sin simulaciones; con filtro, el embudo se rellena de cobre.
- **Ventana angosta:** «Último acceso» y «Simulaciones» se ocultan (como antes). Entonces «Cliente · Nombre A–Z ▾» abre un menú con títulos «ORDENAR POR» y «SIMULACIONES» para no perder ninguna opción.

Cómo funciona: `FiltrosClientes` es un widget oculto que guarda el estado en tres `QComboBox` (`filtroEstadoClientes`, `ordenClientes`, `filtroSimulacionesClientes`), con las mismas opciones e índices de antes; por eso `GestionClientes::ordenar` y las pruebas no cambiaron. `instalar(lista)` crea los botones de encabezado (`ordenarCliente`, `filtrarEstadoCliente`, `ordenarAccesoCliente`, `ordenarSimulacionesCliente` y el embudo `filtrarSimulacionesCliente`, todos con la propiedad `encabezado`) y los coloca con `ListaFilas::ponerEncabezado`. `alternar(a, b)` cambia entre los dos órdenes de una columna. `elegir` arma un `QMenu` (`menuEncabezado`) con una acción marcable por opción, en un `QActionGroup`. `actualizar` reescribe textos, nombres accesibles, descripciones emergentes y las propiedades `activo` (ordena) y `filtro` (filtra) que pinta Tema.h. `ListaFilas::alCambiarAncho` le avisa al cruzar el corte de 820 px. `activos()` y `resumen()` alimentan la fila «Filtros: …»; `limpiar()` regresa los tres selectores a su primera opción.

Los encabezados se pueden enfocar con Tab y activar con Enter o Espacio; con teclado muestran el borde claro de `focoTeclado`.

## Cambios de la Entrega B

- **Editor de simulación (`editarSimulacion`):** el campo `montoSimCliente` usa `formatoMonto(m)` (comas automáticas; admite hasta 14 caracteres para «10,000,000.00») y la vista previa y el guardado leen `montoSinComas(m)`. La nota de rangos explica que las comas se ponen solas.
- **Eliminar simulación desde la ficha:** tras confirmar con folio, la fila sale con `salidaSuave(filaDeLista(eliminar), …)` y después se cierra la ficha. La lambda captura `eliminar` por valor porque el puntero es una variable del ciclo.
