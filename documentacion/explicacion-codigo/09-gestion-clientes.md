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
| `consultar` | CONSULTAR; ficha y simulaciones con folio. |
| `editarPerfil` | EDITAR_CLIENTE; datos nuevos y revisión esperada. |
| `deshabilitar` | DESHABILITAR_CLIENTE; cliente y motivo. |
| `editarSimulacion` | EDITAR_SIMULACION; cliente, simulación, revisión y condiciones. |
| `eliminarSimulacion` | ELIMINAR_SIMULACION; cliente, simulación y revisión. |

Todos delegan a `ejecutar`, privado, y comparten la conexión privada `bd`.

## Auxiliares del servicio

`Operacion` adquiere el bloqueo nombrado compartido con registro/perfil y abre transacción; su destructor revierte y libera. `autorizar` exige administrador vigente y exclusivo, no restringido, y folio cuando la acción lo requiere.

`json` serializa objetos compactos; `huella` obtiene SHA-256; `perfil` construye la instantánea de datos personales; `prestamo` construye la instantánea de condiciones, totales y todas las cuotas. La revisión del cliente incluye también su hash de contraseña para detectar un cambio, pero ese hash **no se escribe en la instantánea visible**.

`auditar` inserta actor, acción, entidad, objetivo, descripción y antes/después. `registro` transforma columnas SQL en `ClienteAdministrado`. `columnas` evita repetir el SELECT de los datos comunes. `fallo` y `errorBD` concentran resultados fallidos.

## ejecutar: cada rama

**Comienzo común:** abre operación y autoriza. LISTAR obtiene los clientes exclusivos, cuenta simulaciones no eliminadas y busca fecha de suspensión abierta; recorre filas y revisa errores.

**Ficha común:** para otras acciones lee el cliente y hash con bloqueo, calcula revisión y consulta la suspensión vigente. Si el cliente desapareció devuelve error.

**CONSULTAR:** reúne IDs de simulaciones vigentes y llama a `ServicioAmortizacion::leerGuardada(sim,id)`. La amistad permite esa lectura privada porque este recorrido ya autorizó al administrador. Añade huellas de cada simulación y entrega ficha y detalles íntegros.

**EDITAR_CLIENTE:** valida perfil y cambio opcional de clave; compara revisión; normaliza; rechaza misma contraseña o ausencia de cambios; comprueba correo contra todas las otras cuentas; actualiza usuario y añade `contrasena_modificada` a la instantánea.

**DESHABILITAR_CLIENTE:** solo acepta Inactividad o Uso inapropiado; rechaza suspensión ya abierta; registra una nueva deshabilitación y el cambio de estado. No altera el último acceso.

**ELIMINAR_SIMULACION:** lee y verifica pertenencia e integridad, compara revisión y establece fecha de eliminación/actualización; conserva las cuotas.

**EDITAR_SIMULACION:** vuelve a calcular desde condiciones; rechaza condiciones iguales; actualiza cabecera, elimina las cuotas anteriores e inserta todas las nuevas dentro de la transacción. Relee el resultado para validar integridad y construir la instantánea posterior.

Toda modificación termina con auditoría y commit. Si falla el evento, también se revierte la modificación. Las lecturas terminan al destruir el guardián sin confirmar escrituras.

## GestionClientes: helpers de interfaz

`texto`, `boton` y `tarjeta` construyen elementos en texto plano, evitan activaciones predeterminadas accidentales y dan espaciado. `normalizar` facilita buscar sin diferencias de acentos/mayúsculas. `acceso` presenta fecha o «Sin acceso».

`ejecutar` es el adaptador asíncrono de `ResultadoClientes`: deshabilita, abre conexión en trabajador y vuelve al callback de interfaz.

`conFolio` construye el diálogo de autorización para **una operación**. Limita el campo a 13, incorpora visibilidad y Enter, normaliza código, ejecuta y devuelve si se aceptó. Si se pide una salida, copia el resultado a esa referencia. No guarda el folio en la ficha para futuras acciones.

`contenidoDialogo` crea scroll, fondo y título; solo lo usa el editor de simulación.

`editarCliente` usa `armarDialogoPersona` de [FichaPersona.h](../../FichaPersona.h):
- Encabezado «EDITANDO» con el avatar del cliente.
- Dos secciones de formulario: «Datos personales» y «Contraseña (opcional)», con la nota de conservarla y las reglas.
- El error (`errorEditorCliente`) y los botones Cancelar/Guardar van en la barra fija.

Precarga el perfil, limita los nombres, reutiliza el calendario y deja la clave opcional; valida y pide autorización antes de llamar al servicio. `editarSimulacion` precarga condiciones, calcula la propuesta y presenta un resumen monetario antes de autorizar el guardado.

## GestionClientes: métodos y estado

La clase conserva sesión, error de consulta, registros, tarjetas, búsqueda, filtros, contador y rejilla.

- **Constructor:** prepara barra, filtros y rejilla; conecta búsquedas/cambios de selectores; limpiar restablece los filtros. `singleShot(0)` difiere una carga inicial, no programa refrescos continuos.
- **`recargar`:** evita otra operación con el widget deshabilitado, solicita lista y entrega registros/error a `mostrar`.
- **`mostrar`:** retira tarjetas anteriores, crea otras con padre, avatar, estado, datos y botón de ficha; termina filtrando. El distintivo de estado se alinea arriba con su ancho natural y «Ver información →» queda a la derecha. `cantidadSimulaciones` escribe «1 simulación» o «N simulaciones».
- **`filtrar`:** combina nombre/correo, estado y presencia de simulaciones. Ordena por nombre, acceso o cantidad, con ID para desempates. Coloca una columna por debajo de 760, dos hasta 1180 y tres desde ahí. Actualiza contador y mensaje; la etiqueta de estado se oculta cuando está vacía para no dejar un hueco.
- **`resizeEvent`:** llama a la base y vuelve a distribuir con el mismo filtro.
- **`abrirFicha`:** primero autoriza consulta; después muestra perfil y simulaciones, edición, suspensión por motivo y eliminación. Cada cambio solicita nuevamente su propia autorización y revisión. Si se modifica, cierra la ficha y recarga. La ficha se arma con `armarDialogoPersona`:
  - encabezado con avatar de 80 px, estado, nombre y correo;
  - aviso «CUENTA DESHABILITADA» si corresponde;
  - fichas de «Datos personales» y «Actividad»;
  - una tarjeta `crearSeccion` por simulación.

  En la barra fija, «Deshabilitar cuenta» se inserta a la izquierda; «Cerrar ficha» y «Editar datos» (principal) quedan a la derecha. Las acciones de cada simulación usan `filaAcciones` (derecha, ancho natural); «Deshabilitar cuenta» y «Eliminar simulación» llevan el rol de peligro y los botones de guardar/confirmar el rol principal (ver [14](14-componentes-visuales.md)).

## FiltrosClientes

El constructor crea estado, orden, simulaciones y limpiar con etiquetas y accesibilidad. `adaptar` distribuye cuatro grupos en 1/2/4 columnas según anchos 500 y 820; solo redistribuye al cambiar el número. En cuatro columnas la de «Limpiar filtros» no se estira y el botón conserva su ancho; en una columna se oculta su etiqueta vacía de alineación. `resizeEvent` lo invoca y `minimumSizeHint` evita exigir un ancho excesivo.

Sus selectores son miembros públicos porque la pantalla conecta sus señales. La rejilla, grupos y número de columnas permanecen privados.
