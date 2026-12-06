# 01 · Arranque, conexión y compilación

Fuentes: [main.cpp](../../main.cpp), [ConexionBD.h](../../ConexionBD.h), [ConexionBD.cpp](../../ConexionBD.cpp), [TareaAcceso.h](../../TareaAcceso.h) y [CMakeLists.txt](../../CMakeLists.txt).

## main: desde abrir el ejecutable hasta cerrarlo

1. `QApplication app(argc, argv)` prepara la aplicación gráfica y sus argumentos.
2. `setApplicationName` establece la identidad de la aplicación. También influye en ubicaciones estándar de datos.
3. `EstiloSelectores` instala un estilo basado en Fusion; `temaOscuro()` aplica la hoja visual global y `activarFocoTeclado` marca el foco solo cuando llega con el teclado ([14](14-componentes-visuales.md)).
4. Crea una `ConexionBD` local e intenta abrir MySQL. No basta con que aparezca la ventana: la base debe responder.
5. Si se ejecutó con `--comprobar-bd`, escribe el resultado en stdout/stderr y termina con 0 o 1. Ese modo no abre el panel.
6. Si falla la conexión normal, muestra el mensaje crítico y termina con código 1.
7. Construye `VentanaAcceso`, la muestra y entra en `app.exec()`. Este ciclo recibe clics, teclado, repintados y resultados asíncronos.
8. Al salir del ciclo espera las tareas del grupo global con `waitForDone()`. Después devuelve el código de salida y se destruyen los objetos locales.

El programa conecta directamente con MySQL. Workbench sirve para administrar esa base; no es el servidor al que se conecta Qt.

## ConexionBD: todos sus miembros

| Miembro | Para qué sirve |
|---|---|
| `nombre` privado | Identificador único de la conexión en el registro interno de Qt. Se genera con UUID. |
| `conexion` privada | Manejador `QSqlDatabase` de esa conexión. |
| Constructor | Genera el nombre sin abrir todavía la base. |
| Constructor de copia y asignación con `= delete` | Impiden copiar el propietario de la conexión accidentalmente. |
| `abrir(QString &error)` | Resuelve configuración, carga QMYSQL, abre y comprueba la tabla `usuario`. Devuelve éxito y escribe una explicación si falla. |
| `base() const` | Entrega el manejador que utilizará el servicio; copiar el manejador no abre otra conexión independiente. |
| Destructor | Cierra, suelta su manejador y elimina la conexión registrada con ese nombre. |

### Recorrido de abrir

La ruta se elige en este orden: variable `FINANCIONANTI_CONFIG`; archivo `conexion.local.ini` junto al ejecutable; y, si no se definió la variable y falta ese archivo, ruta de desarrollo `CONFIG_LOCAL`.

Se comprueba que el archivo exista y que Qt tenga disponible `QMYSQL`. `QSettings` lee el grupo `[mysql]`: `host`, `puerto`, `base`, `usuario` y `clave`. Hay valores predeterminados para host, puerto y nombre de base, pero las credenciales pertenecen al equipo y no se incluyen aquí.

`MYSQL_OPT_CONNECT_TIMEOUT=5` limita la espera inicial de conexión. Tras abrir, un `SELECT COUNT(*) FROM usuario` verifica que pueda leerse el esquema esperado. Esto no valida por sí solo todas las tablas ni todo su contenido. Los errores se convierten en mensajes de aplicación; no se imprime la contraseña.

### Una conexión por hilo

Una consulta creada en una tarea debe usar una conexión creada y utilizada allí. Por eso las lambdas de `QtConcurrent::run` construyen su propia `ConexionBD`. La conexión inicial de `main` no se reparte a los trabajadores.

El servicio y sus consultas deben dejar de usar el manejador antes de que su propietario retire la conexión. Los objetos locales y sus destructores organizan esa vida útil.

## TareaAcceso.h

`DialogoGuardado : QDialog` hereda los constructores mediante `using QDialog::QDialog`. Redefine `reject()` y `closeEvent()`: si el diálogo está deshabilitado por un guardado, impide cerrarlo; si está habilitado, permite el comportamiento normal. Esto mantiene vivo el diálogo y las referencias capturadas hasta recibir la operación.

`ejecutarAcceso` recibe el widget, una operación sobre `ServicioAcceso` y una función de terminación:

1. Deshabilita el widget.
2. Crea un `QFutureWatcher<ResultadoAcceso>` con ese widget como padre.
3. Conecta `finished`: recupera el resultado, programa la destrucción del observador, habilita el widget y llama a la terminación.
4. Ejecuta en segundo plano una lambda que abre su propia conexión y construye el servicio.
5. Si la conexión falla, devuelve el mismo tipo de resultado con `error`; no intenta tocar controles desde el trabajador.

Los módulos administrativos repiten un adaptador similar con sus propios tipos de resultado. Esta función no decide si una contraseña es válida: esa responsabilidad corresponde al servicio.

## CMakeLists.txt, bloque por bloque

| Bloque | Efecto |
|---|---|
| `cmake_minimum_required`, `project` | Declaran versión mínima de CMake, nombre del objetivo, versión y lenguaje C++. |
| `CMAKE_CXX_STANDARD 17` y requerido | Compilan como C++17; se necesitan, por ejemplo, `std::optional` y las construcciones utilizadas. |
| `CMAKE_AUTOMOC` | Genera la metainformación necesaria para clases con `Q_OBJECT`. |
| `CMAKE_AUTORCC` | Compila el archivo de recursos `.qrc`. |
| Dos `find_package` | Detectan Qt6 o Qt5 y luego sus componentes Widgets, Sql, Network y Concurrent. La búsqueda de ambos no certifica cualquier versión o kit. |
| `add_executable(... WIN32 ...)` | Reúne fuentes y recursos del programa; en Windows lo construye como aplicación gráfica. |
| `ASSETS_DIR` | Define una ruta de respaldo a imágenes del proyecto. |
| `target_link_libraries` | Enlaza los módulos Qt. Que Network esté enlazado no significa que haya una API web propia. |
| Condición `MSVC` y `/utf-8` | Indica al compilador MSVC cómo interpretar el texto de los archivos. |
| `CONFIG_LOCAL` | Define la ruta de configuración usada durante desarrollo como respaldo. |
| `POST_BUILD copy_directory` | Copia el contenido preparado de `runtime` junto al ejecutable. No genera automáticamente todas las bibliotecas faltantes. |
| `option(PROBAR_ACCESO ... OFF)` | Mantiene las pruebas fuera de la compilación habitual. A pesar de su nombre, habilita diez suites. |
| Bloque `if(PROBAR_ACCESO)` | Busca Qt Test, obtiene las fuentes de la aplicación, retira `main.cpp` y construye cada ejecutable de pruebas. |
| Configuración repetida por suite | Añade el directorio de cabeceras, las dos definiciones de rutas, el enlace a Qt Test y la copia de runtime. Cada suite tiene su propio `main` generado por QtTest. |

Algunas cabeceras se incorporan a través de `#include` aunque no estén listadas explícitamente en `add_executable`. Los archivos de `moc`, los objetos y el ejecutable resultante son generados; su lógica original está en estas fuentes.

## Errores que este módulo permite distinguir

Archivo de configuración ausente, controlador ausente, servidor/credenciales inaccesibles y esquema ilegible son problemas diferentes. La interfaz explica cuál se detectó. Una compilación correcta no prueba que MySQL esté configurado; abrir MySQL tampoco prueba todas las reglas de negocio.
