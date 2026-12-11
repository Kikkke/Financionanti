# 19 · Apariencia: temas, letras y diseño

Cada persona puede elegir cómo se ve la aplicación desde el apartado «Apariencia», que está en el menú de clientes y administradores. También se abre con el botón de la paleta, en el inicio de sesión.

## Cómo funciona, en cuatro pasos

1. La persona elige un tema, una letra u otra opción. Solo cambia la **vista previa**.
2. Al pulsar «Aplicar cambios», la pantalla llama a `Apariencia::actual().usar(...)`.
3. `usar` calcula los colores y emite la señal `cambiada`. La hoja de estilo y los iconos, que estaban escuchando esa señal, se vuelven a preparar.
4. `guardar` escribe lo elegido en un archivo. La próxima vez, `main.cpp` lo lee con `cargar` antes de mostrar el inicio de sesión.

## Archivos

| Archivo | Para qué sirve |
|---|---|
| [Apariencia.h](../../Apariencia.h) y [Apariencia.cpp](../../Apariencia.cpp) | Los temas, las letras y las preferencias. Es el único lugar con colores. |
| [Tema.h](../../Tema.h) | Los estilos, que piden cada color por su nombre. |
| [PantallaApariencia.h](../../PantallaApariencia.h) y [.cpp](../../PantallaApariencia.cpp) | El apartado donde se elige. |
| [VistaPrevia.h](../../VistaPrevia.h) | La pantalla en miniatura. |
| [SelectorIconos.h](../../SelectorIconos.h) y [.cpp](../../SelectorIconos.cpp) | Un grupo de botones con icono, del que se elige uno. |
| [IconosApariencia.h](../../IconosApariencia.h) | El dibujo de cada icono. |
| [DibujoFondo.h](../../DibujoFondo.h) y [.cpp](../../DibujoFondo.cpp) | Los ocho fondos y la sombra de las tarjetas. |

## Las tres estructuras

- **`Tema`:** nombre, si es claro y ocho colores (fondo, tarjeta, campo, borde, acento, título, tenue y cinta).
- **`Letra`:** la del texto, la de los títulos, un ajuste de tamaño (Garamond es más pequeña que Arial, por eso se amplía), si tiene grosor delgado y si sirve para las cantidades (la coma de Bauhaus parece un punto, así que ahí se usa la letra del texto).
- **`Preferencias`:** lo que se eligió. Sus valores iniciales son el diseño original, así que «Restaurar original» es simplemente `Preferencias()`. Sobrecarga `operator==` para saber si hay cambios sin aplicar.

## La clase Apariencia

| Método | Qué hace |
|---|---|
| `actual()` | Devuelve la apariencia de toda la aplicación. Es `static`: se llama sin crear un objeto. |
| `temas()` y `letras()` | Las listas disponibles. `letras` quita las que no estén instaladas (algunas vienen con Office). |
| `usar(preferencias)` | Aplica lo elegido. Si algo no existe, vuelve al original; si la letra no tiene grosor delgado, usa el normal. |
| `cargar()` y `guardar()` | Leen y escriben el archivo. |
| `color("acento")` | Un color por su nombre. |
| `fuente(puntos)` | La letra elegida, con un tamaño fijo, para el PDF. |
| `medida(px)` | Aumenta una medida según la letra elegida: 100 px pueden ser 135 con letra muy grande. Con el diseño original no cambia. |
| `aplicar(texto)` | Prepara un estilo o un HTML: cambia `{acento}` por su color, `{letra}` por la letra y ajusta los tamaños, grosores y esquinas. |

**Colores que se calculan.** Un tema solo tiene ocho colores; los demás se obtienen **mezclándolos**. Por ejemplo, el fondo de un botón activo es la tarjeta con 8 % de acento. Por eso, agregar un tema es escribir una línea. Verde, ámbar y rojo no cambian: significan lo mismo en todos los temas.

**Esquinas.** En `Tema.h`, `{r8}` es una esquina de 8 píxeles y `{p11}` la de una pastilla. Rectas las vuelve 0 y redondas multiplica las primeras por 1.6. Los círculos se escriben con un número normal y no cambian.

**Funciones de apoyo.** `colorTema("acento")` da el color para dibujar con `QPainter`. `alCambiarApariencia(dueño, acción)` ejecuta una acción ahora y cada vez que cambie la apariencia.

## Estilos de tarjetas y botones

También son colores. Por ejemplo, un botón relleno usa el acento de fondo y uno de contorno solo lo usa en el borde. `calcularColores` tiene una tabla con una fila por estilo; elige la fila y la hoja de estilo pide `{principalFondo}`, `{principalTexto}` y `{principalBorde}` sin saber cuál es.

Las sombras sí se dibujan: `FondoAcceso` busca las tarjetas de su pantalla y pinta detrás de cada una varias capas casi transparentes, cada vez más grandes. Juntas parecen un borde difuminado.

## Los fondos

`dibujarFondo` tiene un `switch` con una función por fondo: `ondas`, `puntos`, `cuadricula`… Todas reciben un `Lienzo`, una estructura con el `QPainter`, el tamaño y los colores del tema. `FondoAcceso` la llama desde su `paintEvent`, por eso el fondo cambia en todas las pantallas.

## El logo, la imagen, el correo y el PDF

También siguen el tema, y ninguno tiene colores propios:

| Qué | Cómo toma el color |
|---|---|
| Logo e icono | `dibujarEmblema` lo dibuja con `QPainter` y `colorTema("acento")`. |
| Imagen del inicio de sesión | Son tres capas; se tiñe solo la de la ropa (ver [14](14-componentes-visuales.md)). |
| Correo | La plantilla HTML tiene marcas como `{acento}`, que se cambian por el color. |
| PDF | Hoja blanca, con el color `impreso` y la letra de `fuente` (ver [07](07-amortizacion-pdf.md)). |

