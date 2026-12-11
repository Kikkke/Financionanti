# 14 · Componentes compartidos y recursos

Estos archivos evitan repetir controles y mantienen la apariencia común. Las funciones de presentación no sustituyen validaciones ni permisos del servicio.

## Apariencia

Los colores, las letras y el apartado «Apariencia» se explican en [19 · Apariencia](19-apariencia.md).

## Tema.h: hojaEstilo

[Tema.h](../../Tema.h) devuelve una cadena QSS global, con los colores escritos por nombre entre llaves. `QStringLiteral` construye el texto de forma adecuada para QString y el literal crudo `R"(...)"` permite escribir varias líneas sin escapar comillas.

| Grupo de reglas | Qué controla |
|---|---|
| QWidget | Fondo, texto, fuente y tamaño general. |
| sidebar, card, topbar | Separación de navegación, tarjetas y barra superior mediante fondos, bordes, redondeo y espaciado. |
| title, brand, brandAccess, brandSidebar, brandSlogan | Jerarquía de títulos y marca. Algunos selectores se conservan aunque no todos se utilicen en cada pantalla. |
| avatarAdmin, passwordHint, sampleNotice | Presentación de identidad/avisos y mensajes de formulario. |
| quickTerm, helpLink, amortizationTable | Plazos rápidos, enlace de interpretación y relleno de celdas del simulador. |
| muted, caption, section, eyebrow, badge, metric, metricAccent | Texto secundario, categorías, encabezados, distintivos y cifras. |
| QLineEdit, QComboBox y spin boxes | Fondo, borde, selección, relleno y foco de entradas. |
| QPushButton y primary | Estados normal, hover, foco, marcado y deshabilitado; la acción principal y el plazo marcado usan el mismo contorno cobre. `#agregarAdmin` redondea el botón alto de Administradores. |
| `QPushButton[rol="principal"]` / `[rol="peligro"]` | Jerarquía por propiedad: principal con contorno cobre (fondo oscuro, borde y texto cobre, sin relleno) y peligro con contorno de advertencia de la misma paleta, cada una con hover, foco y deshabilitado. |
| registroContenido | Relleno compacto de campos, fecha y enlaces solo en el registro. |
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
| rejillaAdaptable, cuerpoTema, iconTile, infoTile, panelCuenta, infoValue | Mi cuenta y fichas: contenedores transparentes, recuadro del icono, fichas de datos y valor destacado. |
| bloqueGuia, bloqueAviso, bloqueEjemplo, acentoGuia, numeroSeccion, etiquetaBloque, terminoGlosario | Secciones de los temas de Acerca de: bloque normal, aviso cálido, ejemplo punteado, barra cobre, número en círculo, etiqueta y nombre de término. |
| barraDialogo, nombreFicha | Barra fija inferior de los diálogos de personas (con el color del mensaje de error) y nombre del encabezado. |
| navTema, fuenteCard, indiceTema | Navegación anterior/siguiente, tarjetas de fuentes e índice lateral «EN ESTE TEMA». |
| `badge[tono]` | Pastillas de estado: `exito` verde, `aviso` ámbar, `peligro` rojo y `acento` con contorno cobre (sin relleno); sin tono, la pastilla neutra. |
| avisoBreve, textoAviso, marcaAviso | Aviso breve de éxito (o de error con tono `peligro`): tarjeta oscura con marca en círculo. |
| `QLabel[vacio="true"]` | Estado vacío: tarjeta con borde punteado. Dentro de un `#card` el fondo queda transparente, porque `QFrame#card QLabel` es más específica. |
| `QTableWidget::item`, `QHeaderView::section` | Mismo relleno horizontal (12 px) en celdas y encabezados, así el título queda sobre su columna; encabezado gris de 12 px en seminegrita. |
| `[focoTeclado="true"]` en botones, barra lateral, acceso y casillas | Borde claro solo cuando el foco llegó con el teclado (ver `FocoTeclado`). Con el ratón, los botones conservan el borde cobre de siempre. |

`#card` selecciona un objectName; `:hover` representa un estado; `::down-arrow` representa un subcontrol. El QSS se parece a CSS, pero lo interpreta Qt Widgets, no un navegador. Los estilos locales de algunos diálogos complementan o prevalecen sobre reglas globales.

## FondoAcceso.h

