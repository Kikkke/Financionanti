# 04 · Mi cuenta, edición y fotografía

Fuentes: [Perfil.cpp](../../Perfil.cpp), [EditarPerfil.h](../../EditarPerfil.h), [FotoPerfil.h](../../FotoPerfil.h), [AvatarUsuario.h](../../AvatarUsuario.h); presentación en [PanelPrincipal.cpp](../../PanelPrincipal.cpp). Las operaciones de servicio están declaradas en [Acceso.h](../../Acceso.h).

## Qué datos viven en cada lugar

MySQL conserva el perfil y la ruta de fotografía; el archivo de imagen está en el directorio de datos de la aplicación. La sesión mantiene una copia útil para mostrarla, pero el servicio lee de nuevo MySQL antes de guardar. Las contraseñas se verifican por hash y no se cargan como texto en el formulario.

## Perfil.cpp: auxiliares

| Elemento | Explicación |
|---|---|
| `errorPerfil`, `errorBD` | Crean un resultado de acceso fallido y centralizan el mensaje de persistencia. |
| `OperacionPerfil` | Obtiene el bloqueo compartido de registro/correo y abre transacción. `commit` confirma; destructor revierte si quedó abierta y libera el bloqueo. |
| `leerPropio` | Busca por ID de sesión, no por un ID editable. Revalida el rol exclusivo, la vigencia administrativa o la ausencia de suspensión del cliente, y bloquea la fila. |
| `auditar` | Para administrador inserta un evento de perfil propio; para cliente devuelve éxito sin crear evento administrativo. |
| `carpetaFotos` | Ubicación estándar de datos de aplicación más subcarpeta `fotos`. |
| `retirarFoto` | Solo intenta retirar un PNG propio con prefijo `perfil-`, dentro de la carpeta canónica esperada y que no sea enlace simbólico. No borra cualquier ruta recibida. |

## ServicioAcceso::actualizarPerfil

Este flujo corresponde a clientes; los administradores editan su cuenta desde su módulo ([10](10-gestion-administradores.md)).

1. Valida datos personales. Si alguno de los campos de nueva clave/confirmación está lleno, valida la contraseña y su coincidencia.
2. Abre `OperacionPerfil` y llama a `leerPropio`.
3. Construye una sesión nueva a partir de la actual, normaliza nombres/correo y conserva la foto leída de la base.
4. Compara los datos normalizados con los guardados; así los espacios o mayúsculas del correo no se convierten artificialmente en un cambio.
5. Si cambia contraseña, exige la actual correcta y rechaza que la nueva verifique contra el mismo hash. Después deriva el nuevo hash.
6. Si no cambió ni perfil ni clave devuelve «No hay cambios para guardar».
7. Busca correos de otras cuentas. Si el correo cambió, exige el código que llegó al nuevo y lo marca como usado. Actualiza `usuario`, ejecuta la auditoría que corresponda y confirma.
8. Devuelve la sesión actualizada únicamente al terminar correctamente.

Cambiar el correo o la contraseña exige la contraseña actual; los demás datos, no. Si cambió el correo, se avisa al anterior. Los campos vacíos de **nueva contraseña** significan conservarla; los apellidos siguen siendo obligatorios.

## ConfirmarCorreo.h: pedirCodigo y confirmarCorreoNuevo

`pedirCodigo` muestra `PantallaCodigo` dentro de una ventana y devuelve el código comprobado, o uno con ID 0 si se pulsa «Volver». La usan `confirmarCorreoNuevo` y «Revelar mi folio».

`confirmarCorreoNuevo` la usan este editor y los de clientes y administradores. Recibe el correo anterior, el nuevo y una función `continuar`:

1. Si son iguales, llama a `continuar` con un código vacío.
2. Si no, `iniciarCambioCorreo` revisa la contraseña actual (si la cuenta es propia) y que el correo esté libre, y le envía un código.
3. Llama a `pedirCodigo` y `comprobarCambioCorreo` revisa el código sin gastarlo.
4. Llama a `continuar` con el código; el servicio vuelve a revisarlo al guardar, por lo que no se puede saltar desde la pantalla.

## editarPerfil: formulario y callbacks

