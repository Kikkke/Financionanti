# 10 · Administradores y folios

Fuentes: [ServicioAdministradores.h](../../ServicioAdministradores.h), [ServicioAdministradores.cpp](../../ServicioAdministradores.cpp), [GestionAdministradores.h](../../GestionAdministradores.h), [GestionAdministradores.cpp](../../GestionAdministradores.cpp).

## Datos y operaciones

`AdministradorGestion` contiene identidad, perfil, foto y revisión; `completo()` une nombres/apellidos. `ResultadoAdministradores` transporta registros, ficha, error y `folioEntregado`. Este último solo sale tras un alta o revelación propia confirmada.

`listar`, `consultar`, `crear`, `editar`, `eliminar` y `revelarPropio` son entradas públicas que delegan a `ejecutar`. `validarDatos` es estática: reutiliza perfil y clave, hace obligatoria la clave en altas y exige un nombre del que se puedan extraer tres letras A–Z para generar folio.

## Auxiliares del servicio

- `Transaccion`: bloqueo nombrado, transacción, commit y limpieza por destructor.
- `normalizar`: nombres en Unicode C y espacios simplificados.
- `prefijo`: descompone el nombre, pasa a mayúsculas, toma letras A–Z y conserva las primeras tres.
- `datosJson`: instantánea del perfil y estado de baja.
- `serializar`: JSON compacto.
- `revision`: huella del perfil y hash de contraseña; detecta modificaciones entre consulta y edición.
- `registro`: mapea una fila a estructura.
- `columnas`, `unionAdmin`: SQL común con administrador vigente y exclusión de rol cliente.
- `evento`: guarda auditoría; puede identificar otro administrador como autorizador. No registra el folio revelado.
- `fallo`, `errorBD`: resultados y mensaje de error.

## ejecutar, paso a paso

Primero exige sesión administrativa no restringida. Abre operación y relee el folio de la cuenta vigente. Para acciones distintas de LISTAR y REVELAR_FOLIO compara el código recibido con el folio de la sesión.

**LISTAR:** consulta perfiles activos ordenados por nombre y ID. No devuelve sus folios ni hashes.

**REVELAR_FOLIO:** exige el código de otro administrador vigente, diferente del propio, y que corresponda a una sola cuenta. Guarda evento con autorizador, confirma y solo entonces devuelve el folio del solicitante. No revela el del autorizador.

**CONSULTAR:** carga el objetivo y su revisión y entrega la ficha.

**ELIMINAR_ADMINISTRADOR:** rechaza eliminarse a sí mismo, verifica que se conserve al menos otro administrador y establece `eliminado_en`. Preserva usuario e historial.

**ALTA_ADMINISTRADOR / EDITAR_ADMINISTRADOR:** valida datos, verifica revisión para edición, normaliza, rechaza falta de cambios, busca correo duplicado y procesa clave nueva distinta de la actual.

En alta genera folio con prefijo de tres letras + nacimiento `ddMMyy` + dos letras aleatorias + dos dígitos. Busca colisión también entre folios de registros dados de baja; intenta hasta 100 veces. Inserta usuario y administrador. En edición actualiza perfil/hash, **no regenera folio** al cambiar nombre o nacimiento.

La operación termina con evento y commit. La entrega del folio solo ocurre si la operación completa tuvo éxito. Todos los administradores tienen el mismo conjunto de permisos; no existe un rol de superadministrador.

## Helpers de GestionAdministradores.cpp

`texto` y `boton` construyen elementos consistentes; `normalizar` simplifica búsqueda. `ejecutar` adapta una operación al trabajador con conexión propia.

`autorizar` recibe una `Confirmacion` y arma el diálogo compacto de [DialogoConfirmacion.h](../../DialogoConfirmacion.h): icono, título, resumen, folio de 13 con ojito, Enter y mensajes. Con la bandera `tercero` la etiqueta del campo pide el folio de otro administrador (revelación). Eliminar usa el rol `peligroLleno`. El código acompaña únicamente a la operación autorizada.