**`FondoAcceso`:** constructor delega al QWidget. `paintEvent` rellena el color de fondo y llama a `dibujarFondo` ([DibujoFondo.cpp](../../DibujoFondo.cpp)), que pinta el elegido en «Apariencia»: cinta, ondas, puntos… No necesita imágenes. Si las tarjetas llevan sombra, `dibujarSombras` las pinta detrás de cada una.

**`IlustracionAcceso`:** la imagen del inicio de sesión, hecha de **tres capas**, como hojas transparentes encimadas:

1. el círculo, que se dibuja con `drawEllipse`;
2. la ropa y los detalles (`acceso-acento.png`): es una silueta que se pinta del color del tema;
3. la figura (`acceso-figura.png`), que nunca cambia.

`pintarImagen` las une y se repite cada vez que cambia el tema. Para teñir la silueta usa `CompositionMode_SourceIn`, que pinta solo donde ya había algo. `cargar` busca cada archivo junto al ejecutable y después en `ASSETS_DIR`.

**`columnaCentrada(fondo, margen, ancho)`:** crea dentro de un fondo una fila con dos espaciadores y una columna de ancho máximo (`anchoMaximoContenido`, 1320 px por omisión) y devuelve su layout vertical. En monitores amplios el contenido queda centrado en vez de estirarse. La usan las páginas del cliente, Ayuda, el panel administrativo y, con 1100 px, la cuenta deshabilitada.

Su `paintEvent` escala la imagen conservando proporción y considerando densidad de pantalla. Si faltan los archivos, no dibuja nada. `imagen` permanece privada; el repintado es una redefinición virtual.

## MarcaFinancionanti.h

`iconoFinancionanti` genera cuatro resoluciones (32, 64, 128 y 256). Sobre un lienzo lógico de 100 unidades dibuja cuernos, moneda, signo monetario y bolsa con QPainterPath, trazos y rellenos; agrega cada pixmap a un QIcon.

`logoFinancionanti(lado)` produce una etiqueta del tamaño solicitado con ese icono escalado y nombre accesible. `main.cpp` pone el icono a todas las ventanas y los laterales usan la etiqueta. El correo y el PDF llaman a `dibujarEmblema`, la misma función, así que el logo es igual en todas partes.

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

`usarRol(boton, rol)` asigna la propiedad `rol` («principal», «peligro» o «peligroLleno») que estiliza Tema.h y vuelve a pulir el estilo del botón. Se usa una propiedad y no el objectName porque las pruebas localizan los botones por su nombre. `filaAcciones(padre)` crea una fila con un espaciador inicial: los botones quedan a la derecha con su ancho natural.

`RejillaAdaptable : QWidget` coloca widgets en 1, 2 o 3 columnas según su ancho real. Recibe dos cortes (por ejemplo, 560 y 860 px) y una separación. Los cortes crecen con la letra elegida.
- `agregar(w, completo)` guarda el par (widget, ocupa fila completa) y redistribuye.
- `resizeEvent` recalcula las columnas. Solo reacomoda cuando el número de columnas cambia: quita los widgets del `QGridLayout` y los vuelve a colocar.
- Su `objectName` `rejillaAdaptable` la hace transparente en Tema.h; sin él heredaría el fondo negro de la regla global `QWidget`.
- La usan las fichas y paneles de Mi cuenta, el glosario y las fuentes.

Para que todo quepa en cualquier ventana hay tres piezas más:
- **`FilaAdaptable(corte)`:** una fila que se vuelve columna cuando mide menos que el corte. Los elementos se agregan a su atributo `caja`.
- **`columnaDesplazable(padre)`:** pone una barra de desplazamiento si el contenido no cabe. La usan los formularios de acceso.
- **`ajustarVentana(ventana, ancho, alto)`:** da tamaño a una ventana sin pasarse de la pantalla.

`Espacio` reúne la escala de separaciones (4, 8, 12, 16, 24 y 32 px) para que las piezas nuevas no inventen medidas. `tonoParaEstado(texto)` lee la primera palabra de una pastilla y devuelve su tono: ACTIVO, ACTIVA y APROBADA son `exito`; INACTIVO, INACTIVA y PENDIENTE, `aviso`; DESHABILITADA, DESHABILITADO y RECHAZADA, `peligro`; TU SESIÓN también es `exito` (verde, como una cuenta activa). `tonoDistintivo` aplica ese tono a una etiqueta ya visible y la vuelve a pulir. Los ayudantes `texto`/`etiqueta`/`textoPersona` ya lo asignan al crear cualquier `badge`.

