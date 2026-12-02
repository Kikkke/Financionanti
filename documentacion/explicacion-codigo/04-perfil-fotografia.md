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

Este flujo corresponde a clientes; los administradores editan su cuenta desde su módulo y autorizan con folio.

1. Valida datos personales. Si alguno de los campos de nueva clave/confirmación está lleno, valida la contraseña y su coincidencia.
2. Abre `OperacionPerfil` y llama a `leerPropio`.
3. Construye una sesión nueva a partir de la actual, normaliza nombres/correo y conserva la foto leída de la base.
4. Compara los datos normalizados con los guardados; así los espacios o mayúsculas del correo no se convierten artificialmente en un cambio.
5. Si cambia contraseña, exige la actual correcta y rechaza que la nueva verifique contra el mismo hash. Después deriva el nuevo hash.
6. Si no cambió ni perfil ni clave devuelve «No hay cambios para guardar».
7. Busca correos de otras cuentas, actualiza `usuario`, ejecuta la auditoría que corresponda y confirma.
8. Devuelve la sesión actualizada únicamente al terminar correctamente.

No se exige contraseña actual para una modificación exclusiva de los datos personales en este flujo. Los campos vacíos de **nueva contraseña** significan conservarla; los apellidos siguen siendo obligatorios.

## editarPerfil: formulario y callbacks

La función en `EditarPerfil.h` recibe referencias a los datos visibles, una función `autorizar` y opcionalmente un puntero a sesión. Devuelve si se aceptó el diálogo.

Construye `DialogoGuardado`, un scroll, fondo, título, formulario y botones. Limita nombres/apellidos a 40 y correo a 254; reutiliza calendario y controles de contraseña. La contraseña actual aparece en el flujo con sesión.

La lambda de Guardar toma los controles, valida y ejecuta el callback de autorización. Con sesión usa `ejecutarAcceso` y `actualizarPerfil`; solo después del éxito escribe la nueva sesión y las referencias de datos y acepta el diálogo. El error mantiene el formulario abierto.

La rama sin sesión actualiza solamente las referencias locales. Es una posibilidad del helper, no el recorrido persistente de Mi cuenta: `PanelPrincipal` sí pasa `&sesionActual`.

## FotoPerfil.h: cada función

**`botonFoto`:** fabrica el botón de cámara de 34 × 34, pinta su icono con QPainter y asigna tooltip/nombre accesible.

**`avatarEditable`:** crea un grupo con el avatar y superpone la cámara en su esquina. Cambia el padre de ambos para que pertenezcan al grupo.

**`editarFoto`:** prepara un diálogo desplazable con previsualización, selector de archivo, restablecimiento, Guardar y Cancelar. Mantiene dos imágenes: `original` para recalcular el encuadre y `resultado` para lo que se guardará.

### Bloques internos de editarFoto

- Tres sliders controlan zoom de 100–300 % y desplazamiento horizontal/vertical de 0–100 %. Las etiquetas muestran el valor actual.
- La lambda `actualizar` desactiva ajustes si no hay foto; calcula el lado del recorte con el zoom; permite desplazamiento solo si hay espacio; obtiene coordenadas proporcionales y escala el cuadrado final a 512 × 512.
- Seleccionar abre el explorador para PNG/JPG/JPEG/WEBP/BMP. Rechaza archivos de más de 10 MiB y dimensiones declaradas mayores de 12000 por lado. `QImageReader` aplica orientación automática e intenta decodificar; una imagen ilegible produce error. Reduce la imagen de trabajo hasta 2048 × 2048 conservando proporción.
- Restablecer vacía `original`; eso representa volver al avatar predeterminado.
- Guardar llama a la autorización. Para administrador exige además el callback que obtiene su folio. Con sesión pasa un `QImage` al servicio mediante una tarea; con éxito actualiza sesión y foto. La rama sin sesión solo cambia la imagen local.
- Cancelar no sustituye la foto persistida.

## ServicioAcceso::guardarFoto

Acepta imagen vacía para retirar la foto o un recorte exactamente 512 × 512. Abre transacción, revalida el propietario y, para administrador, exige su folio. Rechaza retirar una foto que ya falta o guardar el mismo contenido de imagen.

Para una foto nueva crea la carpeta, genera `perfil-UUID.png` y escribe con `QSaveFile`. Luego actualiza `foto_ruta` y registra auditoría si procede. Si MySQL no confirma, retira el archivo nuevo; si confirma, retira la foto anterior.

La base y el sistema de archivos no participan en una única transacción distribuida: el código compensa los fallos retirando el archivo nuevo. La sesión recibe la ruta definitiva tras confirmar. Una ruta en SQL no contiene los bytes de la foto y puede requerir trasladar también las imágenes al cambiar de equipo.

## AvatarCliente: encapsulación y polimorfismo

`foto` es privada. `setFoto` la sustituye y solicita un repintado con `update()`. El constructor prepara tamaño, estilo y transparencia a eventos del ratón para que el botón superpuesto reciba clics.

`paintEvent` usa QPainter con suavizado. Si existe foto, recorta en círculo, dibuja la imagen y el borde. Si falta, escala un sistema de coordenadas de 100 unidades y dibuja círculo, cabeza y cuerpo con el color del proyecto. Qt llama a esta redefinición virtual cuando debe pintar el widget.