La función en `EditarPerfil.h` recibe referencias a los datos visibles, una función `autorizar` y opcionalmente un puntero a sesión. Devuelve si se aceptó el diálogo.

Construye un `DialogoGuardado` y lo arma con `armarDialogoPersona` (ver [14](14-componentes-visuales.md)):
- contenido desplazable con el título «Editar mi cuenta»;
- encabezado «EDITANDO» con avatar, nombre y correo;
- barra fija abajo con Cancelar y «Guardar cambios».

`formularioSeccion` crea dos secciones en tarjeta:
- «Datos personales»: nombre, apellidos en filas separadas, correo electrónico y fecha.
- «Contraseña (opcional)»: indica una sola vez que vacía se conserva y termina con las reglas de 8–15 caracteres. La contraseña actual aparece solo en el flujo con sesión.

Limita nombres y apellidos a 40 caracteres y el correo a 254; reutiliza el calendario y los controles de contraseña. El error se crea con `mensajeDialogo` (nombre `passwordHint`) en la barra fija, justo encima de los botones.

La lambda de Guardar toma los controles, valida y ejecuta el callback de autorización. Con sesión llama primero a `confirmarCorreoNuevo`: si el correo cambió, envía el código y lo pide. Después usa `ejecutarAcceso` y `actualizarPerfil`; solo después del éxito escribe la nueva sesión y las referencias de datos y acepta el diálogo. El error mantiene el formulario abierto.

La rama sin sesión actualiza solamente las referencias locales. Es una posibilidad del helper, no el recorrido persistente de Mi cuenta: `PanelPrincipal` sí pasa `&sesionActual`.

## FotoPerfil.h: cada función

**`botonFoto`:** fabrica el botón de cámara de 34 × 34, pinta su icono en el acento claro del tema con QPainter y asigna tooltip/nombre accesible.

**`avatarEditable`:** crea un grupo con el avatar y superpone la cámara en su esquina. Cambia el padre de ambos para que pertenezcan al grupo.

**`editarFoto`:** prepara un diálogo desplazable con previsualización, selector de archivo, restablecimiento, Guardar y Cancelar. Mantiene dos imágenes: `original` para recalcular el encuadre y `resultado` para lo que se guardará.

### Bloques internos de editarFoto

- Tres sliders controlan zoom de 100–300 % y desplazamiento horizontal/vertical de 0–100 %. Las etiquetas muestran el valor actual.
- La lambda `actualizar` desactiva ajustes si no hay foto; calcula el lado del recorte con el zoom; permite desplazamiento solo si hay espacio; obtiene coordenadas proporcionales y escala el cuadrado final a 512 × 512.
- Seleccionar abre el explorador para PNG/JPG/JPEG/WEBP/BMP. Rechaza archivos de más de 10 MiB y dimensiones declaradas mayores de 12000 por lado. `QImageReader` aplica orientación automática e intenta decodificar; una imagen ilegible produce error. Reduce la imagen de trabajo hasta 2048 × 2048 conservando proporción.
- Restablecer vacía `original`; eso representa volver al avatar predeterminado.
- Guardar llama a la autorización. Con sesión pasa un `QImage` al servicio mediante una tarea; con éxito actualiza sesión y foto. La rama sin sesión solo cambia la imagen local.
- Cancelar no sustituye la foto persistida.

## ServicioAcceso::guardarFoto

Acepta imagen vacía para retirar la foto o un recorte exactamente 512 × 512. Abre transacción, revalida el propietario y no pide folio. Rechaza retirar una foto que ya falta o guardar el mismo contenido de imagen.

Para una foto nueva crea la carpeta, genera `perfil-UUID.png` y escribe con `QSaveFile`. Luego actualiza `foto_ruta` y registra auditoría si procede. Si MySQL no confirma, retira el archivo nuevo; si confirma, retira la foto anterior.

La base y el sistema de archivos no participan en una única transacción distribuida: el código compensa los fallos retirando el archivo nuevo. La sesión recibe la ruta definitiva tras confirmar. Una ruta en SQL no contiene los bytes de la foto y puede requerir trasladar también las imágenes al cambiar de equipo.

## La página Mi cuenta en PanelPrincipal

La página se arma al final del constructor de `PanelPrincipal`, dentro de una tarjeta que ocupa la columna centrada:

- **Encabezado:** `avatarEditable` con un `AvatarCliente` de 96 px y `botonFoto`. Al lado, el distintivo CLIENTE, el nombre completo y el correo. A la derecha, «Editar mis datos» (`objectName` `editarPerfil`, `rol` principal, lápiz pintado con QPainter).
- **Fichas:** una lambda `ficha` llama a `agregarDato` de [FichaPersona.h](../../FichaPersona.h), que crea cada `QFrame#infoTile` con `marcoIcono`, una etiqueta pequeña y el valor seleccionable, y lo agrega a una `RejillaAdaptable`. El correo ocupa la fila completa; Nombre(s), Fecha de nacimiento, Apellido paterno y Apellido materno van en dos columnas desde 560 px.
- **Paneles:** la lambda `panel` usa `crearSeccion` para crear un `QFrame#panelCuenta` con icono, título y descripción. Los paneles comparten otra rejilla, lado a lado desde 760 px:
  - «Seguridad de la cuenta»: incluye «Cambiar contraseña».
  - «Tu actividad»: incluye «Ver mi historial →», que selecciona la página 1 del stack.

**Actualización.** La lambda `actualizar` copia el modelo `PerfilCuenta` a todas las etiquetas. La fecha usa `QLocale` es-MX, por ejemplo «1 de enero de 2000». `abrirEditor` encapsula la llamada a `editarPerfil`; la comparten «Editar mis datos» y «Cambiar contraseña», porque el cambio de contraseña vive en el mismo editor y exige la actual.

**Resumen de actividad.** `cargarActividad` se ejecuta al entrar a la página 4. Lanza `ServicioHistorial::listar` en `QtConcurrent::run` con su propia `ConexionBD` y recibe el resultado con un `QFutureWatcher`. Un contador compartido (`consultaActividad`) descarta respuestas de consultas anteriores. Muestra:
- el total de simulaciones;
- la primera simulación de la lista, que es la más reciente porque la consulta ordena por `creada_en DESC`;
- monto, tasa y meses de esa simulación.

Si la consulta falla, muestra un aviso y deja los datos intactos. Solo lee.

## AvatarCliente: encapsulación y polimorfismo

`foto` es privada. `setFoto` la sustituye y solicita un repintado con `update()`. `setIniciales(nombre, paterno)` guarda la primera letra de cada uno, elige uno de seis tonos cálidos a partir de las letras (siempre el mismo para la misma persona) y actualiza el nombre accesible. El constructor prepara tamaño, estilo y transparencia a eventos del ratón para que el botón superpuesto reciba clics.

`paintEvent` usa QPainter con suavizado. Si existe foto, la recorta en círculo y la dibuja sin borde (desde el 06/12/2026 ya no lleva aro cobre), con el mismo diámetro que el círculo de iniciales. Si falta la foto pero hay iniciales, pinta un círculo con el tono elegido y las letras centradas al 36 % del alto. Si tampoco hay iniciales, escala un sistema de coordenadas de 100 unidades y dibuja círculo, cabeza y cuerpo con el color del proyecto. Qt llama a esta redefinición virtual cuando debe pintar el widget.

## Fundido cruzado al cambiar la foto (opcional 17, 05/12/2026)

`AvatarCliente` tiene ahora dos formas de poner foto:
- `setFoto(imagen)`: cambio inmediato. Se usa al cargar la sesión.
- `cambiarFoto(imagen)`: si la imagen es distinta (compara `cacheKey`), el avatar está visible y las animaciones están activas, guarda la foto actual en `anterior` y un `QVariantAnimation` sube `mezcla` de 0 a 1 en 300 ms. Si no, se comporta como `setFoto`.

El dibujo de siempre (círculo con foto, iniciales o silueta) se movió a `dibujar(p, imagen)`. `paintEvent` primero dibuja `anterior` con opacidad `1 − mezcla` (entre `save` y `restore`) y luego `dibujar(p, foto)` encima. El resultado: la foto vieja se desvanece mientras aparece la nueva.

Lo usan el botón de cámara de `PanelPrincipal` (avatar del perfil y de la barra lateral), `perfilSesionActualizado` en `PanelAdministrador` y el editor de foto propia de `GestionAdministradores`.
