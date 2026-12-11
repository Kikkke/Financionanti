# 02 · Login, registro, sesión y validaciones

Fuentes: [Acceso.h](../../Acceso.h), [Acceso.cpp](../../Acceso.cpp), [PantallaLogin.h](../../PantallaLogin.h), [PantallaLogin.cpp](../../PantallaLogin.cpp), [PantallaRegistro.h](../../PantallaRegistro.h), [PantallaRegistro.cpp](../../PantallaRegistro.cpp), [PantallaCodigo.h](../../PantallaCodigo.h), [PantallaCodigo.cpp](../../PantallaCodigo.cpp), [PantallaRestablecer.h](../../PantallaRestablecer.h), [PantallaRestablecer.cpp](../../PantallaRestablecer.cpp), [TerminosRegistro.h](../../TerminosRegistro.h).

## Tipos que conectan pantalla y servicio

| Tipo o miembro | Significado |
|---|---|
| `VERSION_TERMINOS` | Versión del documento que el registro guarda como aceptada. Actualmente es `"1"`. |
| `DatosRegistro` | Nombre, paterno, materno, correo, clave, confirmación, nacimiento y dos indicadores independientes: lectura completa y aceptación. |
| `Rol` | `Ninguno`, `Cliente` o `Administrador`. Se comprueba contra la base, no solo contra el valor de memoria. |
| `Sesion` | ID, rol, datos de perfil, ruta de foto, nacimiento y, si procede, restricción, motivo y fecha de suspensión. No conserva la contraseña. |
| `Sesion::valida()` | Comprueba ID positivo y rol distinto de ninguno. Por sí sola no demuestra que la cuenta siga habilitada en MySQL. |
| `Q_DECLARE_METATYPE(Sesion)` | Declara el tipo al sistema de metatipos de Qt. |
| `ResultadoAcceso` | Sesión, mensaje de error y dos avisos de lo que falta: `requiereFolio` y `requiereCodigo` (con los datos del `codigo` enviado). `correcto()` exige ausencia de error y sesión válida. |
| `PeticionCodigo` | Lo que la pantalla del código necesita para terminar: correo, explicación, código enviado y las funciones `reenviar` y `confirmar`; `alComprobar` es opcional y solo se usa si falta otro paso. |
| `ServicioAcceso` | Expone registro, ingreso, edición propia, foto y el código para revelar el folio; conserva privados `bd` y el servicio de `correos`. Perfil y foto se implementan en `Perfil.cpp`. |

## Validaciones, función por función

**`Validaciones::correo`:** recorta extremos y comprueba estructura de correo con expresión regular, longitud total máxima 254, parte local máxima 64 y etiquetas del dominio de hasta 63. Rechaza espacios y formatos que no corresponden al patrón. Es validación de formato; no demuestra que el buzón exista; eso lo hace después el código enviado.

**`Validaciones::perfil`:** exige nombre y ambos apellidos, cada uno de hasta 40 según la medición del código. Permite letras Unicode, marcas de acento y espacios, con al menos una letra. Comprueba correo, fecha válida, que no sea futura y edad mínima de 18 años. No admite que falte uno de los apellidos.

**`Validaciones::clave`:** recorre puntos de código Unicode; exige 8–15, al menos una mayúscula, una minúscula, un dígito y un símbolo aceptado. Rechaza espacios y caracteres de control. Las marcas de acento no se consideran por sí solas un símbolo especial.

**`Validaciones::registro`:** reúne límites del texto original, perfil, contraseña, coincidencia y ambas banderas de términos. Recortar un texto no sirve para ocultar que se envió un campo excesivo cuando se comprueba su longitud original.

Los controles de interfaz ayudan a capturar, pero el servicio vuelve a validar porque también puede ser llamado desde pruebas u otra parte del programa.

## Contraseñas: Claves