`escaparTexto` convierte caracteres especiales a entidades HTML y saltos a `<br>`. `documentoVisual` envuelve un cuerpo con fuente, colores, encabezados, tablas y enlaces comunes.

`DocumentoLectura : QTextBrowser` prepara lectura sin marco ni barras internas, ajuste de palabras y política de altura fija. Su `ajustar` calcula el alto real del documento según el ancho del viewport; `resizeEvent` delega y reajusta. El desplazamiento lo aporta la página exterior. Algunas pantallas desactivan enlaces externos explícitamente.

## Componentes documentados en sus módulos

`AvatarCliente`, `botonFoto`, `avatarEditable` y `editarFoto`: [perfil](04-perfil-fotografia.md). Barras laterales y encabezados de cada panel: [navegación](03-navegacion-paneles.md). `AlturaLista`: [apelaciones](11-apelaciones.md). `FiltrosClientes`: [clientes](09-gestion-clientes.md). `IconoTema`, `marcoIcono`, `RejillaTemas`, `CuerpoTema`: [ayuda](13-ayuda.md). Página Mi cuenta: [perfil](04-perfil-fotografia.md). `DialogoGuardado` y `ejecutarAcceso`: [arranque](01-arranque-conexion-compilacion.md).

## controles.qrc y assets

[controles.qrc](../../controles.qrc) incorpora diez imágenes bajo el prefijo `/controles`: abajo, arriba, izquierda, derecha y aceptado, cada una en versión para temas claros y oscuros. Las rutas `:/controles/...` se resuelven dentro de los recursos compilados.

Cada `.xpm` es imagen expresada como texto: cabecera con ancho/alto/cantidad de colores/caracteres por píxel, tabla que asocia símbolos a colores y filas de píxeles. `None` significa transparencia; `aceptado.xpm` y `aceptado-claro.xpm` dibujan la marca de aceptación. Los demás dibujan indicadores direccionales usados por QSS.

`assets/acceso-figura.png` y `acceso-acento.png` son las dos capas de la ilustración del acceso; `acceso.png` es la original, que se conserva. `simulador.png`, `historial.png` y `comparador.png` encabezaban las páginas del cliente hasta la Fase 2; hoy esas páginas usan iconos vectoriales en recuadro y los archivos solo se conservan. `acerca-de.png` es otro recurso disponible, aunque la pantalla de ayuda actual emplea iconos vectoriales. `FinancionantiMex-logo.png` es una copia del logo en imagen; hoy el logo se dibuja con código. `assets/referencias` conserva imágenes de referencia visual: no son algoritmos ni páginas que deban ejecutarse.

## FichaPersona.h: fichas y editores de personas

Funciones libres (y una clase pequeña) que comparten los cinco diálogos de personas y Mi cuenta. Así todos se ven igual y el código no se repite en cada módulo.

| Pieza | Qué hace |
|---|---|
| `textoPersona`, `fechaLarga` | Etiqueta de texto plano con nombre de estilo; fecha es-MX en formato largo («1 de enero de 2000»). |
| `armarDialogoPersona` | Pone título y tamaño (sin superar la pantalla), un contenido desplazable sobre `FondoAcceso` y una barra fija `barraDialogo`. Devuelve un `DialogoPersona` con `contenido`, `pie` y `acciones`. La fila de acciones empieza con un estiramiento, así los botones quedan a la derecha; `insertWidget(0, …)` coloca uno a la izquierda. |
| `MensajeDialogo`, `mensajeDialogo` | `QLabel` que redefine `sizeHint`, `minimumSizeHint` y `heightForWidth` para medir cero cuando no tiene texto (polimorfismo con métodos virtuales). `mensajeDialogo` la crea con el `objectName` que piden las pruebas y la inserta en el pie, encima de los botones. |
| `avatarPersona`, `encabezadoPersona` | Avatar con la foto guardada o, si se pasan nombre y apellido, con sus iniciales; fila con avatar, distintivo (con su tono), nombre (`nombreFicha`) y un detalle. |
| `tituloSeccion`, `rejillaDatos`, `agregarDato` | Título con descripción opcional; una `RejillaAdaptable` (dos columnas desde 520 px); una ficha `infoTile` con icono, etiqueta y valor seleccionable. |
| `crearSeccion`, `formularioSeccion` | Tarjeta `panelCuenta` con icono, título y descripción; la variante de formulario añade un `QFormLayout` de filas nativas y puede devolver la caja interior para notas. |
| `avisoPersona` | Bloque `bloqueAviso` con barra cobre y etiqueta, usado para «CUENTA DESHABILITADA». |

