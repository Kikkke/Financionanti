# 14 · Componentes compartidos y recursos

Estos archivos evitan repetir controles y mantienen la apariencia común. Las funciones de presentación no sustituyen validaciones ni permisos del servicio.

## Tema.h: temaOscuro

[Tema.h](../../Tema.h) devuelve una cadena QSS global. `QStringLiteral` construye el texto de forma adecuada para QString y el literal crudo `R"(...)"` permite escribir varias líneas sin escapar comillas.

| Grupo de reglas | Qué controla |
|---|---|
| QWidget | Fondo, texto, fuente y tamaño general. |
| sidebar, card, topbar | Separación de navegación, tarjetas y barra superior mediante fondos, bordes, redondeo y espaciado. |
| title, brand, brandAccess, brandSidebar, brandSlogan | Jerarquía de títulos y marca. Algunos selectores se conservan aunque no todos se utilicen en cada pantalla. |
| avatarAdmin, passwordHint, sampleNotice | Presentación de identidad/avisos y mensajes de formulario. |
| quickTerm, helpLink, amortizationTable | Plazos rápidos, enlace de interpretación y relleno de celdas del simulador. |
| muted, caption, section, eyebrow, badge, metric, metricAccent | Texto secundario, categorías, encabezados, distintivos y cifras. |
| QLineEdit, QComboBox y spin boxes | Fondo, borde, selección, relleno y foco de entradas. |
| QPushButton y primary | Estados normal, hover, foco, marcado y deshabilitado; diferencia la acción principal. |
| QTableWidget / QHeaderView | Alternancia de filas, encabezados y selección. |
| sidebar QPushButton | Navegación con marca de apartado activo. |
| page, helpContent, comparisonContent, activityFilterGroup | Transparencias y ajustes locales de contenedores. |
| comparisonNotice, resultados y tabla de comparación | Aviso y jerarquía de comparación. |
| topicCard / topicLink / topicIcon | Tarjetas completas de ayuda y estados de interacción. |
| historyActionCell / deleteRow | Acciones por fila del historial. |
| dashboard | Espaciado específico de controles del panel. |
| assetIllustration | Fondo transparente para imágenes. |
| QScrollBar / QScrollArea / QToolTip | Desplazamiento y ayudas emergentes. |
| access, illustration, authStack, authCard | Capas transparentes del acceso y tarjeta del formulario con sus reglas específicas. |
| QDateEdit, drop-down y arrows | Indicadores visibles, áreas de clic y recursos XPM del calendario/selectores. |
| QCalendarWidget y sus subcontroles | Navegación mensual, fines de semana, menú y fechas seleccionadas/deshabilitadas. |
| selectorOpciones | Lista desplegable, hover, selección y scrollbar propios. |

`#card` selecciona un objectName; `:hover` representa un estado; `::down-arrow` representa un subcontrol. El QSS se parece a CSS, pero lo interpreta Qt Widgets, no un navegador. Los estilos locales de algunos diálogos complementan o prevalecen sobre reglas globales.

## FondoAcceso.h

**`FondoAcceso`:** constructor delega al QWidget. `paintEvent` rellena fondo oscuro, escala coordenadas a 1180 × 820, dibuja halo radial y cinta con curvas Bézier y gradiente lineal. No necesita una imagen externa para ese fondo.

**`IlustracionAcceso`:** tiene constructor predeterminado para `acceso.png` y otro que acepta nombre de archivo. Ambos llaman a `preparar`: configura tamaño/política, carga primero desde assets junto al ejecutable y después desde ASSETS_DIR, y define descripción.

Su `paintEvent` escala la imagen conservando proporción y considerando densidad de pantalla. Si no existe imagen, dibuja una composición alternativa de círculos, tarjeta, texto y gráfica. `imagen` permanece privada. Los dos constructores son sobrecarga; el repintado es una redefinición virtual.

## MarcaFinancionanti.h

`iconoFinancionanti` genera cuatro resoluciones (32, 64, 128 y 256). Sobre un lienzo lógico de 100 unidades dibuja cuernos, moneda, signo monetario y bolsa con QPainterPath, trazos y rellenos; agrega cada pixmap a un QIcon.

`logoFinancionanti(lado)` produce una etiqueta del tamaño solicitado con ese icono escalado y nombre accesible. La ventana usa el icono y los laterales usan la etiqueta. El PNG de marca para PDF es un recurso distinto.

## CampoContrasena.h

`iconoVisibilidad(visible)` pinta ojo y, según estado, trazo diagonal. `agregarVisibilidad` deja inicialmente QLineEdit en Password, agrega una QAction al extremo y conecta `toggled`. Al activarla cambia echoMode, icono, texto y tooltip.

