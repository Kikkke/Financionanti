# 12 · Actividad administrativa y detalle de cambios

Fuentes: [ServicioActividad.h](../../ServicioActividad.h), [ServicioActividad.cpp](../../ServicioActividad.cpp), [ActividadAdministrativa.h](../../ActividadAdministrativa.h), [ActividadAdministrativa.cpp](../../ActividadAdministrativa.cpp), [DetalleActividad.h](../../DetalleActividad.h).

## Estructuras

`FiltroActividad` reúne búsqueda, acción, administrador, página y fechas; comienza con los últimos treinta días. `EventoAdministrativo` contiene IDs, fecha, responsable, autorizador, acción, entidad, objetivo, descripción e instantáneas antes/después. `ActorActividad` asocia ID y nombre.

`ResultadoActividad` lleva eventos, catálogo de actores/acciones, detalle individual, error y métricas: total, participantes, apelaciones resueltas y página efectiva.

## ServicioActividad: funciones y SQL

`consultar` delega al ejecutor con filtros; `detalle` exige ID positivo y solicita un evento. `nombreAccion` traduce códigos internos conocidos a títulos legibles; conserva códigos desconocidos o indica que falta acción.

Los auxiliares `fallo` y `errorBD` construyen errores; `Lectura` abre transacción y la termina mediante rollback. El servicio es de consulta; no crea un evento por leer la actividad.

`uniones` reúne datos de actores, autorizadores y objetivos de usuario/simulación/apelación. `nombreActor` y `objetivo` preparan etiquetas con respaldos si faltan nombres. Algunos nombres de cabecera proceden de las relaciones actuales; los campos modificados se conservan en las instantáneas históricas. No hay que presentar toda etiqueta relacionada como una copia histórica inmutable.

`columnas` define la selección común y `leer` la transforma en evento.

### Protección de instantáneas

`filtrarJson` recorre objetos y arreglos y conserva solo claves explícitamente permitidas: perfil, estados, condiciones, importes, cuotas y respuesta, entre otras necesarias. Campos como hash, clave, folio o token no están admitidos.

`instantanea` distingue texto vacío, JSON inválido, contenido sin campos visibles y objeto válido filtrado. Devuelve JSON preparado para presentación o una explicación; no interpreta el contenido como SQL ni lo utiliza para consultar otra identidad.

### ejecutar

Rechaza sesiones no administrativas o restringidas. Valida fechas y filtros: Desde ≤ Hasta, límites de año, página/actor no negativos, búsqueda hasta 200 y acción hasta 64.

Abre transacción y verifica administrador vigente con `FOR SHARE`. Para detalle busca el ID, mapea cabecera y filtra ambas instantáneas.

Para listado obtiene catálogo de actores, marcando cuentas de baja, y acciones existentes. Construye condiciones con parámetros: fecha inicial inclusiva y día posterior a Hasta exclusivo; actor/acción opcionales y búsqueda literal con `LOCATE`. El texto de búsqueda no se vuelve código ni comodín LIKE.

La lambda `preparar` enlaza los parámetros comunes. Una consulta calcula COUNT total, COUNT DISTINCT de actores y resoluciones de apelaciones. Ajusta una página excesiva a la última disponible. Otra consulta devuelve ocho eventos ordenados por fecha e ID descendentes.

## ActividadAdministrativa: pantalla

El helper `texto` crea etiquetas y `consultarBD` abre conexión propia y decide consulta/lista o detalle.

El constructor prepara tres métricas, búsqueda, actualización con icono, actor, acción, Desde/Hasta, limpiar filtros, tabla de cinco columnas (uniformada con `pulirTabla`, todo a la izquierda) y paginación. Los nombres internos facilitan pruebas. Aunque reutiliza `crearCampoNacimiento` para los controles de fecha, cambia sus nombres accesibles a Desde/Hasta.

`adaptar` coloca filtros en 1, 2, 4 o 5 columnas (cortes en 600, 880 y 1100), con más ancho para los selectores que para las fechas; en cuatro columnas «Limpiar filtros» baja a la fila siguiente con su ancho natural y sin etiqueta vacía. También apila métricas/pie por debajo de 600 y oculta columnas secundarias de la tabla a anchos menores. El detalle sigue siendo accesible al seleccionar la fila. `resizeEvent` llama a esta adaptación; `minimumSizeHint` propone un mínimo manejable.

`actualizar(reiniciar)` vuelve a página cero si procede, incrementa `version`, vacía resultados y métricas y arranca un timer de **una sola ejecución de 200 ms**. Este pequeño aplazamiento agrupa cambios de filtros; no es un refresco periódico.

`consultar` evita superponer tareas y captura versión/filtros/sesión. Si llega un resultado de versión vieja vuelve a consultar el estado vigente. Con uno correcto reconstruye catálogos usando `QSignalBlocker` para no producir consultas al rellenarlos; conserva selecciones, incluso una sin eventos. Llena tabla/métricas y controla anterior/siguiente.

`detalle(fila)` valida posición, toma el ID, crea diálogo, consulta nuevamente el evento y lo muestra con `contenidoDetalleActividad`. Deshabilita el diálogo mientras carga para conservar su vida útil.

El texto va en un `QTextBrowser` (`textoDetalleActividad`) con barra de desplazamiento vertical cuando el contenido no cabe; así se nota que hay más información debajo (por ejemplo, en «Administrador creado»). Su estilo lleva selector: `QTextBrowser#textoDetalleActividad { … }`. Antes era una hoja de estilo sin selector y el relleno de 8 px también se aplicaba a la barra de desplazamiento, que quedaba oculta (corregido en la Fase 2, 05/12/2026).

## DetalleActividad.h: presentación profesional

**`valorActividad`:** transforma nulo a guion, booleano a Sí/No, fecha a día/mes/año, tasa escalada a porcentaje anual, importes de texto o números JSON a moneda con centavos, estados a español y meses a duración. Conserva la fracción de importes numéricos antes de formatear.

**`contenidoDetalleActividad`:** interpreta ambas instantáneas como objetos, crea cabecera con fecha/responsable/autorizador, objetivo y descripción escapados. Recorre una lista ordenada de nombres de campos comprensibles, compara antes/después y genera filas únicamente de campos distintos.

Si no hay campos comparables explica que se consulte la descripción. Si hay cuotas, crea una tabla adicional con interés/capital anterior y nuevo de **todas** las posiciones, hasta el tamaño mayor. Los lados ausentes muestran guiones; una operación de 480 meses no se recorta a una muestra.

Todo texto variable se escapa antes de incorporarlo al HTML. El resultado se envuelve con `documentoVisual`. Presentar HTML creado por la aplicación no equivale a ejecutar HTML proporcionado por un usuario.

## Métricas que cuentan (opcional 16, 05/12/2026)

Las tres métricas se crean como `CifraAnimada` (de [Animaciones.h](../../Animaciones.h)), una subclase de `QLabel`. `consultar` les asigna el total con `setText` y después llama a `animar()`. `text()` devuelve siempre el valor final (las pruebas lo leen al instante); solo `paintEvent` dibuja los valores intermedios durante 420 ms. Los intermedios usan el mismo formato que el valor final: si este no lleva comas («1466»), la cuenta tampoco (`QLocale::OmitGroupSeparator`).

## Tarjetas compactas (Fase 3, 05/12/2026)

Cada tarjeta de métrica usa márgenes de 16/10 px, 4 px entre título y cifra y política vertical fija (`QSizePolicy::Fixed`), así no crece con la ventana y la tabla queda más arriba.