| `barraDialogo` | Crea la barra inferior fija (pie para el error y fila de acciones); la usan `armarDialogoPersona` y `armarConfirmacion`. |
| `UnidadCampo`, `agregarUnidad` | Etiquetas hijas de un `QLineEdit` («$», «MXN», «% anual», «meses») que se reubican al cambiar su tamaño; `setTextMargins` evita que el texto las pise. |
| `campoConEtiqueta` | Etiqueta encima del campo con `setBuddy`, para el atajo de teclado y los lectores de pantalla. |

## DialogoConfirmacion.h: confirmaciones con folio

Todas las confirmaciones administrativas comparten una misma forma:

| Pieza | Qué hace |
|---|---|
| `Confirmacion`, `FilasResumen` | Datos de la confirmación: título, explicación, filas etiqueta/valor, icono y rol del botón (`principal` o `peligroLleno`). |
| `armarConfirmacion` | Diálogo compacto, que solo se desplaza si no cabe en la pantalla: icono en recuadro, título (`nombreFicha`), explicación y la barra fija. |
| `resumenConfirmacion` | Tarjeta `panelCuenta` con etiqueta a la izquierda y valor (`valorResumen`) a la derecha. |
| `campoFolio` | Campo de folio de 13 con ojito, etiqueta y la nota «no se guarda»; recibe el foco al abrir. |
| `botonesConfirmacion` | Cancelar y el botón de confirmar con su rol y nombres para las pruebas. |
| `ajustarConfirmacion` | Fija el ancho y calcula el alto con `totalHeightForWidth`, sin huecos. |

[IconosVisuales.h](../../IconosVisuales.h) contiene `IconoTema` y `marcoIcono` (detalle en [13](13-ayuda.md)); se añadieron los iconos 16 (alerta), 17 (papelera), 18 (lápiz) y 19 (lupa, para búsquedas sin resultados).

## ComponentesVisuales.h: avisos breves, estados vacíos y tablas

Piezas de la Fase 1 que usan varias pantallas. Tienen nombres de objeto propios para no alterar los estilos ni las pruebas existentes.

| Pieza | Qué hace |
|---|---|
| `AvisoBreve`, `avisoBreve(origen, texto, tono)` | Aviso que aparece abajo al centro de la ventana, entra con un fundido de 180 ms, dura unos 3 s y sale con otro fundido. No bloquea clics (`WA_TransparentForMouseEvents`) ni roba el foco. Un filtro de eventos lo recoloca si la ventana cambia de tamaño. `avisoBreve` borra el aviso anterior antes de crear el nuevo. |
| `MensajeVacio` | Hereda de `QLabel`, así las pruebas lo siguen encontrando por su nombre y leyendo su texto. Dibuja una tarjeta punteada con un icono arriba (`marcoIcono`). `setMensaje(titulo, detalle)` escribe un título claro y una explicación gris; `accion(texto)` añade un botón principal abajo y `mostrarAccion` lo muestra u oculta. Los márgenes internos reservan el espacio del icono y del botón. |
| `FocoTeclado`, `activarFocoTeclado(app)` | Filtro de eventos instalado una vez en `main.cpp`. Cuando un botón o casilla recibe el foco por Tab, Mayús+Tab o un atajo, le pone la propiedad `focoTeclado` y vuelve a pulir su estilo; al perder el foco, o si llegó por un clic, la quita. Es el equivalente de `:focus-visible` en la web, que QSS no tiene. |
| `pulirTabla(tabla, derecha, centro)` | Quita la rejilla, alterna filas y alinea cada encabezado como sus datos: columnas de importes a la derecha, las indicadas al centro y el resto a la izquierda. |
| `altoTabla(tabla, renglon, encabezado)` | Alto de los renglones y del encabezado; crece con la letra elegida. |

