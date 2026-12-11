# 13 · Acerca de, guía y glosario

Fuentes: [ContenidoAyuda.h](../../ContenidoAyuda.h), [PantallaAyuda.h](../../PantallaAyuda.h). Usa `DocumentoLectura` y el fondo común.

## ContenidoAyuda.h

Separa textos educativos de la lógica matemática. Son funciones que devuelven listas de pares título/contenido; abrirlas no consulta MySQL ni calcula una simulación.

**`guiaPrestamos()`** devuelve seis entradas:

1. Finalidad, funciones disponibles y límites del modelo.
2. Recorrido de acceso, registro, cálculo, guardado, historial, comparación, apariencia, ayuda y cierre.
3. Diferencia entre tasa e interés y conversión de tasa nominal anual a mensual.
4. Ejemplo de préstamo, tres pagos y caso sin interés.
5. Efecto de modificar monto, tasa y plazo; advertencia de que menor pago no implica menor costo.
6. Interpretación de columnas, relaciones entre importes y fórmula del sistema francés.

Las cadenas adyacentes se concatenan en C++; `\n\n` separa párrafos que la presentación después reconoce. Los ejemplos son contenido escrito, no llamadas al motor. Sus aclaraciones de redondeo deben leerse junto con los resultados del simulador.

**`glosarioPrestamos()`** devuelve 32 pares. Incluye préstamo y crédito; acreedor y deudor; capital y saldo; plazo y periodicidad; tasas nominal, efectiva, fija y variable; interés simple y capitalización; cuota, capital y amortización; costos, CAT y otros conceptos de interpretación. Cada par tiene el mismo papel: término como encabezado y definición como lectura. No crea 32 clases ni reglas de cálculo.

## IconoTema

Desde el 03/12/2026 vive en [IconosVisuales.h](../../IconosVisuales.h), junto con `marcoIcono`, porque también lo usan Mi cuenta y las fichas de personas. `PantallaAyuda.h` lo incluye.

Hereda QWidget. Su constructor almacena `tipo`, prepara tamaño y deja pasar eventos del ratón hacia la tarjeta. El único atributo propio es ese tipo.

`paintEvent` escala un lienzo de 40 unidades y llama a la función libre `dibujarIcono(painter, tipo, color, grosor)`, que elige la figura. Desde la Fase 2 el dibujo está separado del widget para reutilizarlo en los iconos de la barra lateral (`iconoNavegacion`, en gris y en cobre, ver [14](14-componentes-visuales.md)):

| Caso | Dibujo y uso |
|---|---|
| 0 | Círculo e «i» de información. |
| 1 | Ventana y flecha del recorrido del software. |
| 2 | Porcentaje para tasa. |
| 3 | Calculadora para el ejemplo. |
| 4 | Gráfica para variación de condiciones. |
| 5 | Tabla para amortización. |
| 6 | Libro para glosario. |
| 8 | Billete para monto en el formulario. |
| 9 | Calendario para plazo y para la fecha de nacimiento de Mi cuenta. |
| 10 | Sobre de correo (Mi cuenta). |
| 11 | Persona para Nombre(s) (Mi cuenta). |
| 12 | Escudo con marca para seguridad (Mi cuenta). |
| 13 | Reloj para el resumen de actividad (Mi cuenta). |
| 14 | Credencial para los apellidos (Mi cuenta y fichas). |
| 15 | Candado para el folio reservado (ficha de administrador). |
| 16–19 | Alerta, papelera, lápiz y lupa (confirmaciones y estados vacíos, ver [14](14-componentes-visuales.md)). |
| 20 | Dos personas: Clientes (barra lateral y encabezado). |
| 21 | Globo de diálogo: Apelaciones. |
| 22 | Registro con renglones: Actividad. |
| 23 | Puerta y flecha: Cerrar sesión. |
| 24 | Balanza: Comparador. |
| Otro, incluido 7 | Eslabones para fuentes y enlaces. |

Usa líneas, elipses, rectángulos y polígonos; el switch cambia el dibujo, no el resultado financiero. Como el lienzo se escala, el mismo icono sirve a 28 px dentro de una ficha o a 40 px en un encabezado.

**`marcoIcono(tipo, lado, icono)`** es una función libre que envuelve un `IconoTema` en un `QFrame` con nombre `iconTile`: un recuadro oscuro con borde cobre y esquinas redondeadas. Por omisión mide 46 px con un icono de 28 px; el encabezado de cada tema usa 64/40. La usan las fichas de Mi cuenta, el encabezado de los temas y las tarjetas de fuentes.

## RejillaTemas

El constructor crea QGridLayout sin imponer un mínimo de ancho excesivo. `agregar` conserva el botón y lo distribuye. `distribuir` coloca tres columnas a partir de 870 de ancho, dos desde 506 y una por debajo, y ajusta los estiramientos. `resizeEvent` llama a la base y redistribuye. `minimumSizeHint` conserva la altura mínima de la rejilla con ancho sugerido cero.

## PantallaAyuda: constructor completo

Crea un QStackedWidget. La lambda `nuevaPagina` construye fondo, columna centrada (`columnaCentrada`) y scroll, los añade al stack y devuelve dónde colocar contenido.