**Dos ajustes automáticos.** Un acento casi blanco no se vería en la hoja, así que `impreso` lo oscurece. Uno casi negro taparía las líneas del dibujo, así que `ropa` lo aclara. Los dos se calculan en `calcularColores` con `qGray`, que dice qué tan claro es un color.

**El candado.** El correo y el PDF se preparan en **otro hilo**, para que la ventana no se congele. Si ese hilo leyera un color justo cuando la pantalla los está cambiando, podría fallar. Por eso hay un `QMutex`: solo un hilo usa los colores a la vez; el otro espera. `QMutexLocker` lo cierra al crearse y lo abre al destruirse.

## Dónde se guarda

En un archivo de la computadora, no en MySQL: `AppData/Roaming/FinancionantiMex/apariencia.ini`. `QSettings`, de Qt, lo lee y lo escribe. El diseño es el mismo para todas las cuentas que entren desde esa computadora.

## PantallaApariencia

- **Hereda de `FondoAcceso`**, así obtiene el fondo sin repetir código.
- **Tres pestañas** (Temas, Letra y Diseño): cada botón muestra su tarjeta y oculta las demás.
- **`elegidas`** guarda lo seleccionado que todavía no se aplica.
- **`mostrar`** marca los botones, actualiza la vista previa y activa «Aplicar cambios» solo si hay cambios.
- **`MuestraTema`** hereda de `QPushButton` y redefine `paintEvent` para dibujar la miniatura de cada tema.
- **`agregar`** es una función lambda que crea cada grupo de iconos. Recibe qué hacer al elegir, por ejemplo `elegidas.fondo = i`.
- **`abrirApariencia`** muestra la misma pantalla en un diálogo, para el inicio de sesión.

## SelectorIconos

- **`BotonIcono`** hereda de `QPushButton`: aprovecha su fondo y su borde, y en `paintEvent` dibuja el icono y el nombre.
- **`DibujoIcono`** es una función guardada en una variable (`std::function`). Así un mismo botón sirve para cualquier icono.
- **`QButtonGroup`** hace que solo uno quede marcado.
- **`distribuir`** calcula cuántos botones caben por fila y los reparte parejo: ocho quedan de cuatro en cuatro.

## El botón del inicio de sesión

En [VentanaAcceso.cpp](../../VentanaAcceso.cpp), la tarjeta usa un `QGridLayout` y pone los formularios y el botón **en la misma celda**; el botón, alineado a la esquina. Por eso aparece en los cuatro formularios sin quitarles espacio.

## VistaPrevia

Tiene **su propio objeto** `Apariencia`, llamado `muestra`. Cada objeto guarda su estado por separado: cambiar `muestra` no altera la aplicación. Es un buen ejemplo de dos objetos de la misma clase.

Hereda de `QScrollArea`: si el diseño elegido no cabe, aparece una barra para desplazarse y los textos no se aplastan.

El botón «Ver animaciones» muestra ahí mismo la diferencia entre las dos opciones: primero las completas y después las reducidas. Al elegir una opción, solo se muestra esa.

- **`mostrarAnimaciones`** inicia el ejemplo. `animacion` (`QVariantAnimation`) cambia un número poco a poco: de 0 a 1 son las completas y de 1 a 2, las reducidas.
- **`avanzar`** usa ese número. Completas: la tarjeta sube, aparece poco a poco y la cantidad cuenta desde cero. Reducidas: aparece de golpe.
- **`terminar`** deja la miniatura como estaba, también si se elige otra cosa a medio ejemplo.

Va más lento que en la aplicación para notar la diferencia.

## Menú solo con iconos

`MenuLateral`, en [EstructuraPanel.h](../../EstructuraPanel.h), esconde los textos y reduce el ancho. El nombre del apartado aparece al pasar el puntero y se conserva para los lectores de pantalla. También lo hace solo, si la ventana es angosta.

## Cómo se adapta todo

Una letra grande ocupa más espacio, así que hay dos soluciones:

1. **Crecer.** Las medidas fijas se escriben como `medida(100)` en lugar de `100`. La función compara cuánto ocupa el mismo texto con la letra elegida y con la original, y aumenta la medida en esa proporción. Nunca la reduce.
2. **Acomodarse.** Cuando cambia el ancho, Qt llama a `resizeEvent`. Ahí una fila se vuelve columna (`FilaAdaptable`), una rejilla reduce sus columnas (`RejillaAdaptable`) o el menú queda con iconos (`MenuLateral`).

Si aun así no cabe, aparece una barra de desplazamiento.

## Preguntas posibles

- **¿Por qué no se guarda en MySQL?** Porque es un gusto de cada computadora, no un dato del préstamo. Además se necesita antes de iniciar sesión.
- **¿Cómo cambian todas las pantallas a la vez?** Con una señal de Qt: quien depende de la apariencia se conecta a `cambiada`.
- **¿Qué pasa en una pantalla chica?** La ventana se reduce hasta 760 × 520 y el contenido se acomoda.
- **¿Cómo se sabe que los temas se leen bien?** Una prueba calcula el contraste de los textos en los 35 temas, con los tres estilos de botón, y exige al menos 4.5.
- **¿Por qué el PDF no usa el fondo oscuro?** Porque es para imprimir o leer: la hoja blanca gasta menos tinta y se lee mejor.
- **¿Por qué iconos y no listas?** Porque se ve qué hace cada opción antes de elegirla y basta un clic.
