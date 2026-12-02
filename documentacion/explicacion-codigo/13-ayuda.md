# 13 · Acerca de, guía y glosario

Fuentes: [ContenidoAyuda.h](../../ContenidoAyuda.h), [PantallaAyuda.h](../../PantallaAyuda.h). Usa `DocumentoLectura` y el fondo común.

## ContenidoAyuda.h

Separa textos educativos de la lógica matemática. Son funciones que devuelven listas de pares título/contenido; abrirlas no consulta MySQL ni calcula una simulación.

**`guiaPrestamos()`** devuelve seis entradas:

1. Finalidad, funciones disponibles y límites del modelo.
2. Recorrido de acceso, registro, cálculo, guardado, historial, comparación, ayuda y cierre.
3. Diferencia entre tasa e interés y conversión de tasa nominal anual a mensual.
4. Ejemplo de préstamo, tres pagos y caso sin interés.
5. Efecto de modificar monto, tasa y plazo; advertencia de que menor pago no implica menor costo.
6. Interpretación de columnas, relaciones entre importes y fórmula del sistema francés.

Las cadenas adyacentes se concatenan en C++; `\n\n` separa párrafos que la presentación después reconoce. Los ejemplos son contenido escrito, no llamadas al motor. Sus aclaraciones de redondeo deben leerse junto con los resultados del simulador.

**`glosarioPrestamos()`** devuelve 32 pares. Incluye préstamo y crédito; acreedor y deudor; capital y saldo; plazo y periodicidad; tasas nominal, efectiva, fija y variable; interés simple y capitalización; cuota, capital y amortización; costos, CAT y otros conceptos de interpretación. Cada par tiene el mismo papel: término como encabezado y definición como lectura. No crea 32 clases ni reglas de cálculo.

## IconoTema

Hereda QWidget. Su constructor almacena `tipo`, prepara tamaño y deja pasar eventos del ratón hacia la tarjeta. El único atributo propio es ese tipo.

`paintEvent` escala un lienzo de 40 unidades y elige una figura:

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
| 9 | Calendario para plazo. |
| Otro, incluido 7 | Eslabones para fuentes y enlaces. |

Usa líneas, elipses, rectángulos y polígonos; el switch cambia el dibujo, no el resultado financiero.

## RejillaTemas

El constructor crea QGridLayout sin imponer un mínimo de ancho excesivo. `agregar` conserva el botón y lo distribuye. `distribuir` coloca tres columnas a partir de 870 de ancho o dos por debajo y ajusta los estiramientos. `resizeEvent` llama a la base y redistribuye. `minimumSizeHint` conserva la altura mínima de la rejilla con ancho sugerido cero.

## PantallaAyuda: constructor completo

Crea un QStackedWidget. La lambda `nuevaPagina` construye fondo, layout y scroll, los añade al stack y devuelve dónde colocar contenido.

La página cero es el índice. Las ocho entradas son Sobre el simulador, Cómo usar el software, Tasa de interés, Ejemplo de préstamo, Monto/tasa/plazo, Tabla de amortización, Glosario y Fuentes.

Por cada entrada crea un QPushButton tipo tarjeta con título, icono, resumen y enlace visual. Sus elementos interiores son transparentes a eventos del ratón para que pulsar cualquier zona active el botón. Los nombres y descripciones accesibles identifican la acción.

Crea también su página de detalle con volver, título y tarjeta de lectura. Para las seis primeras usa `formatearGuia`; para glosario recorre cada término y añade definición y separador; para fuentes muestra aclaración y enlaces de consulta a las páginas que ya están definidas en el código.

La conexión de tarjeta selecciona índice `i+1` y devuelve el scroll al inicio. Volver elige cero y restaura el foco al botón de origen.

## Métodos auxiliares

**`mostrarTablaAmortizacion`:** selecciona índice 6 del stack y desplaza al principio; la página cero es índice, por eso el tema 5 se encuentra en página 6.

**`formatearGuia`:** separa párrafos, retira encabezados textuales ya representados visualmente y añade subtítulos numerados de una tabla por tema. Escapa el contenido y devuelve HTML de presentación. Si sobran bloques usa «Para tener en cuenta».

**`label`:** crea etiqueta ajustable con nombre de estilo. **`parrafo`:** añade texto plano seleccionable por ratón/teclado.

El formato enriquecido, espaciado y altura del documento se resuelven en `DocumentoLectura`, explicado en [14](14-componentes-visuales.md). Los enlaces externos son recursos de consulta del usuario; esta tarea de documentación describe su presencia, no ha vuelto a verificar su contenido.