Ocultar en pantalla no cifra el texto del control. La protección al persistir está en `Claves::proteger`.

## CampoNacimiento.h

`CalendarioNacimiento` conserva privada la posición del puntero. El constructor define tamaño, lunes como primer día, encabezados cortos y fines de semana cobre; instala un filtro en el viewport interno.

`eventFilter` detecta movimiento/salida, actualiza la posición y solicita repintar celdas; para el flujo habitual delega a la base. `paintCell` llama primero a la base y después dibuja el resaltado si la fecha está dentro del rango y contiene el puntero.

`crearCampoNacimiento` devuelve QDateEdit con fecha inicial, popup, calendario propio, localización mexicana, formato dd/MM/yyyy y máximo hoy. La edad mínima se valida en el backend, no se deduce de ese máximo. Actividad reutiliza el control para sus filtros.

## CamposNombre.h

`nombreCompleto` descarta partes vacías al componer un texto y une las demás con un espacio. Esto ayuda a presentar datos, pero no autoriza apellidos vacíos al guardar.

`agregarApellidos` asigna placeholders y crea dos filas nativas en QFormLayout; así el layout calcula alturas con la fuente/escala actuales.

## SelectorDesplegable.h

- `EstiloSelectores : QProxyStyle` usa Fusion. `styleHint` devuelve cero para SH_ComboBox_Popup, evitando el menú nativo; delega otros casos.
- `FilaSelector : QStyledItemDelegate` redefine `sizeHint` para una altura mínima de 36 y mantiene el resto del tamaño calculado por la base.
- `SelectorDesplegable : QComboBox` crea una QListView con ese delegado, máximo de seis elementos visibles, scroll vertical y ancho horizontal sin barra.
- `showPopup` estima ancho por texto más margen, limita dimensiones al espacio disponible de pantalla y llama a la versión base.

En POO son tres ejemplos de especialización mediante herencia y funciones virtuales.

## Presentacion.h

`usarIconoActualizar` pinta flecha circular en pixmap transparente de 48, configura icono visible de 22, botón de 42 × 42, texto vacío, tooltip/nombre accesible «Actualizar» y desactiva autoDefault. Así el botón muestra un icono sin perder significado accesible.

`EnterConfirma final : QObject` conserva el botón y se instala como filtro en el QLineEdit padre. `eventFilter` captura Return/Enter; si no es repetición automática y el botón está habilitado, hace clic. Consume el evento para evitar otra activación. Los demás eventos siguen su curso. `confirmarConEnter` crea este filtro y su padre gestiona su vida.

El filtro se instala en el campo de folio, no en todo el diálogo. Un Enter dentro de una respuesta multilínea conserva su función de salto.

`escaparTexto` convierte caracteres especiales a entidades HTML y saltos a `<br>`. `documentoVisual` envuelve un cuerpo con fuente, colores, encabezados, tablas y enlaces comunes.

`DocumentoLectura : QTextBrowser` prepara lectura sin marco ni barras internas, ajuste de palabras y política de altura fija. Su `ajustar` calcula el alto real del documento según el ancho del viewport; `resizeEvent` delega y reajusta. El desplazamiento lo aporta la página exterior. Algunas pantallas desactivan enlaces externos explícitamente.

## Componentes documentados en sus módulos

`AvatarCliente`, `botonFoto`, `avatarEditable` y `editarFoto`: [perfil](04-perfil-fotografia.md). `FiltrosClientes`: [clientes](09-gestion-clientes.md). `IconoTema`, `RejillaTemas`: [ayuda](13-ayuda.md). `DialogoGuardado` y `ejecutarAcceso`: [arranque](01-arranque-conexion-compilacion.md).

## controles.qrc y assets

[controles.qrc](../../controles.qrc) incorpora cinco imágenes bajo el prefijo `/controles`: abajo, arriba, izquierda, derecha y aceptado. Las rutas `:/controles/...` se resuelven dentro de los recursos compilados.

Cada `.xpm` es imagen expresada como texto: cabecera con ancho/alto/cantidad de colores/caracteres por píxel, tabla que asocia símbolos a colores y filas de píxeles. `None` significa transparencia; `aceptado.xpm` dibuja la marca de aceptación. Los cuatro restantes dibujan indicadores direccionales usados por QSS.

`assets/acceso.png`, `simulador.png`, `historial.png` y `comparador.png` son ilustraciones. `acerca-de.png` es otro recurso disponible, aunque la pantalla de ayuda actual emplea iconos vectoriales. `FinancionantiMex-logo.png` se usa en PDF. `assets/referencias` conserva imágenes de referencia visual: no son algoritmos ni páginas que deban ejecutarse.
