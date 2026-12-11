# 03 · Navegación, paneles y cierre de sesión

Fuentes: [VentanaAcceso.h](../../VentanaAcceso.h), [VentanaAcceso.cpp](../../VentanaAcceso.cpp), [PanelPrincipal.h](../../PanelPrincipal.h), [PanelPrincipal.cpp](../../PanelPrincipal.cpp), [PanelAdministrador.h](../../PanelAdministrador.h), [EstructuraPanel.h](../../EstructuraPanel.h).

## VentanaAcceso

Es la ventana raíz, derivada de `QWidget`. Conserva la sesión y recibe el manejador inicial de base. Su constructor establece título, icono, tamaño inicial 1180 × 820 y mínimo 760 × 520. Si la pantalla es más chica, `ajustarVentana` reduce el tamaño inicial. `acomodar` oculta la ilustración cuando no cabe junto al formulario.

Construye un `QStackedWidget` general. Su primera página contiene el fondo, logotipo, ilustración, lema y una tarjeta con otro stack: login, registro, código y contraseña nueva. Los layouts reparten el espacio; el stack muestra una página a la vez.

### Lambdas que controlan la vida de la sesión

**`entrar`:** rechaza sesiones inválidas; almacena la sesión autenticada y decide destino. Si está restringida, presenta el logotipo, el nombre de la marca y `GestionApelaciones` en una columna centrada de 1100 px dentro de un fondo desplazable. Si es administrador, crea `PanelAdministrador`. En otro caso válido crea `PanelPrincipal`, asigna `sesionActual` y le comunica los datos mediante `cargarPerfilSesion`. Añade el destino al stack y lo muestra.

**`salir`:** vacía la sesión, vuelve a acceso, retira los paneles posteriores y programa su destrucción con `deleteLater`. Llama a `limpiarAcceso`, que vacía todos los formularios de la tarjeta, y vuelve al login. Así otra cuenta no hereda formularios o listas de la anterior.

Solo `PantallaCodigo` emite `accesoCompletado`, conectado a `entrar`; login y registro emiten `codigoSolicitado`, y la lambda `pedirCodigo` muestra la pantalla del código. Los enlaces entre login y registro limpian ambos formularios antes de cambiar de página. El cierre administrativo usa un callback `std::function`; el cierre del cliente y el restringido usan señales.

## PanelPrincipal: archivo largo, responsabilidades concretas

La cabecera declara el constructor, la sesión pública y tres señales: `salirSolicitado`, `simulacionGuardada` y `cargarPerfilSesion`. Esta sesión pública es un detalle real del diseño: no todos los datos del programa son privados.

### Funciones auxiliares del namespace anónimo

| Función | Función práctica |
|---|---|
| `texto` | Crea QLabel en texto plano, aplica nombre de estilo y ajuste de líneas. Insignias y encabezados cortos evitan salto. |
| `pagina` | Construye fondo, encabezado único (`encabezadoPagina` de [EstructuraPanel.h](../../EstructuraPanel.h): categoría, título, descripción e icono en recuadro) y QScrollArea; añade la página al stack. Divide la descripción en categoría y explicación. El contenido va en `columnaCentrada` (máximo 1320 px, ver [14](14-componentes-visuales.md)). |
| `tarjeta` | Crea QFrame con estilo card y devuelve su layout para insertar contenido. |
| `boton` | Crea un botón, aplica estilo principal opcional y lo agrega al layout. |
| `campo` | Une etiqueta y control y establece su relación de accesibilidad mediante buddy. |
| `tabla` | Construye tabla y encabezados, rellena filas, impide edición y configura selección, alturas y columnas. |

### Bloques del constructor, en orden