La página cero es el índice. Su encabezado usa el mismo `encabezadoPagina` que el resto de las páginas (Fase 2): «ACERCA DE», «Aprende sobre tu préstamo», la indicación de pulsar una tarjeta y el icono de información en recuadro. Las ocho entradas son Sobre el simulador, Cómo usar el software, Tasa de interés, Ejemplo de préstamo, Monto/tasa/plazo, Tabla de amortización, Glosario y Fuentes.

Por cada entrada crea un QPushButton tipo tarjeta con título, icono, resumen y enlace visual. Sus elementos interiores son transparentes a eventos del ratón para que pulsar cualquier zona active el botón. Los nombres y descripciones accesibles identifican la acción.

Guarda cada tarjeta en el miembro `tarjetas` y crea su página de detalle en este orden:

1. **Volver y encabezado.** Botón «← Volver a los temas», categoría «ACERCA DE · TEMA N DE 8», título, resumen y `marcoIcono(i,64,40)` a la derecha.
2. **Artículo.** Un `QWidget` con su propio `QVBoxLayout`. Su contenido depende del tema:
   - Temas 1–6: `seccionesGuia` divide el texto, y cada sección se convierte en un bloque con `bloqueGuia`. El artículo mide como máximo 860 px. Se crea además el índice lateral (un `QFrame#card` con «EN ESTE TEMA» y un botón `indiceTema` por sección). Cada botón calcula la posición del bloque con `mapTo` y mueve la barra de desplazamiento del `QScrollArea` de esa página.
   - Glosario: un `DocumentoLectura` breve de introducción y una `RejillaAdaptable` de dos columnas (desde 640 px) con una ficha `infoTile` por término: nombre cobre y definición en texto plano seleccionable.
   - Fuentes: una nota con `bloqueSimple` y tres botones `fuenteCard`, cada uno con icono, nombre, dominio y «Abrir sitio ↗». Se reparten en 1, 2 o 3 columnas (cortes 560/860 px). Al pulsarlos llaman a `QDesktopServices::openUrl`. No se llaman `topicCard` para no confundirse con las ocho tarjetas del índice.
3. **Navegación final.** `botonNavegacion` crea las tarjetas de tema anterior y siguiente. En el primer tema y en el último, un estiramiento ocupa el lado que falta.
4. **Cuerpo.** `CuerpoTema` une artículo e índice lateral y se añade a la página.

La conexión de tarjeta llama a `abrirTema(i)`. Volver elige la página cero y devuelve el foco al botón de origen.

## CuerpoTema

Hereda `QWidget` y recibe dos punteros: el artículo y el índice lateral, que puede ser nulo. Los coloca en un `QHBoxLayout`: el artículo con estiramiento 1, el índice fijo en 300 px y alineado arriba, y un estiramiento final para que el sobrante quede a la derecha y el artículo no se centre. `resizeEvent` muestra el índice solo desde 1060 px, cuando caben artículo e índice. El atributo `lateral` está encapsulado: nadie más decide su visibilidad.

## Métodos auxiliares

**`mostrarTablaAmortizacion`:** llama a `abrirTema(5)`. La página cero es el índice, por eso el tema 5 (sexto) está en la página 6.

**`abrirTema`:** selecciona la página `tema+1` y devuelve el scroll al inicio. La usan las tarjetas del índice, la navegación anterior/siguiente y el enlace de Inicio.

**`botonNavegacion`:** crea un `QPushButton#navTema` de 80 px con dos etiquetas («← TEMA ANTERIOR» o «SIGUIENTE TEMA →» y el nombre del destino). Las etiquetas dejan pasar el clic al botón. Su nombre accesible incluye la dirección y el tema.

**`seccionesGuia`:** separa párrafos y retira encabezados textuales ya representados visualmente, igual que el antiguo `formatearGuia`. Devuelve pares (título, texto) en lugar de HTML, para que cada sección sea un widget propio. Si sobran bloques usa «Para tener en cuenta».

**`tipoBloque`:** consulta dos listas de pares (tema, sección): 1 para avisos, 2 para ejemplos y 0 para las demás. Es una decisión de presentación; el texto no cambia.

**`cuerpoHtml`:** devuelve un párrafo de 15 px. En «Ejemplo de préstamo», las secciones Mes 1 a Mes 3 se dividen por «; » en una tabla de dos columnas: concepto y cantidad. El saldo final se resalta en cobre. Si una parte no tiene « $», conserva el párrafo original.

**`bloqueGuia`:** construye un `QFrame` llamado `bloqueGuia`, `bloqueAviso` o `bloqueEjemplo`. Contiene una barra cobre (`acentoGuia`), el número en círculo (`numeroSeccion`), la etiqueta IMPORTANTE o EJEMPLO si corresponde, el título y un `DocumentoLectura` sin margen de documento, para que el texto se alinee con el título.

**`bloqueSimple`:** variante sin número con la etiqueta NOTA. La usa la página de fuentes.

**`label`:** crea etiqueta ajustable con nombre de estilo. **`parrafo`:** añade texto plano seleccionable por ratón/teclado.

El formato enriquecido, espaciado y altura del documento se resuelven en `DocumentoLectura`, explicado en [14](14-componentes-visuales.md). Los enlaces externos son recursos de consulta del usuario; esta tarea de documentación describe su presencia, no ha vuelto a verificar su contenido.

## Cambios de la Entrega B

Los botones del índice lateral de un tema ya no saltan: llaman a `desplazarSuave` con la misma posición de antes (la sección menos 16 px) y la lectura se desliza en 260 ms.
