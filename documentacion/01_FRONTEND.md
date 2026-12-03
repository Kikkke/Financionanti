# Frontend Qt — diseño aprobado y contrato de las pantallas

Consolidación: 25/11/2026. Actualizado: 02/12/2026. Leer [00](00_SISTEMA_Y_REQUERIMIENTOS.md) para alcance y estado, [02](02_BACKEND_CPP.md) para comportamiento y pruebas. El propietario autorizó mejorar el formato de Actividad, Acerca de, apelaciones y Mi cuenta, además de los ajustes visuales relacionados que fueran necesarios. Se conserva la identidad aprobada. Las entregas fechadas son historial; la sección final describe el último ajuste.

## 1. Identidad y dirección visual

Aplicación de escritorio C++/Qt Widgets. Referencias principales: login, dashboard y tarjetas ya aprobados por el usuario. El antiguo DESIGN.md con referencia Raycast solo aportó bordes, ritmo y composición; nunca autorizó sustituir la paleta. La referencia de preguntas frecuentes de Samsung inspiró la cuadrícula de Acerca de, no el fondo blanco.

Nombre: FinancionantiMex. Eslogan: «Una forma impresionanti de obtener un préstamo». Logo: bolsa/moneda con símbolo monetario y cuernos, reinterpretada del boceto del usuario; cobre y transparente. Está dibujado en `MarcaFinancionanti.h`, disponible como PNG en `assets/FinancionantiMex-logo.png`, y aparece en acceso, navegación, iconos de ventanas y PDF. No cambiar por un logo genérico.

La ilustración de acceso muestra a una persona con documento, monedas y calculadora, delante de un círculo gris cálido. Afuera es transparente. El usuario rechazó el contorno blanco grueso tipo pegatina: conservar trazos oscuros finos, círculo de fondo y detalles cobre. Login y registro comparten ilustración.

## 2. Paleta y tipografía reales

| Uso | Valor actual / criterio |
|---|---|
| Fondo base | #08090C, casi negro |
| Navegación lateral/superior | #141416 |
| Tarjeta | #171719 o rgba(23,23,25,245) |
| Campo editable | #1B1B20 |
| Texto principal | #F4F4F5 |
| Texto secundario | #B9ADA9; caption #A89F9C |
| Acento, foco y primario | #ED916F, cobre/durazno |
| Primario al pasar mouse | #FFAB89 |
| Texto sobre primario | #17100E |
| Selección lateral | Fondo #33241F, texto #F1A281, borde #624235 |
| Borde controles | #484248 |
| Tabla | #111116, alternas #1B181C, selección #633E31 |
| Encabezado tabla | #222124, texto #C4B9B5 |
| Badge | Fondo #27201E, texto #D4AFA0, borde #49362E |
| Deshabilitado | Fondo #242124, texto #AAA0A0 |

Fuente Segoe UI; base 14 px, títulos 26–28 px, métricas 25–29 px, secundarios 12 px. Tarjetas con radio 16 px, campos/botones 8 px, tarjeta de acceso 20 px. Bordes finos, borde superior más claro, sin sombras grandes. Espaciado basado en 8 px: bloques 16–24, interiores 20–24, controles 8–12.
`Tema.h` centraliza QSS; revisar también estilos locales en componentes antes de corregir un selector. Evitar cambios globales que arreglen un control y rompan login/calendario.

## 3. Fondo, imágenes y recursos

`FondoAcceso.h` pinta la cinta y el halo cobre sobre negro. No sustituirlo por un rectángulo negro plano en Inicio, Historial, Comparador, Acerca de ni administración. Paneles y etiquetas exteriores deben dejar visible el fondo; usar superficies oscuras solo donde ayudan a leer datos.