`AvatarCliente::setIniciales` (en [AvatarUsuario.h](../../AvatarUsuario.h)) completa el conjunto: sin foto, el avatar muestra las iniciales sobre uno de seis tonos cálidos elegido a partir de las letras del nombre, así la misma persona conserva su color en todas las pantallas.

## EstructuraPanel.h: barra lateral, encabezado, listas y paginación (Fase 2)

Piezas que ordenan la estructura de los dos paneles. Son funciones libres y dos clases pequeñas; los textos de los botones no cambian porque las pruebas los buscan por él.

| Pieza | Qué hace |
|---|---|
| `iconoNavegacion(tipo)` | Crea un `QIcon` con el mismo dibujo vectorial de `dibujarIcono` en dos estados: gris (apartado inactivo, `QIcon::Off`) y cobre (activo, `QIcon::On`). Se pinta a 3× para que siga nítido con la escala de Windows. |
| `botonNavegacion(layout, texto, icono, marcable)` | Botón de la barra lateral con icono de 20 px; `marcable` lo vuelve seleccionable para el `QButtonGroup`. |
| `marcaLateral(menu, logo)` | Logotipo, «FinancionantiMex» y el eslogan pequeño debajo (`esloganLateral`). |
| `BloqueUsuario`, `bloqueUsuario(menu, rol)` | Bloque al pie de la barra lateral: avatar de 40 px, saludo (`usuarioLateral`, «Bienvenido, …»), rol («Cliente» o «Administrador») y «Cerrar sesión» con icono. Devuelve los tres punteros que el panel necesita actualizar o conectar. |
| `encabezadoPagina(layout, categoria, titulo, descripcion, icono)` | El encabezado único de las nueve páginas: categoría, título, descripción e icono en recuadro (`marcoIcono`). Devuelve la fila del título, donde la acción principal (hoy solo «+ Agregar administrador») queda a la derecha. Desde la Entrega A omite la categoría si repite el título (`categoriaRepetida`, que compara sin acentos ni mayúsculas). |
| `TextoRecortado` | `QLabel` de una línea que termina en «…» si no cabe (`elidedText`); el texto completo queda en la descripción emergente. Redefine `minimumSizeHint` para poder encogerse (polimorfismo con métodos virtuales). |
| `ColumnaLista`, `ListaFilas` | Lista en filas con encabezado, como una tabla, pero cada celda es un widget (avatar, pastilla, botones). Cada columna tiene título, ancho fijo (o 0 para ocupar el espacio libre), alineación y la marca `secundaria`: esas celdas se ocultan cuando la lista mide menos que su corte (820 px). `limpiar()` saca las filas del árbol al instante y las destruye después con `deleteLater`. `mostrarCarga()` llena la lista con seis filas «fantasma» (Entrega A). `ponerEncabezado(columna, control)` cambia el título de una columna por un control que ordena o filtra (Clientes); `angosta()` y `alCambiarAncho` informan si las columnas secundarias están ocultas. Si a la primera columna le quedan menos de 200 px, cada fila pasa a dos renglones. |
| `MenuLateral` | Contiene el menú. Lo deja solo con iconos si así se eligió o si la ventana es angosta, y lo desplaza si es baja. |
| `celdaPersona`, `celdaTextos` | Celdas de uso común: avatar pequeño con nombre y correo; o un dato principal con su detalle en gris (alineables a la derecha para importes). |
| `filasPorPagina`, `textoContador` | 25 registros por página. El contador dice «Mostrando 3 de 10 clientes» si todo cabe; si no, «Mostrando 26–50 de 80 clientes» y, con filtros, cuántos hay en total. |
| `Paginacion`, `paginacion`, `actualizarPaginacion` | Pie con «Página N de M», «← Anterior» y «Siguiente →» (nombres `anteriorClientes`, `siguienteAdmins`, etc.). Se oculta si todo cabe en una página; `actualizarPaginacion` ajusta la página a un valor válido y devuelve el primer índice. |
| `desplazarHasta(widget)` | Al cambiar de página, sube el área desplazable hasta el contador para empezar a leer desde la primera fila. |

