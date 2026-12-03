# 11 · Apelaciones y reactivación de cuenta

Fuentes: [ServicioApelaciones.h](../../ServicioApelaciones.h), [ServicioApelaciones.cpp](../../ServicioApelaciones.cpp), [GestionApelaciones.h](../../GestionApelaciones.h), [GestionApelaciones.cpp](../../GestionApelaciones.cpp).

## Qué representa una apelación

Cada solicitud pertenece a un **episodio de deshabilitación**, no solo al usuario. Así una apelación antigua no debe resolver una suspensión nueva.

`ApelacionGuardada` contiene IDs de solicitud/cliente/suspensión, nombre/correo, motivo, mensaje, estado, respuesta, responsable, fechas de suspensión/creación/resolución/reactivación y revisión.

`ResultadoApelaciones` contiene registros y error, además del ID/motivo/fecha de suspensión vigente y una bandera de solicitud pendiente.

## ServicioApelaciones

`listar` consulta según rol; `enviar` solicita una apelación para el episodio indicado; `resolver` traduce el booleano aprobar a APROBAR_APELACION o RECHAZAR_APELACION. Todas pasan por `ejecutar`.

`validarMensaje` exige contenido distinto de espacios, máximo 2000 unidades de QString y rechaza controles salvo salto de línea, retorno y tabulador. Se aplica a la solicitud y a la respuesta. No evalúa automáticamente si un argumento es razonable o si contiene lenguaje ofensivo.

### Auxiliares

`Operacion` coordina bloqueo y transacción; `fallo`/`errorBD` crean errores. `consulta` reúne apelación, suspensión, cliente, usuario y responsable de resolución. `leer` mapea las 17 columnas y calcula una revisión SHA-256 que incluye sus valores y distingue nulos.

### ejecutar: autorización y ramas

Valida sesión y rol: el envío requiere cliente restringido; resolver requiere administrador vigente; listar tiene alcance distinto para cada uno. Abre la operación y revalida el rol real. Resolver exige el folio del administrador de la sesión.

La lambda `suspension` consulta **MySQL**, no confía en el motivo/fecha guardado en sesión y rechaza más de una suspensión abierta.

**LISTAR:** administrador recibe solicitudes generales; cliente, solo las suyas. Ordena por fecha e ID descendentes y marca si hay una pendiente.

**ENVIAR:** valida mensaje; exige que el ID siga siendo el de la suspensión vigente; busca cualquier apelación pendiente de ese cliente. Si no existe, inserta solicitud PENDIENTE y confirma. El bloqueo coordina solicitudes concurrentes.

**RESOLVER:** lee solicitud con bloqueo; compara revisión y verifica que siga pendiente, sin resolución ni reactivación. Comprueba que corresponda al episodio abierto y que exista exactamente una pendiente. Actualiza estado/respuesta/fecha/responsable. Si aprueba, cierra la suspensión estableciendo `reactivada_en`; si rechaza, la deja abierta.

Registra auditoría antes/después y confirma ambas cosas juntas. No modifica `ultimo_acceso` por una aprobación. Después de reactivar, el cliente debe volver a iniciar sesión para obtener una sesión operativa.

## Helpers de interfaz

`etiqueta` crea texto plano y ajustable; `boton` crea acciones sin autoDefault; `normalizar` facilita buscar por nombre/correo; `fecha` trata fechas válidas y ausentes; `estadoVisible` traduce estados y distingue uno desconocido.

`ejecutar` realiza trabajo con conexión propia y entrega resultado al hilo de interfaz. `campoMensaje` crea QTextEdit de texto plano con estilo, altura limitada y contador. En `textChanged`, un QTextCursor retira lo que exceda 2000; el servicio también valida el límite.

## GestionApelaciones, constructor

Para un cliente muestra nombre, aviso de suspensión, solicitudes, actualización con icono, formulario de revisión y cierre. El botón Enviar empieza deshabilitado hasta conocer el estado real. La lista y el formulario tienen alturas controladas para evitar espacios desproporcionados: `AlturaLista` vigila el contenido de la lista del cliente y ajusta su altura máxima entre 140 y 340 px. Resumen, estado y lista empiezan ocultos; mientras se consulta solo aparece el aviso de estado, sin el bloque negro de una lista vacía.

Para un administrador añade búsqueda y filtro de estado, sin formulario de nueva solicitud. Ambos roles utilizan la misma clase, pero con composición de controles diferente.

La lambda Enviar valida, captura identidad/episodio/texto y llama al servicio. En error conserva el contenido y muestra el aviso; en éxito limpia y recarga. Una carga inicial diferida obtiene el estado.

## Cada método

**`recargar`:** evita doble operación si está deshabilitado, muestra consulta y solicita lista.

**`mostrar`:** retira/oculta tarjetas anteriores y sus elementos de layout; recorre datos, aplica búsqueda y filtro, cuenta pendientes/aprobadas/rechazadas y crea tarjetas. Mensaje y respuesta pasan por `escaparTexto` y `DocumentoLectura`; no interpretan HTML del usuario. Una respuesta tiene fecha y, para administración, responsable.

Los botones de aprobar/rechazar solo aparecen para pendientes no reactivadas, alineados a la derecha: aprobar con rol principal y rechazar como secundario, según el contrato de 01. La lista se oculta si no hay elementos y se muestra un estado vacío comprensible. En cliente habilita mensaje/envío solo si la consulta fue correcta, hay suspensión actual y no existe pendiente; si ya se reactivó explica el reingreso.

**`resolver`:** abre diálogo con identidad, campo de respuesta, folio y botones. Aprobar precarga una respuesta editable; rechazar pide explicación. Valida, confirma por botón o Enter en folio, ejecuta el servicio y recarga tras éxito.

La señal `salirSolicitado` devuelve el control a la raíz. No hay chat, respuesta encadenada en tiempo real ni aceptación automática: cada solicitud tiene una resolución administrativa.