1. **Contenedor y lateral:** fondo general; arriba la marca con el eslogan debajo (`marcaLateral`); en medio «ESPACIO DE TRABAJO» y los seis apartados con icono (`botonNavegacion`: calculadora, reloj, balanza, información y persona); al pie, `bloqueUsuario` con avatar, saludo «Bienvenido, …», rol «Cliente» y «Cerrar sesión». Todo va dentro de un `MenuLateral`, que lo deja solo con iconos si la ventana es angosta (ver [19](19-apariencia.md)). El apartado activo lleva una franja cobre a la izquierda y su icono pasa de gris a cobre.
2. **QButtonGroup y stack:** cada botón tiene un índice. Al hacer clic cambia la página; al cambiar la página se marca su botón correspondiente. Desde la Entrega A, la franja cobre es un `IndicadorNavegacion` que se desliza al nuevo apartado (220 ms) y la página nueva entra con `entradaSuave` (fundido y leve subida de 180 ms). Ver [14](14-componentes-visuales.md#animacionesh-y-piezas-nuevas-de-la-entrega-a).
3. **Cerrar sesión** (en el bloque del usuario): vuelve a Inicio y emite `salirSolicitado`; la raíz destruye el panel.
4. **Barra superior:** ruta «Mi espacio / ...» actualizada al cambiar de página y distintivo MXN.
5. **Inicio:** formulario, resultados y tabla. Su cálculo, invalidación y guardado se explican en [05](05-simulador.md).
6. **Historial:** inserta `HistorialSimulaciones`. Recarga al entrar y tras `simulacionGuardada`.
7. **Comparador:** inserta `ComparadorSimulaciones`; al entrar llama a `iniciar`, que carga para una sesión nueva. Para datos posteriores existe el botón manual.
8. **Ayuda:** añade `PantallaAyuda`, que gestiona su propio índice interno.
9. **Mi cuenta:** encabezado con foto editable y «Editar mis datos», fichas de datos personales, panel de seguridad con «Cambiar contraseña» y resumen de actividad que se consulta al entrar (detalle en [04](04-perfil-fotografia.md)).
10. **Enlace «¿Cómo se interpreta?»:** abre el tema de amortización en Ayuda y selecciona esa página.

### Estado de perfil dentro del constructor

`PerfilCuenta` agrupa los datos mostrados, una foto y un campo de bytes de clave que se limpia al cargar la sesión. Sus valores iniciales están vacíos; `VentanaAcceso` carga la identidad real antes de mostrar el panel. Si el nombre estuviera vacío, el saludo dice «Bienvenido, Usuario». No es una cuenta de MySQL añadida automáticamente.

El `shared_ptr` mantiene ese modelo vivo para las lambdas. `actualizar` actualiza saludo, nombre completo, correo (encabezado y ficha), nombres, cada apellido y fecha. La señal `cargarPerfilSesion` copia los datos reales y carga la foto de la ruta de sesión en ambos avatares. Las acciones de foto y edición actualizan la presentación después del guardado confirmado.

## PanelAdministrador.h

La implementación está en la cabecera. Hereda `QWidget` y mantiene privados `bd`, `sesionActual`, avatar, saludo, scroll y página actual. `salir` es un callback público que conecta con la raíz.

El constructor crea la misma barra lateral que el cliente (marca con eslogan, «ADMINISTRACIÓN», cinco destinos con icono —`iconosApartados`: personas, escudo, globo de diálogo y registro— y el bloque del usuario con rol «Administrador» y «Cerrar sesión») y una barra superior igual a la del cliente: ruta «Administración / apartado» y distintivo «PANEL ADMINISTRATIVO». `label`, `button` y `card` son ayudantes visuales; `card` está definido aunque el recorrido actual de `render` no lo necesita. Conservar un auxiliar no implica que produzca una pantalla.

`render` sincroniza foto/saludo, actualiza la ruta, retira la página anterior del scroll y crea un nuevo fondo con columna centrada; al final la hace entrar con `entradaSuave`. La barra lateral usa el mismo `IndicadorNavegacion` que el cliente. El encabezado es el mismo `encabezadoPagina` del cliente, con el icono del apartado (el mismo de la barra lateral). Las descripciones que antes estaban dentro de cada módulo se movieron a este encabezado. En Administradores, `render` no dibuja encabezado: lo arma `GestionAdministradores` para colocar «+ Agregar administrador» junto al título (las pruebas buscan ese botón dentro del módulo). Según `pagina` instancia `GestionClientes`, `GestionAdministradores`, `ActividadAdministrativa` o `GestionApelaciones`.

Al cambiar de apartado se reconstruye ese módulo y su carga inicial puede consultar de nuevo. No es la misma estrategia que mantener las seis páginas del cliente. En Administradores se conecta `perfilSesionActualizado` para actualizar el lateral si cambió la cuenta activa.

El manejador `bd` se conserva en el panel, pero las operaciones de los módulos abren su propia conexión en el trabajador. Los paneles organizan navegación; los permisos efectivos se vuelven a comprobar en los servicios.

## Cómo se evita una ventana suelta

Los widgets destinados a ser tarjetas deben integrarse en su padre/layout. Las filas de Clientes y Administradores se agregan a una `ListaFilas`, que les da padre en cuanto entran a su layout; al limpiar, cada fila sale del árbol y se destruye después. Un QWidget sin padre mostrado antes de integrarse puede comportarse como ventana independiente; ese detalle de ciclo de vida explica por qué el parentesco de widgets también importa visualmente.

## Cerrar sesión con fundido (opcional 18, 05/12/2026)

En `VentanaAcceso.cpp`, el cuerpo de `salir` va dentro de `fundidoAlCambiar(pantallas, ...)`. Esa función ([Animaciones.cpp](../../Animaciones.cpp)) toma una imagen del panel con `grab()`, hace el cambio real (vaciar sesión, volver a acceso, destruir paneles) y coloca encima la imagen vieja en una capa `capaFundido` que se desvanece en 300 ms. La sesión se cierra en el acto; solo el dibujo se suaviza. Sin animaciones, el cambio ocurre directamente.