[IconosVisuales.h](../../IconosVisuales.h) separa el dibujo en `dibujarIcono(painter, tipo, color, grosor)`, que usan `IconoTema` (recuadros de 40 px) y los iconos de la barra lateral. Se añadieron los iconos 20 (clientes: dos personas), 21 (apelaciones: globo de diálogo), 22 (actividad: registro), 23 (cerrar sesión: puerta y flecha) y 24 (balanza, para el comparador). Con esto desapareció `IconoAdministracion`: los encabezados del panel administrativo usan el mismo `marcoIcono` que los del cliente.

[FichaPersona.h](../../FichaPersona.h) añade `datosCompactos(layout, icono, titulo)` y `agregarPar(rejilla, titulo, valor, completo)`: una sola tarjeta con pares «etiqueta pequeña / valor» en dos columnas (una en diálogos angostos). La usa la ficha del cliente.

## Animaciones.h y piezas nuevas de la Entrega A

[Animaciones.h](../../Animaciones.h) y [Animaciones.cpp](../../Animaciones.cpp) reúnen las animaciones. Todas son solo visuales: el dato cambia al instante (las pruebas lo leen enseguida) y la animación lo acompaña. Usan `QVariantAnimation` (un número que va de 0 a 1 en cierto tiempo) o `QPropertyAnimation` (anima una propiedad de Qt, como `geometry`), y se borran solas al terminar (`DeleteWhenStopped`).

| Pieza | Qué hace |
|---|---|
| `animacionesActivas()` | Decide una sola vez si se anima. Falso si Windows tiene apagados los «Efectos de animación» (`SystemParametersInfoW` con `SPI_GETCLIENTAREAANIMATION`), si corre un ejecutable de pruebas (nombre que empieza con «Pruebas») o si `FINANCIONANTI_ANIMACIONES=0`; con `=1` se fuerza. |
| `activarAnimaciones(app)` | Se llama una vez en `main.cpp`. Instala un filtro de eventos en la aplicación: cada `QDialog` que se muestra aparece con un fundido de 160 ms (`windowOpacity`). |
| `entradaSuave(widget, desplazamiento, duracion)` | Fundido de 0 a 1 con un `QGraphicsOpacityEffect` y una leve subida. Al terminar quita el efecto, porque dejarlo puesto haría más lento el dibujo. La usan los cambios de página y la tabla del simulador. |
| `sacudir(widget)` | Mueve el campo a los lados durante 320 ms con una onda que se apaga (`8·(1−t)·sen(6πt)`) y lo devuelve a su sitio. Señala un folio o una contraseña incorrectos. |
| `ocupableAlPulsar(boton)` | Tras el clic revisa (con `QTimer::singleShot(0, …)`) si la operación deshabilitó el botón o su diálogo; si es así, crea un `GiroOcupado`: un círculo de 16 px que gira dentro del botón. Se retira solo cuando el botón vuelve a habilitarse (evento `EnabledChange`). |
| `marcarOcupado(boton, bool)` | Lo mismo, a mano: para el inicio de sesión (que también se envía con Enter) y «Guardar simulación» (que sigue deshabilitado al terminar). |
| `CifraAnimada` | `QLabel` cuyo `text()` es siempre el valor final; `animar()` cuenta desde 0 en 420 ms y solo el dibujo (`paintEvent` redefinido) muestra los valores intermedios con el mismo formato (comas y decimales). |

En [EstructuraPanel.h](../../EstructuraPanel.h):
- `IndicadorNavegacion`: la franja cobre de 3 px del apartado activo. Es un widget hijo de la barra lateral que vigila los botones del grupo con un filtro de eventos (`eventFilter`) y, al cambiar el apartado, se desliza en 220 ms con `QPropertyAnimation` sobre `geometry`. Sustituye al borde izquierdo que antes pintaba la hoja de estilo (QSS no tiene transiciones).
- `BarraFantasma`: bloque gris redondeado (o círculo) de las filas de carga. `ListaFilas` anima un solo brillo para todas: cada barra pinta la franja clara calculada en coordenadas de la lista, así el brillo cruza las filas como una sola onda.

En [SelectorDesplegable.h](../../SelectorDesplegable.h), `setPrefijo("Estado")` hace que el selector se dibuje como «Estado: Todos» sin cambiar `currentText()` (las pruebas siguen leyendo «Todos»). Redefine `paintEvent`, `sizeHint` y `minimumSizeHint` para dejar espacio al prefijo.