`Claves::proteger` genera una sal aleatoria de 16 bytes con el generador del sistema y deriva 32 bytes mediante PBKDF2-HMAC-SHA-256 con 600000 iteraciones. Guarda identificador de algoritmo, iteraciones, sal Base64 y derivación Base64 separados por `$`. No guarda la clave original ni ofrece una función para recuperarla.

`Claves::verificar` separa las cuatro partes, exige el algoritmo e iteraciones admitidos, comprueba tamaños y Base64 canónico y deriva de nuevo usando la contraseña recibida. Recorre los bytes acumulando diferencias mediante XOR/OR antes de decidir igualdad. Eso evita salir en el primer byte distinto; no equivale a afirmar que toda la función tenga tiempo constante independientemente de todas sus entradas.

La sal hace que dos contraseñas iguales puedan producir representaciones distintas. Para impedir reutilizar la contraseña actual se verifica la nueva contra el hash existente; comparar únicamente cadenas de hashes recién generados sería incorrecto.

## Auxiliares de Acceso.cpp

`errorSql` centraliza el mensaje de fallo; `fallo` crea un resultado con error. `correoNormal` recorta y pasa a minúsculas. `fechaAhora` prepara una fecha textual para SQL. La clase `Transaccion` inicia la operación, informa si está disponible, confirma mediante `confirmar` y revierte desde el destructor si quedó pendiente.

El guardián local `Liberar` libera el bloqueo nombrado de registro al salir de su ámbito. Ese bloqueo y los `FOR UPDATE` coordinan operaciones concurrentes de la aplicación.

## Verificación en dos pasos

Registrarse e iniciar sesión piden un código de seis dígitos que llega al correo. Cada uno se divide en dos funciones:

| | Paso 1: revisar y enviar el código | Paso 2: comprobar el código y terminar |
|---|---|---|
| Registro | `iniciarRegistro` | `registrar` |
| Inicio de sesión | `iniciarIngreso` | `ingresar` |

El paso 1 nunca devuelve una sesión: solo `requiereCodigo`. Por eso la regla no depende de la pantalla; aunque alguien llamara al servicio directamente, sin el código no hay cuenta ni sesión.

Dos funciones privadas evitan repetir código: `pedirCodigo` envía con [ServicioVerificacion](01-arranque-conexion-compilacion.md) y `comprobarCodigo` lo revisa. Comprobar ocurre **antes** de abrir la transacción del registro o del ingreso, porque MySQL no admite una transacción dentro de otra.

## ServicioAcceso::iniciarRegistro y registrar

`iniciarRegistro` valida los datos, avisa si el correo ya está registrado y envía el código. `registrar` vuelve a validar, comprueba el código y entonces guarda la cuenta:

Valida y prepara el hash; inicia transacción; obtiene `GET_LOCK` para serializar los cambios que podrían duplicar correos; busca el correo normalizado entre todas las cuentas; y rechaza coincidencias.

Normaliza nombres a forma Unicode C y espacios simplificados, inserta `usuario` con aceptación de términos y fechas, obtiene el ID e inserta `cliente`. Solo devuelve una sesión utilizable después de confirmar. Si falla cualquier inserción, el destructor revierte el conjunto.

El registro normal siempre crea un cliente. No utiliza un selector para permitir al visitante convertirse en administrador.

## ServicioAcceso::iniciarIngreso e ingresar

Ambas usan la función privada `comprobarCredenciales`. `iniciarIngreso` la llama y, si todo coincide, descarta la sesión y envía el código. `ingresar` comprueba el código y la llama otra vez: la contraseña, el folio o el estado pudieron cambiar mientras llegaba el correo.

**`comprobarCredenciales`:** abre una transacción y consulta usuario junto con sus posibles roles, con bloqueo. Comprueba que el resultado sea inequívoco, verifica el hash y rechaza estados de rol inconsistentes o una cuenta administrativa eliminada.