`mostrarFolio` usa el mismo diálogo compacto con el icono de candado y presenta el valor en un campo grande de solo lectura (`folioEntregado`), seleccionable; distingue alta de revelación. La foto propia pide el folio con `pedirFolio` (también con ojito) en lugar de `QInputDialog`. `contenido` arma el diálogo desplazable. `editar` reutiliza un formulario para alta y edición: ID cero representa alta; la validación del servicio se ejecuta antes de abrir autorización, y luego el backend la repite.

## Métodos de GestionAdministradores

| Método | Para qué sirve |
|---|---|
| Constructor | Arma su propio encabezado (`encabezadoPagina`, icono de escudo) con «+ Agregar administrador» como acción principal junto al título (64 px de alto, igual que el recuadro del icono); debajo, búsqueda, actualización con icono, contador, la lista en filas, el pie de paginación (`anteriorAdmins`, `siguienteAdmins`) y la nota «Ver, editar y eliminar se confirman con el folio de tu sesión». Programa la primera consulta. |
| `actualizarSesion` | Si el ID coincide con el actual, copia perfil/foto y emite `perfilSesionActualizado`. |
| `recargar` | Consulta lista, habilita agregar solo si fue correcta, sincroniza la sesión y llama a mostrar. |
| `mostrar` | Tras una consulta, ordena y pinta conservando la página vigente. |
| `filtrar` | Al cambiar la búsqueda, vuelve a la página 1, ordena y pinta. |
| `ordenar` | Busca por nombre/correo y deja tu propia cuenta al inicio (`stable_sort`), así «Revelar mi folio» siempre está en la primera página. |
| `pintar` | Construye solo las filas de la página visible (25 por página). Columnas: Administrador (avatar con iniciales si no hay foto, nombre y correo recortados), Rol (pastilla «TU SESIÓN» verde o «ADMINISTRADOR» neutra, ambas del mismo ancho y con el texto centrado; columna secundaria que se oculta en ventanas angostas) y acciones: «Ver información →» y, en tu fila, «Revelar mi folio» con rol principal; en las demás, «Eliminar» con rol de peligro. El lambda `igualar` da a ese segundo botón el mismo ancho mínimo en todas las filas, así «Ver información →» queda alineado. Muestra contador, error o aviso si solo queda un administrador. Sin coincidencias, la lista se oculta y aparece `vacioAdmins`. |
| `alta` | Abre editor, muestra folio tras éxito y recarga. |
| `eliminar` | Explica pérdida de acceso y conservación de actividad, autoriza, recarga y muestra el aviso breve «Administrador eliminado». |
| `revelar` | Solicita autorización de otro administrador y muestra exclusivamente el folio propio. |
| `ficha` | Consulta con folio. Con `armarDialogoPersona` muestra encabezado (avatar de 80 px, TU SESIÓN/ADMINISTRADOR, nombre, correo), fichas de datos personales y la sección «Seguridad» (contraseña protegida, folio reservado). La barra fija tiene «Cerrar ficha» y «Editar datos» (principal). Permite cambiar únicamente la foto propia. |

El editor (`editar`, en el espacio de nombres anónimo) usa el mismo armado. Tiene encabezado «EDITANDO» o, en el alta, la nota de permisos y folio. Sus dos secciones son «Datos personales» y «Contraseña»/«Contraseña (opcional)». El error `errorEditorAdmin` y los botones van en la barra fija.

En la ficha de otra persona no aparece una cámara editable. Para la foto propia se solicita el folio y se utiliza el servicio común de foto; el resultado actualiza el lateral. Contraseña y folio no se imprimen como datos de la ficha.

Los botones deshabilitados previenen errores de interacción; las prohibiciones de autoeliminación, rol y vigencia también existen en el backend. La documentación de pruebas incluye fallos de auditoría que deben revertir altas o cambios.

## Cambios de la Entrega B

- **Alta:** `alta` guarda en `porResaltar` el id que devuelve el servicio (`r.ficha.id`). `mostrar` abre la página donde quedó ese administrador y `pintar`, ya dibujadas las filas, lo lleva a la vista (`desplazarHasta`) y lo resalta (`resaltar`).
- **Eliminar:** tras autorizar, la fila del administrador se desvanece y se cierra (`salidaSuave`) y al terminar se llama a `recargar`.