| Recurso | Uso y conservación |
|---|---|
| assets/acceso.png | Hero compartido login/registro; círculo cálido y persona, sin contorno blanco exterior |
| assets/simulador.png | Calculadora/monedas, cabecera |
| assets/historial.png | Carpeta/documentos/reloj |
| assets/comparador.png | Balanza y dos documentos |
| assets/acerca-de.png | Libro y bombilla |
| assets/FinancionantiMex-logo.png | Versión raster del emblema |
| assets/controles/*.xpm | Flechas blancas y marca de aceptación; empaquetadas en controles.qrc |
| assets/referencias/ | Originales/referencias históricas si están presentes; no borrar con documentación |

Iconos de cabecera simples, imágenes nítidas (originales alrededor de 1024 px), sin texto incrustado ni deformación. Para regenerar: ilustración editorial plana de finanzas, carbón/cobre/marfil, fondo transparente, margen alrededor, sin fotografía ni 3D. Las ilustraciones pequeñas pueden tener trazos claros discretos; el rechazo del usuario es al gran contorno blanco del hero de acceso.
Carga de imágenes: assets junto al ejecutable, después carpeta fuente definida por ASSETS_DIR; confirmar mecanismo en FondoAcceso. Distribuir assets y recursos necesarios; las rutas fuente no sirven en otro equipo. No regenerar imágenes para arreglar un layout.

## 4. Mapa de archivos de interfaz

| Archivo | Responsabilidad |
|---|---|
| main.cpp | QApplication, tema, estilo de selectores |
| VentanaAcceso.cpp/.h | Composición de marca y formulario, contenedor de paneles |
| PantallaLogin.cpp/.h | Correo, contraseña, ojo, navegación |
| PantallaRegistro.cpp/.h | Datos separados, scroll, aceptación y CasillaTerminos |
| TerminosRegistro.h | Documento completo v1 de 17/11/2026 y diálogo de lectura |
| PanelPrincipal.cpp/.h | Barra lateral cliente, Inicio y Mi cuenta, integración de módulos |
| PanelAdministrador.h | Navegación y sesión administrativa; integra clientes, administradores, apelaciones y actividad persistentes |
| GestionAdministradores.h/.cpp | Directorio, ficha, alta, edición, baja y revelación propia; foto propia y actualización del saludo |
| GestionClientes.h/.cpp | Directorio, fichas, edición de clientes/simulaciones y suspensión con folio |
| GestionApelaciones.h/.cpp | Solicitudes de cuenta restringida y revisión administrativa con respuesta y folio |
| HistorialSimulaciones.h/.cpp | Tabla buscable de registros persistidos y acciones por fila |
| VentanaAmortizacion.h/.cpp | Cuotas persistidas, resumen, actualización y exportación PDF |
| ComparadorSimulaciones.h/.cpp | Dos opciones persistidas, diferencias, empates y tabla |
| PantallaAyuda.h / ContenidoAyuda.h | Tarjetas de temas, glosario y explicaciones |
| ActividadAdministrativa.h/.cpp / DetalleActividad.h | Filtros, métricas, lista y detalle de auditoría; presentación de cambios Antes/Después |
| Presentacion.h | Icono común de actualizar, confirmación con Enter y documentos de lectura con formato |
| FiltrosClientes.h | Filtros adaptables y alturas uniformes |
| EditarPerfil.h / CamposNombre.h | Formulario común, nombre y apellidos |
| CampoNacimiento.h | Calendario español con día resaltado al pasar mouse |
| CampoContrasena.h | Mostrar/ocultar contraseña |
| FotoPerfil.h / AvatarUsuario.h | Selección, recorte y avatar circular |
| SelectorDesplegable.h | Lista emergente con scroll y EstiloSelectores |

## 5. Controles y estados comunes

- Hover cobre y foco visible. No confundir hover con selección permanente. Sidebar exclusiva: iluminar solo la ventana actual; volver a pulsarla no la apaga.
- Todos los campos deben permitir leer texto y placeholder sin recortes. Flechas de desplegables, números y calendario blancas sobre fondo oscuro.
- Calendario: selector mes/año, navegación clara y resaltado del día bajo el mouse. Mantener teclado y formato dd/MM/yyyy.
- Filtros: etiquetas transparentes, altura común (40 px en grupos administrativos), lista con barra lateral visible; seis opciones visibles como referencia, sin cortar las restantes. Popup limitado al espacio de la pantalla.
- FiltrosClientes reacomoda 4/2/1 columnas en torno a 820/500 px; Actividad usa 5/4/2/1 en torno a 1100/880/600 px. «Limpiar filtros» conserva su ancho natural. No reintroducir bloques negros detrás de las etiquetas.
- Importe MXN con separadores de miles y dos decimales, alineado a la derecha; fechas localizadas. Ordenar números por valor y no por su cadena formateada.
- Iconos con tooltip y nombre accesible: foto, editar, tabla, eliminar y actualizar. Actualizar se representa con flecha circular, sin palabra visible; conservar «Actualizar» como tooltip y nombre accesible. No añadir iconos decorativos en cada palabra.
- Enter/Intro en el campo de folio de confirmación ejecuta la misma acción que Confirmar. Mantener validaciones, bloqueo durante la operación y rechazo de envíos duplicados. Enter en mensajes multilinea sigue insertando un salto de línea.
- Mensajes de error claros junto al campo cuando sea posible. Diálogos para confirmación/errores de operación; cancelar nunca modifica datos.
- Texto de usuarios se muestra como texto plano (no interpretar HTML). Los términos educativos son contenido controlado.

## 6. Pantallas y contrato visual

### Acceso y registro

Dos zonas: marca/ilustración izquierda y formulario derecha. Fondo compartido. Ventana de referencia 1180×820, mínimo actual 920×700. La tarjeta actual tiene máximo 470 px lógicos; respetar escalado Windows, no deducir medidas directamente de capturas a 125 %.
Login conserva correo y contraseña (no nombres/apellidos para autenticarse), ojo, iniciar sesión, crear cuenta y el detalle amistoso `:)` aprobado. Los atajos Demo fueron retirados: el formulario valida las credenciales reales y solicita folio solo después de verificar la contraseña administrativa.
Registro: Nombre(s), Apellido paterno, Apellido materno, correo, nacimiento, contraseña y confirmación. Los apellidos están en **filas independientes nativas de QFormLayout**: la versión en dos columnas comprimió campos y encimó correo. No regresar a ella sin verificar su geometría.
Scroll **solo dentro del registro** si falta altura; sin borde ni fondo adicional. No envolver login y registro completos con un scroll que agregue marcos grises o encoga el formulario. Ya se quitaron las leyendas «Empieza a explorar…» y «Acceso de demostración» del registro.
Enlace Leer términos → diálogo con scroll vertical → al llegar abajo habilita Volver al registro. Casilla visible 20×20, borde cobre, marca XPM al aceptar, texto en dos líneas si hace falta. No marcarla automáticamente. Clic/espacio antes de completar muestra advertencia y la deja desmarcada. Crear cuenta depende de aceptación y validaciones. Restablecer estado para una nueva alta.

### Navegación y perfil

Sidebar con logo, nombre de la aplicación, foto del propietario o avatar por defecto y «Bienvenido, Nombre(s)». No mostrar apellidos en el saludo; sí en tarjetas/fichas. Ejemplos: Bienvenido, Enrique; Bienvenido, Christian Jared; Bienvenido, Uziel Alexander.
Cliente: Inicio · Simulador, Historial, Comparador, Acerca de, Mi cuenta y **Cerrar sesión**. Administrador: Clientes, Administradores, Apelaciones, **Actividad** y Cerrar sesión. El título de la página puede ser Actividad administrativa, pero el menú dice Actividad.
Mi cuenta usa tarjeta con avatar/cámara (96 px), distintivo CLIENTE, nombre y correo; botón «Editar mis datos» con lápiz y texto visible; datos en fichas con icono; bloque de seguridad con «Cambiar contraseña» y resumen de actividad (ver «Mi cuenta y Acerca de — 02/12/2026»). Contraseña representada como protegida; no mostrar hash. La nota «Déjala vacía para conservar la actual» aparece una sola vez, en la descripción de la sección «Contraseña (opcional)», en lugar de repetirse en cada campo (aprobado el 03/12/2026, ver «Fichas y editores de personas»).

### Inicio y simulador

Formulario por pasos, monto/tasa y plazo, accesos rápidos 3/6/12/24 meses. Métricas de mensualidad, intereses y total; mensualidad destacada. Tabla debajo con ayudas en encabezados, moneda MXN y alcance sin cargos adicionales. Calcular y Guardar ya están conectados conservando la composición. Explicación enlaza al tema de amortización.
Cuando cambien condiciones, indicar que se requiere recalcular: no presentar cifras viejas como nuevas. No añadir otro método «interés simple».

### Historial, detalle y PDF

Buscador por nombre, contador, ordenación, tabla con nombre/monto/tasa/plazo/acciones. Columna acciones de referencia 144 px lógicos, con icono tabla y X dentro de la MISMA columna. No restaurar los botones grandes «Consultar ejemplo» ni «Ver confirmación de eliminación».
Toda acción usa el ID asociado a la fila incluso después de ordenar/filtrar. Detalle abre la simulación correcta, con fondo, condiciones, fecha de guardado real, métricas, tabla de pagos y totales. No sumar saldos. Scroll dentro de la tabla; tarjetas apiladas en ventanas estrechas.
Exportación blanca para impresión, texto oscuro, cobre, logo, nombre, condiciones, fecha de emisión y fecha de guardado diferenciadas, tabla completa, encabezados repetidos y páginas numeradas. Actualmente QPdfWriter A4, 22 cuotas/página. Conservar multipágina; no reducir el plazo solo para que quepa en una hoja. Sustituir «EJEMPLO ILUSTRATIVO» al conectar datos reales por «Simulación informativa», no por una afirmación de crédito concedido.

### Comparador

Opciones A/B con selectores buscables y nombres sin sufijos de ID; los IDs siguen en los datos internos. Resúmenes y empates explícitos; tabla Concepto/A/B. Seleccionar dos registros distintos realiza la comparación. El catálogo se carga una vez y después solo se recarga al pulsar el icono Actualizar: sin temporizador ni recarga al guardar o volver. Avisar cuando montos son diferentes, sin presentar una opción universalmente mejor. Vacío/menos de dos registros y búsquedas sin resultados deben ser comprensibles.

### Acerca de

Ocho tarjetas completas pulsables con icono, título y breve descripción: alcance, recorrido, tasas, amortización, condiciones, lectura de tablas, glosario de 32 conceptos y fuentes. No adoptar fondo blanco de la referencia. Vistas de lectura con regresar a temas y scroll; apartados con encabezados y párrafos, glosario separado por términos y enlaces de consulta. Lenguaje sencillo y ejemplos; diferenciar nominal anual, efectiva, CAT, tasa cero y cuota fija. La descripción de funciones ya incluye los módulos integrados y no debe volver a decir que administración, apelaciones o actividad siguen en integración. Detalle de cada tema: encabezado «ACERCA DE · TEMA N DE 8», bloques numerados, recuadros IMPORTANTE/EJEMPLO, índice lateral en pantallas anchas y navegación anterior/siguiente (ver «Mi cuenta y Acerca de — 02/12/2026»). El texto educativo de `ContenidoAyuda.h` no cambió.

### Clientes y ficha

Tarjetas siguiendo Administradores: avatar circular de persona, no inicial suelta; nombre completo, correo, último acceso, estado y simulaciones. Buscador nombre/correo; estado; A–Z/Z–A, accesos recientes/antiguos, más/menos simulaciones; con/sin simulaciones; limpiar y contador. Tarjetas con márgenes uniformes.
Ficha con identidad, fecha de nacimiento, último acceso, estado y número de simulaciones; bloques de condiciones con acciones compactas. Suspender no elimina al cliente. Confirmación por folio para cambios. Mostrar la foto persistida del propietario; no crear perfiles independientes por ventana.

### Administradores y ficha

Tarjetas con avatar, nombre completo, correo y distintivo de sesión. Alta compacta; no grandes botones de eliminar ocupando toda la tarjeta. Consultar requiere folio propio. Foto editable únicamente en la ficha de la cuenta en sesión; no añadir controles de cámara en fichas ajenas. Folio oculto salvo flujo autorizado de revelar propio; contraseña nunca visible en ficha. Alta muestra folio recién generado para copiar. Mantener confirmación de contraseña en alta y edición.

### Apelaciones y actividad

Apelaciones: métricas pendiente/aprobada/rechazada, buscador, filtro y tarjetas con mensaje/estado/motivo/respuesta. Aprobar primario, rechazar secundario, ambos a la derecha con su ancho natural. Motivo de rechazo en QTextEdit con ajuste de palabra y sin scroll horizontal. Mensajes largos no ensanchan ventana. Cuenta restringida ve estado y respuesta de sus solicitudes.
Actividad: tres métricas (acciones filtradas, administradores distintos participantes, apelaciones resueltas), búsqueda, filtros administrador/acción/desde/hasta, limpiar. Tabla fecha-hora/responsable/acción/elemento/detalle. Referencia actual ocho filas por página y anterior/siguiente. Todos los administradores ven el mismo registro, no solo sus actos. Estado vacío con métricas cero.

### Editor de foto compartido

Avatar circular por defecto; vista previa circular del recorte cuadrado. Seleccionar imagen, acercamiento 100–300 %, horizontal/vertical 0–100 con centro 50. Selección actual inicia zoom 120 % para facilitar movimiento. Deshabilitar desplazamiento solo si no existe margen real y explicar que se aumente zoom. Foto final actual 512×512; carga se reduce a 2048×2048, rechaza >12000 px por lado o decodificación inválida.
Admite PNG/JPG/JPEG/WEBP/BMP según QImageReader disponible. Restablecer icono solo modifica vista previa; guardar confirma; cancelar descarta todo. Administrador confirma con su folio; cliente solo cambia su propia imagen. Mantener foto coherente en sidebar, perfil y listados después de guardar.

## 7. Comprobaciones visuales obligatorias

Probar Windows a 100/125/150 % si están disponibles, tamaño mínimo y maximizado; formularios largos y diálogos deben tener scroll sin campos comprimidos. Revisar nombres compuestos, correos largos, mensajes multilinea, nombres de simulación de 50 caracteres, filtros con muchas opciones, tabla de 480 cuotas y PDF multipágina.
Verificar hover/foco/selección/deshabilitado y casilla marcada/desmarcada; teclado Tab, espacio y Enter; acciones cancelar; ningún campo tapado por etiqueta. No asumir que `sizeHint` sin estilo es igual al tamaño final.
El plugin offscreen usado en pruebas anteriores a veces renderizó cuadrados en lugar de letras por fuentes: sirve para medidas y lógica, NO valida legibilidad visual real. Validar con ventana real/captura antes de afirmar que está perfecto.

## Retirada completa del prototipo al integrar el backend

Acuerdo explícito del propietario, 25/11/2026: revisar **todos los textos y comportamientos del frontend**, incluidos los mensajes pequeños, para que la versión integrada no conserve referencias al prototipo. Esta revisión es obligatoria para cada función que se conecte y para el cierre de la integración.

- Quitar o sustituir «Demo», «Demostración», «Modo prototipo», «Datos de muestra», «Datos ilustrativos», «Ejemplo ilustrativo», «Cambios temporales», «No se guardan al cerrar», «Próximamente» y cualquier frase equivalente, aunque sea una nota, etiqueta, placeholder o tooltip.
- Revisar login, registro, barras laterales/superiores, tarjetas, filtros, tablas, perfiles, fichas administrativas, diálogos de folio y confirmación, errores, notificaciones, estados vacíos, ayuda/Acerca de, títulos de ventanas y PDF exportados. No limitar la limpieza a los encabezados visibles.
- Retirar accesos de demostración que eviten autenticar, credenciales sugeridas del prototipo, navegación directa sin validación, resultados fijos y listas locales independientes. Conectar las pantallas a la sesión y a los datos persistidos correctos.
- Sustituir botones deshabilitados provisionalmente por acciones reales cuando se implementen. Conservar estados deshabilitados legítimos por permisos, validaciones o ausencia de datos.
- Reescribir ayudas y mensajes según el comportamiento real. No afirmar que se guardó, autenticó, autorizó o exportó algo hasta comprobar el éxito de la operación.
- Conservar el fondo, paleta, logo y composición aprobados. Esta limpieza no autoriza un rediseño ni eliminar los datos iniciales SQL acordados; tampoco borrar ejemplos educativos útiles del glosario.
- Mantener el aviso de que las simulaciones son informativas y no constituyen una oferta, aprobación o contrato de préstamo. En PDF puede usarse «Simulación informativa» al sustituir «Ejemplo ilustrativo»: el alcance informativo sigue siendo verdadero en la versión final.

**Criterio de finalización:** revisar cadenas del código y recorrer las pantallas de ambos roles, incluidos diálogos, errores y PDF. No debe quedar ninguna referencia de prototipo presentada al usuario en los flujos ya integrados. Las menciones históricas de esta documentación sí se conservan para explicar el punto de partida. Buscar palabras es una ayuda; comprobar su contexto evita eliminar avisos o ejemplos educativos válidos.

La retirada se hace junto con la implementación real de cada función; ocultar los mensajes por sí solo no completa el backend. Esta actualización modifica únicamente documentación.


## Integración de acceso — 26/11/2026
Se conservan paleta, fondo, ilustración, tarjeta y controles aprobados. Login muestra
errores y estado de verificación; los formularios se bloquean mientras procesan
en segundo plano. Ambos apellidos son obligatorios. Contraseñas: 8–15 caracteres
con mayúscula, minúscula, dígito y símbolo; sin espacios ni controles.
Registro mantiene lectura hasta el final y aceptación manual, sin marcar la casilla
automáticamente. Al completar o abandonar un flujo se limpian campos y visibilidad
de contraseñas. Cerrar sesión destruye el panel anterior; no reutiliza sus datos.
El acceso restringido muestra información real del cliente autenticado y consultas
de apelaciones de su propiedad. El envío de apelaciones aún no está conectado.
Los módulos no integrados conservan avisos explícitos de datos temporales.

## Perfil propio persistente — 26/11/2026
Mi cuenta y la ficha del administrador en sesión guardan datos y foto propios.
Validaciones compartidas: nombre y ambos apellidos obligatorios, letras/espacios y
máximo 40 caracteres; correo válido y único entre todas las cuentas; mayoría de edad;
nueva contraseña de 8–15 caracteres, mayúscula, minúscula, número y símbolo, sin espacios.
Para cambiarla se verifica la contraseña actual y se rechaza reutilizarla. Ambos campos
nuevos vacíos conservan la contraseña. Se rechaza guardar cuando no hay cambios reales.
ServicioAcceso revalida el rol/estado, usa transacción y bloqueo compartido con registro.
Los editores esperan el resultado fuera del hilo gráfico antes de actualizar las vistas.

Foto: se conserva selección/recorte; se limita entrada a 10 MiB y 12000 píxeles por lado,
y se guarda PNG 512×512 en AppDataLocation/fotos. MySQL guarda foto_ruta, no los bytes.
Guardar escribe un archivo nuevo, confirma SQL y retira el anterior solo dentro de la
carpeta gestionada. Fallo SQL retira el nuevo; restablecer guarda NULL. La misma foto
se rechaza. Respaldar base y carpeta de fotos juntas. No se requiere modificar el SQL.
Los cambios propios del administrador registran actividad sin claves, hashes ni folios.
Edición administrativa de terceros, directorio de clientes y sus vistas siguen pendientes.

## Simulador conectado — 26/11/2026
Formulario inicialmente vacío y métricas sin resultados ficticios. Nombre limitado a
50 caracteres; monto/tasa/plazo se capturan como texto para evitar que un spinbox
corrija entradas inválidas al perder foco. Punto decimal, sin separadores de miles,
como indica la ayuda. Se conservan los accesos rápidos de plazo y el estilo de campos.
Calcular muestra las tres métricas y todas las filas; cambiar cualquier campo limpia
resultados y deshabilita Guardar hasta recalcular. Confirmación junto al formulario;
no se vacían entradas tras error. Durante la escritura se bloquean controles y navegación.
Tras éxito, otro clic o recalcular las mismas condiciones no repite el último guardado.
Excepción (02/12/2026): si el cliente elimina desde Historial justo esa simulación guardada, Guardar se habilita de nuevo con un aviso; eliminar otra simulación no lo habilita.
La tabla tiene scroll vertical y, en ventanas estrechas, horizontal para leer los importes.
Se inspeccionaron capturas nativas a 1180×820 y 920×700, incluida tasa 200 % a 480 meses.

## Historial conectado — 27/11/2026
Se conserva tarjeta, tabla, buscador, contador y la columna única de acciones de 144 px.
Se añadió Actualizar para recargar o reintentar. Cargar no bloquea el hilo gráfico:
se deshabilitan acciones mientras consulta y se informa del estado. Se distinguen
historial vacío, búsqueda sin coincidencias, error de conexión y acceso deshabilitado.
La búsqueda local ignora acentos/mayúsculas; los importes, tasas y plazos se ordenan
por valor numérico. El ID acompaña cada fila y cada botón, incluso con nombres iguales.
Eliminación: diálogo con nombre y Cancelar como opción predeterminada; la lista cambia
solo tras commit. Un error de escritura conserva las filas; una denegación de acceso
limpia los datos y deshabilita acciones. Búsqueda y orden se conservan al actualizar.
La consulta de amortización está deshabilitada y explicada; doble clic/Enter no abren
el antiguo ejemplo. Se retiraron muestras del historial y se actualizaron ayuda y textos.
Revisión nativa a 1180×820 y 920×700: tabla, filtros y botones legibles.


## Amortización y PDF entregados — 28/11/2026
Esta entrega sustituye las referencias anteriores a detalle deshabilitado o cálculo de muestras. ServicioAmortizacion consulta condiciones y cuotas persistidas, valida propietario, rol, suspensión, secuencia, capital y saldo final; deriva pagos y saldos sin recalcular intereses. VentanaAmortizacion abre por ID desde historial, muestra primer pago, último pago, totales y fechas reales; actualiza cada cinco segundos y permite reintentar. Si el registro deja de estar disponible limpia la tabla e impide exportar.
El PDF A4 conserva todas las cuotas, 22 por página, encabezados repetidos, numeración y totales finales. Revalida acceso bajo transacción y bloqueos de lectura hasta terminar; QSaveFile confirma el archivo completo sin escritura parcial. Cancelar no crea archivos; reemplazar requiere confirmación. No se modificó el esquema ni la base principal; no es necesario ejecutar Financionanti.sql.
Verificación: PruebasAmortizacion 7 passed/0 failed y PruebasHistorial 6 passed/0 failed en base aislada. Incluye 1, 22, 23, 44, 60 y 480 meses, tasa cero, permisos, cuotas inconsistentes, cancelación y eliminación mientras el detalle está abierto. Se inspeccionaron capturas Qt y PDF renderizados. Próximo módulo pendiente: comparador real; presentar plan y nivel recomendado antes de implementarlo.


## Comparador conectado — 28/11/2026
Se conservan fondo, tarjetas y selectores buscables. Ahora usan IDs del historial; nombres iguales llevan su número para distinguirlos. Las cuatro tarjetas resumen primer pago, intereses, total y plazo. El detalle tiene siete filas, incluido el último pago y aviso cuando difiere del primero. Se avisa si los montos difieren y se explican empates completos. Las tarjetas se distribuyen en cuatro, dos o una columna según el ancho, con scroll de página y tabla.
Al entrar, guardar o pulsar Actualizar se recarga el catálogo. La revisión periódica cada cinco segundos actúa cuando hay dos selecciones completas y ningún desplegable abierto. Cambios de texto limpian resultados; errores, registros retirados y cuentas con cero/una simulación tienen mensajes propios. Se retiran los ejemplos y leyendas temporales de este flujo.

Revisión visual nativa: 1180×820 y 920×700, incluido nombre de 50 caracteres; tarjetas, advertencias y tabla legibles mediante scroll. Capturas comparador-normal.png, comparador-tabla.png y comparador-reducido.png en build-codex.


## Comparador con actualización manual — 28/11/2026
Por indicación del propietario, se retira la revisión cada cinco segundos y las recargas al guardar o regresar al módulo. El catálogo se carga una vez por sesión al abrir el comparador; después solo se renueva con Actualizar. Las opciones se siguen comparando al seleccionarlas, con validación de acceso en cada consulta. Los resultados mostrados permanecen hasta una selección nueva o una actualización manual. Esta decisión sustituye las referencias anteriores a recargas automáticas del comparador.


Ajuste solicitado: los selectores del comparador muestran únicamente el nombre, sin ID visible. El ID se conserva en los datos internos de cada opción. El tooltip muestra monto, plazo y tasa para distinguir nombres repetidos; los cambios de índice también disparan la comparación aunque el texto coincida.

## Directorio y ficha de clientes conectados — 28/11/2026
GestionClientes.h/.cpp sustituye la rama temporal de Clientes de PanelAdministrador. Se conservan tarjetas, fondo, filtros y composición; se usa una columna en ancho reducido y dos en ancho amplio. Búsqueda por nombre/correo ignora acentos y mayúsculas. Fecha nula muestra Sin acceso; contador y filtros usan simulaciones no eliminadas. Actualizar conserva búsqueda/filtros y un fallo limpia las tarjetas obsoletas.
Ficha: consulta por ID con folio, foto del propietario, nombres separados en edición, nacimiento, último acceso, estado/motivo y simulaciones persistidas. Cada acción pide una nueva autorización; cancelar no cambia datos. El editor de perfil comparte validaciones (nombres/apellidos hasta 40, ambos obligatorios, correo, mayoría de edad y contraseña); vacío en ambas contraseñas conserva la existente. Edición de simulación usa el motor y sus límites, muestra totales antes de confirmar y reemplaza cuotas al guardar. Guardado correcto cierra la ficha y recarga el directorio para evitar datos viejos. Formularios largos tienen scroll; durante escrituras no se permite cerrar el diálogo.

Revisión visual de clientes: capturas nativas a 1180×820 y 920×700, ficha, editor de perfil y editor de simulación. Controles accesibles mediante scroll. Artefactos e informes de prueba en build-codex (no versionados).

## Directorio de administradores conectado — 29/11/2026
GestionAdministradores.h/.cpp sustituye el listado y formularios temporales de PanelAdministrador. Conserva fondo, tarjetas y navegación aprobados. Búsqueda por nombre/correo ignora acentos y mayúsculas; Actualizar conserva la búsqueda; fallar la carga retira tarjetas viejas y permite reintentar. Rejilla de dos columnas o una según ancho, formularios con scroll y controles bloqueados durante operaciones asíncronas.
La ficha requiere folio de la sesión, muestra contraseña protegida y folio reservado. Alta y edición tienen nombres y apellidos separados (40 caracteres cada uno), nacimiento, correo y doble contraseña. En edición, ambas contraseñas vacías conservan la actual. Guardar vuelve a pedir folio; cancelar no registra actividad. No se muestra la cámara en fichas ajenas. Foto propia pide folio nuevamente al guardar; nombre y avatar de la barra lateral se actualizan al confirmar MySQL.
El folio creado se entrega en un diálogo seleccionable después del alta, sin copiar automáticamente al portapapeles. Revelar mi folio solo aparece en la tarjeta propia y exige otro administrador. No hay revelación para terceros; con un único administrador se explica por qué no está disponible. Eliminar está deshabilitado para la sesión propia y el último administrador; el servicio revalida estas condiciones.

Revisión visual nativa del 29/11/2026: directorio a 1180×820 y 920×700, ficha y editor con desplazamiento vertical. Capturas admins-normal.png, admins-reducido.png, admin-editor.png y admin-ficha.png en build-codex. Se comprobó actualización del saludo tras editar datos propios, ausencia de cámara ajena y recorrido completo de alta/edición/revelación/baja mediante QtTest.

Corrección del destello de ventana blanca — 29/11/2026: las tarjetas de GestionClientes y GestionAdministradores se crean con su widget de gestión como padre. El filtro puede llamar setVisible antes de añadirlas a la rejilla sin que Qt las convierta temporalmente en ventanas independientes. Se conserva el diseño y el filtrado existentes.

## Interfaz de apelaciones persistente — 29/11/2026
GestionApelaciones.h/.cpp integra los dos roles manteniendo tema, tarjetas y controles existentes. VentanaAcceso sustituye el historial limitado de la cuenta suspendida por motivo/fecha actuales, solicitudes/respuestas, campo con contador 0/2000, Enviar, Actualizar y Cerrar sesión. Pendiente única deshabilita el envío; aprobación muestra la indicación de volver a ingresar. Error de conexión limpia resultados viejos y permite reintentar; el borrador se conserva si falla enviar.
PanelAdministrador retira objetos de clientes/apelaciones de muestra. Apelaciones muestra tarjetas ordenadas por fecha/ID descendente, búsqueda sin distinción de acentos o mayúsculas, filtro de estado y Actualizar. Contadores por estado corresponden a la búsqueda; Mostrando refleja además el filtro de estado. Cada tarjeta incluye mensaje, motivo/fecha de suspensión y resolución/responsable cuando existe. Los textos de usuarios se presentan como texto plano y con desplazamiento para mensajes largos.
Resolver abre un diálogo con respuesta (obligatoria en ambos resultados), folio de sesión y confirmación/cancelación. Aprobación propone un texto editable; rechazo empieza vacío. Campos limitan el texto a 2000 caracteres. Durante el guardado no se permite cerrar el diálogo. Error conserva el formulario; éxito lo cierra y recarga la consulta. Las tarjetas se crean con padre desde el principio para evitar ventanas blancas transitorias. La vista de Actividad es el único módulo administrativo que aún presenta datos temporales.

Revisión visual de apelaciones: capturas nativas de panel administrativo a 1180×820 y 920×700, diálogo de resolución y cuenta restringida desde el login. La pantalla restringida dispone además de scroll exterior para mantener accesibles los controles al reducir altura; las tarjetas y textos largos tienen su propio desplazamiento. Capturas apelaciones-admin.png, apelaciones-admin-reducido.png, apelacion-resolver.png, apelaciones-cliente-login.png y apelaciones-cliente-reducido.png en build-codex. La prueba detecta tarjetas mostradas como ventanas independientes y confirma que no reaparece el destello blanco.

## Actividad administrativa persistente — 29/11/2026
ActividadAdministrativa se divide en .h/.cpp y recibe la sesión real. Se conservan tres tarjetas métricas, filtros adaptables, tabla, paginador y detalle; se añade Actualizar. Administradores y acciones provienen de los eventos guardados, con IDs/códigos internos; actores con baja se identifican sin perder su historial. Cada fila abre un detalle de solo lectura por clic o activación de teclado, también cuando las columnas auxiliares se ocultan por ancho. El detalle incluye al autorizador cuando existe, referencia de objetivo, descripción e instantáneas legibles.
Se retiraron eventos ficticios y leyendas ilustrativas de Actividad y del panel. Los errores se muestran en el contador, tabla/métricas viejas se vacían y se permite Actualizar. No hay controles de modificación/borrado ni exportación nueva. Se mantiene la paleta, fondo y distribución del frontend aprobado; no se añade una pantalla distinta.

Revisión visual de Actividad: capturas nativas a 1180×820 y 920×700, más diálogo de detalle. Métricas conservan acento cobre y tamaño de 29 px; tabla y página tienen desplazamiento, columnas auxiliares se ocultan según ancho y se explica que cualquier fila abre el detalle. Capturas actividad-normal.png, actividad-reducida.png y actividad-detalle.png en build-codex, excluido de Git.

## Mejora visual implementada — documentación del 30/11/2026

El propietario pidió dar formato profesional al contenido de Actividad, Acerca de, apelaciones y Mi cuenta. Autorizó también mejoras visuales relacionadas y sustituyó el texto del botón Actualizar por un icono. Se mantiene negro/cobre, Segoe UI, fondo compartido, navegación y reglas de cada módulo.

| Apartado | Cambio implementado |
|---|---|
| Detalle de actividad | Diálogo más amplio y lectura con fecha, responsable/autorizador, elemento afectado y descripción. Tabla Dato / Antes / Después con etiquetas comprensibles, fechas, porcentajes e importes MXN; comparación de cuotas cuando están registradas. Sin JSON crudo visible. |
| Acerca de | Guías divididas en secciones numeradas con títulos cobre, párrafos espaciados y ancho de lectura limitado. Glosario organizado por término con separadores; se conservan las fuentes enlazadas. El texto de funciones refleja los módulos integrados. |
| Apelaciones del cliente | Suspensión destacada, encabezado de solicitudes, actualización compacta, historial oculto cuando está vacío y mensaje orientativo. Formulario en tarjeta propia, contador, campo de altura limitada, envío proporcionado y salida separada. |
| Apelaciones administrativas | Solicitud legible dentro de la tarjeta y respuesta diferenciada, con fecha y responsable. Se conservan filtros, estados y acciones de resolver con folio. |
| Mi cuenta | Identidad y foto como cabecera, separador, sección de datos personales y bloque de seguridad. Se conserva lápiz de edición y cámara; el editor propio agrupa datos y cambio de contraseña, con fondo y desplazamiento. |
| Actualizar | Icono de flecha circular cobre, botón de 42×42 px e icono de 22 px, tooltip y nombre accesible «Actualizar». Aplicado a historial, amortización, comparador, clientes, administradores, apelaciones y actividad. |
| Confirmación administrativa | Enter/Intro desde el campo de folio activa Confirmar en clientes, administradores y resolución de apelaciones, mediante una misma función. Los diálogos nativos de entrada de folio conservan su comportamiento propio. |

Los mensajes de solicitudes/respuestas se muestran como texto plano. El detalle de actividad escapa los datos antes de incorporarlos a su documento de lectura. El icono de actualización conserva la conexión y política de recarga de cada pantalla; no añade actualizaciones automáticas al comparador.

### Referencias y decisiones visuales

La referencia principal fueron las capturas del propietario y los componentes existentes. Se consultó la guía Refero de diseño y su material local de tipografía, controles e iconos; la búsqueda en el servicio devolvió `NO_SUBSCRIPTION`, por lo que no se obtuvieron referencias externas de ese servicio. No atribuir el resultado a pantallas de Refero que no se consultaron.

Decisiones: mantener la paleta y los iconos de trazo fino existentes; diferenciar títulos, datos y ayuda; limitar el ancho de lectura; agrupar información relacionada y evitar grandes espacios reservados cuando no hay contenido. Los cambios se aplican a las vistas aprobadas y controles compartidos, sin sustituir la marca ni introducir un sistema visual diferente.

### Verificación y continuación

Antes del aplazamiento se inspeccionaron capturas nativas de la guía, Mi cuenta a 1180×820 y 920×700 y la presentación del detalle de actividad. Artefactos locales: `build-codex/pulido-ayuda.png`, `pulido-glosario.png`, `pulido-cuenta.png`, `pulido-cuenta-reducida.png` y `pulido-actividad.png`; la captura del glosario se generó, pero su inspección final sigue pendiente. No son assets de la aplicación.

El usuario reportó sus pruebas manuales y pidió documentar antes de continuar con las comprobaciones del asistente. Quedan la inspección de apelaciones con el nuevo formato, el editor de perfil y la regresión restante indicada en 02. No declarar verificados todos los tamaños, textos máximos o escalados con estas capturas parciales.

## Cierre visual de la revisión final — 30/11/2026

Esta revisión, autorizada después de la entrega documental, sustituye los pendientes del apartado anterior. Se inspeccionaron capturas nativas de edición de perfil, glosario, comparador reducido, apelaciones del cliente y administrador, detalle real de actividad y mensajes de longitud máxima. Las suites recorren ayuda/perfil, formularios administrativos y navegación; se conservan el fondo y el ajuste por desplazamiento en ventanas pequeñas.

Se detectó que una solicitud de 2000 caracteres sin espacios forzaba una barra horizontal extensa. Solicitud y respuesta ahora usan el documento de lectura con ajuste de palabra o por carácter y altura según contenido; el desplazamiento largo queda en el historial. Los textos se escapan antes de generar el documento: una cadena como `<b>literal</b>` se ve literalmente, no se interpreta como marcado, y no abre enlaces externos. Se verificaron la solicitud máxima, la respuesta larga, ausencia de desplazamiento horizontal y conservación del texto completo. Capturas `apelacion-texto-maximo.png` y `apelacion-respuesta-maxima.png` en `build-codex`.

El detalle de actividad conserva centavos cuando un importe llega como número JSON, además del formato de cadena decimal que usan los servicios actuales. La comparación de hasta 480 cuotas no se trunca. Los iconos de actualización y Enter conservan las acciones existentes; el comparador sigue siendo manual.

La revisión se hizo en Windows local y su escalado actual, con capturas de referencia a 1180×820 y 920×700 y diálogos con scroll. No se acredita una matriz completa de escalados 100/125/150 % ni otros equipos. Resultados y advertencias de QtTest en 02.

## Pulido visual y responsivo con Claude — 02/12/2026

El propietario aprobó tres fases de mejora («ejecuta todo») y conservar la paleta oscura/cobre actual, sin modo claro. Nivel indicado por el propietario: Claude en esfuerzo alto.

**Fase A — errores visuales.** Concordancia «1 simulación / N simulaciones» y «1 simulación guardada» en tarjetas y ficha de clientes. «Calcula» con mayúscula en Acerca de. Los distintivos (`badge`) no saltan de línea y se alinean con su ancho natural (arriba en tarjetas, a la izquierda en apelaciones) en vez de estirarse como cajas altas. Registro compacto solo dentro de `registroContenido` (relleno de campos 8 px, separación vertical 4 px, aviso de contraseñas oculto cuando está vacío, márgenes del acceso 24/20 px): a 1180 × 820 se ven los siete campos, la casilla, «Crear cuenta» y «Ya tengo una cuenta» sin desplazarse. Los apellidos siguen en filas separadas. El distintivo del simulador no estaba cortado en la app: la prueba capturaba antes de recalcular el layout.

**Fase B — responsividad.** `columnaCentrada` limita el contenido a 1320 px y lo centra en cliente, Ayuda y administración. Clientes y Administradores: 1/2/3 columnas con cortes en 760/1180 px. Filtros en una fila cuando hay espacio (ver sección 5). Etiquetas de estado vacías ocultas. La tabla de Actividad se ve sin desplazarse a 1180 × 820.

**Fase C — jerarquía y coherencia.** Tres niveles de botón: principal cobre (`rol="principal"`), peligro con contorno de advertencia (`rol="peligro"`) y secundario neutro. Peligro: Deshabilitar cuenta, Eliminar simulación y Eliminar administrador. Principal: Guardar cambios y Confirmar de los diálogos, Aprobar y reactivar y Confirmar resolución. Rechazar sigue siendo secundario. Acciones a la derecha con su ancho natural (`filaAcciones`). Panel administrativo con barra superior (ruta y distintivo «PANEL ADMINISTRATIVO») y encabezado de categoría, título, descripción e ícono de 64 px, igual que el cliente. Cuenta deshabilitada: logotipo y marca, columna de 1100 px, sin bloque negro mientras carga; la lista mide lo que su contenido (140–340 px).

**Comprobación.** Diez suites, 78 casos aprobados y cero fallos (sin `esquemaYSemillas`, que solo aplica a una base limpia); siguen los seis avisos de teclado conocidos. 78 capturas de un arnés temporal fuera del repositorio, que solo lee de la base aislada: 100 % (1920 × 1040), 125 % (920 × 700, 1180 × 820, 1536 × 824) y 150 % (1280 × 700, 920 × 700) con `QT_SCALE_FACTOR`. Límites: a 150 % y 920 × 700 el registro necesita desplazarse (permitido por la sección 6). En una pantalla 1080p al 150 % el alto útil (~680 px) es menor que el mínimo de la ventana (700 px). Las escalas de 100 % y 150 % se emularon, no se probaron en otro monitor.

**Volver al diseño anterior a la fase C.** `build-revision-claude/antes-fase-c.patch` (diff contra HEAD) y `build-revision-claude/antes-fase-c/` (copias de los archivos) guardan el estado A+B, ambos ignorados por git. Para revertir solo la fase C se restauran los archivos de código de esa carpeta (no los `.md`, que ya documentan las tres fases), se devuelven `Presentacion.h` y `pruebas/PruebasApelaciones.cpp` a HEAD y se recompila.

## Mi cuenta y Acerca de — 02/12/2026

El propietario aprobó el plan completo («Si, incluye todo todo») porque ambas vistas se veían demasiado sencillas. Esfuerzo alto de Claude. Solo presentación: no cambian servicios, SQL ni el texto educativo.

**Mi cuenta.**
- Encabezado con avatar de 96 px y cámara, distintivo CLIENTE, nombre completo, correo y botón principal «Editar mis datos» (lápiz más texto).
- «Datos personales» en fichas con icono cobre: correo en fila completa; Nombre(s), Fecha de nacimiento (formato largo, p. ej. «1 de enero de 2000»), Apellido paterno y Apellido materno en dos columnas desde 560 px. Los apellidos siguen separados.
- «Seguridad de la cuenta»: escudo, «Contraseña protegida» y botón secundario «Cambiar contraseña», que abre el mismo editor (la contraseña actual se pide ahí).
- «Tu actividad»: número de simulaciones guardadas, nombre y condiciones de la última, y «Ver mi historial →». Es de solo lectura: reutiliza `ServicioHistorial::listar` en un hilo cada vez que se entra a Mi cuenta.
- Seguridad y actividad van lado a lado desde 760 px y apiladas en ventanas estrechas. Sin separador ni ancho máximo propio: la tarjeta ocupa la columna centrada de 1320 px.

**Detalle de Acerca de.**
- Encabezado con «ACERCA DE · TEMA N DE 8», título, resumen e icono del tema en un recuadro de 64 px. «← Volver a los temas» sigue arriba.
- Temas 1–6: cada sección es un bloque con barra cobre a la izquierda, número en círculo cobre y texto de 15 px. El ancho de lectura máximo es 860 px.
- Recuadros IMPORTANTE (fondo cálido) para alcance, límites, saldo pendiente, «Antes de decidir» e interpretación. Recuadros EJEMPLO (borde punteado) para primer pago, caso sin intereses, comparación de plazos y fórmula.
- En «Ejemplo de préstamo», cada mes se muestra como tabla con las mismas palabras y cifras de la guía; el saldo final va resaltado.
- Desde 1060 px aparece el índice lateral «EN ESTE TEMA», que desplaza la página a cada sección.
- Glosario: los 32 términos en fichas, en dos columnas desde 640 px.
- Fuentes: nota y tres tarjetas pulsables con icono y dominio, que abren el sitio. Pasan a 2 columnas desde 560 px y a 3 desde 860 px.
- Al final de cada tema: tarjetas «← Tema anterior» / «Siguiente tema →» con el nombre del destino.

**Comprobación.** Diez suites, 78 aprobados y 0 fallos (los seis avisos de teclado conocidos). Las capturas del arnés temporal cubren página visible y página completa de Mi cuenta y de los temas 1, 4, 6, 7 y 8:
- 125 % a 920 × 700, 1180 × 820 y 1600 × 900.
- 100 % a 1180 × 820.
- 150 % a 920 × 700 y 1180 × 820.

Durante la revisión se corrigieron el fondo negro detrás de las rejillas, el artículo centrado sin índice lateral y una tarjeta de fuentes huérfana.

**Volver al diseño anterior.** `build-revision-claude/antes-cuenta-ayuda.patch` (diff contra HEAD) y `build-revision-claude/antes-cuenta-ayuda/` (copias) guardan el estado previo, ignorados por git. Para revertir solo este cambio:
1. Restaurar de esa carpeta `PanelPrincipal.cpp`, `PantallaAyuda.h`, `Presentacion.h` y `Tema.h`.
2. Recompilar.

Los `.md` pueden quedarse: esta sección documenta el cambio.

## Fichas y editores de personas — 03/12/2026

El propietario pidió mejorar las fichas y los editores de cliente y administrador y aprobó todas las propuestas («Si, ejecuta todas las propuestas»). Esfuerzo alto de Claude. Solo presentación: no cambian validaciones, folio, confirmación administrativa, servicios ni SQL.

**Diálogos afectados:** Información del administrador, Editar/Nuevo administrador, Ficha del cliente, Editar datos del cliente y Editar mi cuenta.

**Fichas.**
- Encabezado con avatar de 80 px, distintivo, nombre y correo:
  - Administrador: TU SESIÓN o ADMINISTRADOR. En la ficha propia, la cámara usa el estilo principal.
  - Cliente: su estado en mayúsculas, el mismo que en su tarjeta (por ejemplo ACTIVO o DESHABILITADA).
- «Datos personales» en fichas con icono, igual que Mi cuenta. El correo ocupa la fila completa; Nombre(s), Fecha de nacimiento (formato largo), Apellido paterno y Apellido materno van en dos columnas desde 520 px.
- Administrador: sección «Seguridad» con las fichas «Contraseña: Protegida» y «Folio: Reservado». Nunca se muestran sus valores.
- Cliente: sección «Actividad» (último acceso y número de simulaciones). Si la cuenta está deshabilitada, aparece un aviso «CUENTA DESHABILITADA» con fecha y motivo. Cada simulación es una tarjeta con icono, condiciones, intereses y sus acciones.
- Barra fija abajo, fuera del desplazamiento: «Cerrar ficha» (secundario) y «Editar datos» (principal). En la ficha del cliente, «Deshabilitar cuenta» (peligro) queda a la izquierda, separado de las otras acciones.

**Editores.**
- Encabezado «EDITANDO» con avatar de 56 px, nombre y correo. En el alta de administrador se muestra la nota de permisos y folio; al editar un administrador, la de «El folio y la foto no se modifican».
- Dos secciones en tarjeta:
  - «Datos personales»: los apellidos en filas separadas; los rótulos son «Correo electrónico» y «Fecha de nacimiento».
  - «Contraseña (opcional)»: la nota «Déjala vacía para conservar la actual» aparece una vez, seguida de las reglas de 8–15 caracteres. En el alta se titula «Contraseña», obligatoria; en Editar mi cuenta incluye «Contraseña actual».
- Barra fija con Cancelar y «Guardar cambios» (principal). El mensaje de error va justo encima de los botones y no ocupa espacio cuando está vacío.
- La altura del diálogo no supera el espacio disponible de la pantalla.

**Código común.** `FichaPersona.h` reúne encabezado, fichas, secciones, aviso, barra fija y mensaje de error. `IconosVisuales.h` contiene ahora `IconoTema` y `marcoIcono` (antes en `PantallaAyuda.h`), con un icono nuevo de candado. Mi cuenta usa las mismas funciones. Se conservaron todos los `objectName` que usan las pruebas.

**Comprobación.** Diez suites, 78 aprobados y 0 fallos, con los seis avisos de teclado conocidos. Además, las suites Administradores, Clientes y el editor de Acceso se corrieron al 100, 125 y 150 % (8/8/3 aprobados en cada escala). Sus capturas se copiaron como `dlg-*` en `build-revision-claude/capturas/`. Con el arnés se capturó «Editar mi cuenta» con un error de validación y su contenido completo (`editor125-*`, `editor150-*`); esa prueba no escribe en la base.

**Volver al diseño anterior.** El estado previo está en `build-revision-claude/antes-fichas-editores.patch` y en `build-revision-claude/antes-fichas-editores/`, ignorados por git. Para revertir:
1. Restaurar de esa carpeta `GestionAdministradores.cpp`, `GestionClientes.cpp`, `EditarPerfil.h`, `PanelPrincipal.cpp`, `PantallaAyuda.h`, `Tema.h` y `CMakeLists.txt`.
2. Borrar `FichaPersona.h` e `IconosVisuales.h`.
3. Recompilar.