Para un administrador, si falta el folio devuelve `requiereFolio`; con un folio compara su versión recortada y en mayúsculas con el de esa cuenta. Para un cliente consulta una deshabilitación abierta y, si existe, construye una sesión restringida con sus datos.

Actualiza `ultimo_acceso` en el acceso operativo habilitado, solo en el segundo paso (parámetro `registrarAcceso`). Un ingreso restringido para apelar no se usa para simular actividad normal. Confirma antes de entregar la sesión.

**`iniciarRevelarFolio` y `comprobarRevelarFolio`** envían y revisan el código con el que un administrador ve su propio folio. El correo se lee de la base (`correoAdministrador`), que además confirma que la cuenta siga vigente. El recorrido completo está en [10](10-gestion-administradores.md).

## PantallaLogin

La cabecera declara las señales `crearCuentaSolicitada`, `olvidoSolicitado` y `codigoSolicitado`, el constructor y `limpiar()`. La función de restablecimiento queda almacenada para poder limpiar controles construidos dentro del constructor.

El constructor crea título, explicación, campos de correo/contraseña, formulario, mensajes y botones. Los nombres internos permiten encontrar controles en pruebas. El correo se limita a 254; el campo de contraseña incorpora la acción de visibilidad.

La lambda de envío comprueba campos vacíos y llama a `ejecutarAcceso`. Si se requiere folio, abre un `QInputDialog` (`folioLogin`) protegido, con ojito (`agregarVisibilidad`) en su campo y botones «Cancelar»/«Confirmar»; se conserva `QInputDialog` porque las pruebas lo responden directamente. Cancelar evita continuar. El segundo intento usa correo, contraseña y folio. La lambda `pedirCodigo` cierra ambos caminos: muestra el error o prepara una `PeticionCodigo` y emite `codigoSolicitado`. Enter en los campos está conectado al mismo envío. El enlace de registro emite otra señal, sin crear directamente el panel.

`restablecer` borra entradas y mensajes y restablece el modo oculto de la contraseña; `limpiar` la invoca.

## PantallaRegistro

Construye el formulario dentro de un desplazamiento vertical, con nombres y apellidos de hasta 40, correo hasta 254, nacimiento y dos contraseñas. `agregarApellidos` crea filas independientes. Los validadores visuales de nombres permiten la edición parcial; la obligatoriedad final la comprueba el servicio.

Los bloques conectados a `editingFinished` y `textEdited` muestran o corrigen el aviso de correo. La lambda `revisar` muestra coincidencia de las contraseñas mediante `avisar`, que escribe el mensaje y oculta la etiqueta cuando queda vacía; así no reserva altura sin texto.

El contenido del registro se llama `registroContenido`. [Tema.h](../../Tema.h) usa ese nombre para reducir solo aquí el relleno de campos, fecha y enlaces; el formulario usa separación vertical de 4 px. Con ello los siete campos, la casilla y «Crear cuenta» caben a 1180 × 820 sin desplazarse, sin tocar el login y con los apellidos en filas separadas.

`CasillaTerminos : QCheckBox` redefine `nextCheckState()`: antes de permitir marcarla exige que se haya completado el recorrido del documento. La lectura no marca la aceptación automáticamente. El botón de creación se habilita cuando la casilla está marcada.

Al pulsar crear, se construye `DatosRegistro`, se valida y se envía al servicio en segundo plano. Si el código se envió, emite `codigoSolicitado` y conserva los campos por si el usuario vuelve; el formulario se limpia al entrar. El restablecimiento también borra las banderas de lectura/aceptación, devuelve nacimiento al valor inicial y lleva el desplazamiento al comienzo. Volver emite `volverSolicitado`.

## PantallaCodigo

Es la tercera página del stack de la tarjeta de acceso y la comparten registro, inicio de sesión y cambio de contraseña; también aparece en una ventana al cambiar el correo o revelar el folio ([ConfirmarCorreo.h](../../ConfirmarCorreo.h)). No sabe cuál la abrió: recibe una `PeticionCodigo` con dos funciones guardadas en `std::function` y solo las llama.