[Tema.h](../../Tema.h) suma: texto secundario de 13 px en `#b8adaa` (`caption` y `detalleFila`), `QPushButton[ocupado="true"]` con relleno izquierdo de 38 px para el círculo, y fondo transparente para los widgets dibujados a mano (`barraFantasma`, `indicadorNavegacion`, `giroOcupado`).

## Entrega B: más animaciones y CampoMonto.h

En [Animaciones.h](../../Animaciones.h):

| Pieza | Qué hace |
|---|---|
| `entradaLateral(widget, dx)` | Como `entradaSuave`, pero de lado. Ambas usan la misma función interna `entrada`. |
| `salidaSuave(fila, despues)` | La fila se desvanece y su altura máxima baja a 0 (`setMaximumHeight`); al terminar llama a `despues` (recargar o cerrar el diálogo). Sin animaciones, `despues` se llama en el acto. |
| `colapsarFilaTabla(tabla, fila, despues)` | Lo mismo en un `QTableWidget`: baja `rowHeight` a 0 y oculta los botones de la fila. |
| `resaltar(widget)`, `resaltarFilaTabla(tabla, fila)` | Crean un `Velo`: widget hijo, transparente al ratón, que dibuja un rectángulo cobre y se apaga en 2 s (`setKeyValueAt` lo mantiene encendido el primer 30 %). |
| `girarIconoAlPulsar(boton)` | Crea un `GiroIcono` al pulsar: redibuja el icono girado en cada cuadro (`QPainter::rotate`) y, al cerrar cada vuelta, sigue si el botón está deshabilitado o restaura el icono original. `usarIconoActualizar` (en [Presentacion.h](../../Presentacion.h)) lo aplica a todos los «Actualizar». |
| `desplazarSuave(barra, valor)` | `QPropertyAnimation` sobre la propiedad `value` de la barra (260 ms). `desplazarHasta` y el índice de Acerca de lo usan. |

`AvisoBreve` ([ComponentesVisuales.h](../../ComponentesVisuales.h)) suma una subida de 14 px: `colocar()` aplica el `desfase` que anima un `QVariantAnimation`. `filaDeLista(widget)` ([EstructuraPanel.h](../../EstructuraPanel.h)) sube por los padres hasta la fila `filaLista` que lo contiene.

[CampoMonto.h](../../CampoMonto.h) — monto con comas automáticas:
- `ValidadorMonto` hereda de `QValidator` y redefine `validate(texto, cursor)`. En lugar de solo aceptar o rechazar, **reescribe** el texto: conserva cifras y un punto, descarta lo demás (comas, «$», espacios, letras), quita ceros a la izquierda, limita a 8 cifras enteras y 2 decimales, vuelve a poner las comas cada tres cifras y deja el cursor detrás de la misma cifra. Devuelve `Invalid` solo cuando sobraría una cifra entera (la tecla no se escribe).
- Su `eventFilter` atiende Retroceso y Suprimir: si el cursor está junto a una coma, la salta para borrar la cifra vecina.
- `formatoMonto(campo)` instala el validador y el filtro, y reaplica el texto inicial para mostrarlo con comas. `montoSinComas(campo)` devuelve el número limpio que espera `MotorPrestamo`.

## Opcionales 16–18

| Pieza | Qué hace |
|---|---|
| `fundidoAlCambiar(zona, cambio, duracion)` | Captura la zona con `grab()`, ejecuta `cambio` y deja encima una capa `capaFundido` (un `QLabel` con la captura) que se desvanece de 1 a 0. Se usa al cerrar sesión. |
| `CifraAnimada::animar` | Ahora formatea los valores intermedios como el valor final: con comas solo si este las trae. Se usa también en las métricas de Actividad. |
| `AvatarCliente::cambiarFoto` | Fundido cruzado de 300 ms entre la foto anterior y la nueva ([04-perfil-fotografia](04-perfil-fotografia.md)). |

## Fase 3: DocumentoLectura con altura máxima

`DocumentoLectura::limitarAltura(maximo)` (en [Presentacion.h](../../Presentacion.h)) guarda un límite: `ajustar` usa la altura natural del documento o el límite, la que sea menor, y la barra vertical aparece solo cuando hay límite. Con `0` vuelve al comportamiento anterior (crece sin límite y sin barra). Lo usan los mensajes de Apelaciones.