- **`abrir`:** muestra la explicación y el correo, y comienza la cuenta regresiva.
- **Campo:** al cambiar el texto conserva solo los números y como máximo seis, así se puede pegar el código con espacios.
- **`comprobar`:** llama a `confirmar` en segundo plano; si es correcto limpia y emite `accesoCompletado` (o llama a `alComprobar`, si falta otro paso), y si no, muestra el error.
- **`reloj` (`QTimer`):** cada segundo descuenta uno; al llegar a cero habilita «Reenviar código».
- **`limpiar`:** olvida la petición, que contiene la contraseña escrita. Se llama al entrar, al volver y al cerrar sesión.

`VentanaAcceso` recuerda en `origenCodigo` qué formulario la abrió para que «Volver» regrese a él.

## Restablecer contraseña

En el servicio son tres funciones; ninguna entrega una sesión:

- **`iniciarRestablecer`:** busca la cuenta con `buscarCuenta` y envía el código. Si no existe responde igual, sin enviar nada, para que nadie averigüe qué correos están registrados.
- **`comprobarRestablecer`:** revisa el código sin gastarlo (`gastar` falso), para pasar a la pantalla de la contraseña.
- **`restablecer`:** valida la contraseña, exige que sea distinta de la actual, gasta el código y guarda el hash nuevo. Vuelve a revisar el código porque la seguridad no debe depender de que la pantalla haya hecho el paso anterior.

`PantallaRestablecer` tiene un `QStackedWidget` con dos pasos: correo y contraseña nueva. Entre ambos se muestra `PantallaCodigo`; su `alComprobar` guarda el código y regresa al segundo paso con `claveSolicitada`. Al terminar emite `claveCambiada` y `VentanaAcceso` vuelve al login con el correo escrito. `limpiar` olvida el código y las contraseñas.

## TerminosRegistro.h: mostrarTerminos

Prepara un diálogo con título, explicación y `QTextBrowser`; introduce un documento HTML con la versión. Sus trece apartados explican finalidad, cuenta, uso permitido, acceso administrativo, simulaciones, deshabilitación, inactividad, apelaciones, datos personales, documentos, actividad, actualización y aceptación.

Los términos son texto informativo; no constituyen un filtro automático de palabras o imágenes. El código no debe explicarse como un moderador de contenido.

El botón de regreso empieza deshabilitado. La lambda `revisar` lo habilita cuando la barra llega al final; se llama al desplazar y mediante `singleShot(0)` tras establecer el diseño. Devuelve verdadero solo cuando se acepta ese regreso. Después el usuario decide marcar la casilla del registro. Alcanzar el final permite continuar, pero no demuestra comprensión del texto.

Las cuentas de la semilla se consideran previamente aceptadas por acuerdo del proyecto. Es distinto del procedimiento de un registro nuevo.

## Cambios de la Entrega B

En la esquina de la tarjeta hay un botón con una paleta para cambiar el diseño antes de entrar; se explica en [19 · Apariencia](19-apariencia.md).

En `VentanaAcceso.cpp`, la tarjeta de acceso entra con `entradaSuave` (fundido y leve subida) al abrir la aplicación. Al pasar a «Crear cuenta» el formulario entra desde la derecha (`entradaLateral(registro, 32)`) y al volver, desde la izquierda (`entradaLateral(login, -32)`).

## Cambios de la Fase 3

Las etiquetas de `PantallaLogin` y `PantallaRegistro` ya no llevan dos puntos («Correo electrónico», «Contraseña», «Fecha de nacimiento», «Confirmar contraseña»), igual que las de los apellidos. Ambos `QFormLayout` usan 6 px entre etiqueta y campo. La etiqueta vacía `passwordHint` del login reserva el renglón del error para que el botón no salte al aparecer un mensaje.
