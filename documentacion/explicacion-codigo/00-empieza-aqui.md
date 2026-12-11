# Guía de TODO el código de FinancionantiMex

Esta carpeta explica el código propio del proyecto, revisado por última vez el **11 de diciembre de 2026**. Está pensada para estudiar, recorrer los archivos en Qt Creator y preparar la exposición. La explicación se organiza por responsabilidades, clases, funciones y bloques internos; no repite cada llave o cada instrucción de maquetación como si fuera una función distinta.

La exposición principal se actualizó el 2 de diciembre de 2026: utiliza las clases principales del diagrama en diez cabeceras independientes, con toda su lógica dentro de los `.h`, sin `.cpp` y sin Qt. El documento 18 conserva las evidencias de POO de la aplicación real, donde también existen declaraciones `friend`.

## Orden recomendado

| Guía | Qué aprenderás |
|---|---|
| [Exposición de POO](expo-poo.md) | Modelo del diagrama en cabeceras: Usuario, Cliente, Administrador y clases financieras; cinco conceptos de POO, guion y preguntas. |
| [Explicación detallada del ejemplo](ejemplo-poo/README.md) | Conceptos paso a paso, fragmentos del código, permisos de acceso, recorrido de ejecución y respuestas para defender la exposición. |
| [01 · Arranque, conexión y compilación](01-arranque-conexion-compilacion.md) | Cómo se construye y comienza el programa; conexión por hilo. |
| [02 · Acceso y registro](02-acceso-registro.md) | Sesión, validaciones, contraseñas y términos. |
| [03 · Navegación y paneles](03-navegacion-paneles.md) | Cómo se decide qué pantalla mostrar y cómo se cierra sesión. |
| [04 · Perfil y fotografía](04-perfil-fotografia.md) | Edición, cambios reales, recorte y almacenamiento. |
| [05 · Simulador](05-simulador.md) | Fórmula, centavos, redondeo, cuotas y guardado. |
| [06 · Historial](06-historial.md) | Consulta, búsqueda, ordenación y eliminación lógica. |
| [07 · Amortización y PDF](07-amortizacion-pdf.md) | Lectura de cuotas guardadas, integridad y exportación. |
| [08 · Comparador](08-comparador.md) | Selección de dos registros y comparación por criterios. |
| [09 · Clientes administrados](09-gestion-clientes.md) | Fichas, filtros, modificaciones y suspensión. |
| [10 · Administradores](10-gestion-administradores.md) | Altas, bajas, edición, folios y autorización. |
| [11 · Apelaciones](11-apelaciones.md) | Solicitud, resolución y reactivación. |
| [12 · Actividad](12-actividad-administrativa.md) | Auditoría, filtros, paginación y detalle antes/después. |
| [13 · Acerca de](13-ayuda.md) | Temas, glosario y lectura de contenido. |
| [14 · Componentes compartidos](14-componentes-visuales.md) | Estilos, pintura, campos, selectores, Enter e iconos. |
| [15 · MySQL](15-base-de-datos.md) | Todas las tablas, columnas, relaciones e inserciones iniciales. |
| [16 · Pruebas](16-pruebas.md) | Para qué sirve cada caso automatizado y sus auxiliares. |
| [17 · Mapa de archivos](17-mapa-de-archivos.md) | Correspondencia exhaustiva entre archivos propios y módulos. |
| [18 · POO en la aplicación](18-poo-en-la-aplicacion.md) | Evidencias de los conceptos en los archivos originales y relación con Qt. |
| [19 · Apariencia](19-apariencia.md) | Temas, letras, vista previa y menú solo con iconos. |

## Qué significa «todo» en esta carpeta

Se cubren todos los `.h` y `.cpp` propios de la raíz, los archivos de pruebas, el script SQL, CMake y los recursos del programa. También se explican las funciones pequeñas, las estructuras de datos, las señales, los estados privados, las lambdas importantes, las consultas y las salidas por error. Los bloques repetidos de botones, tablas o cuotas se explican por su patrón y por la finalidad de sus datos.

Las carpetas de compilación, el código generado por Qt, las bibliotecas de terceros y los binarios de `runtime` son dependencias o productos de construcción: no son módulos escritos por nosotros. Las imágenes se describen como recursos. No se reproducen credenciales locales ni contraseñas de cuentas. Los cinco documentos anteriores de `documentacion` siguen siendo la documentación general; esta carpeta es el material de estudio del código.

## Mapa mental del programa

```mermaid
flowchart TD
    A[main y configuración] --> B[VentanaAcceso]
    B --> C[Login y registro]
    C --> D[ServicioAcceso]
    D --> M[Código por correo]
    D --> DB[(MySQL)]
    B --> P[Apariencia]
    B --> E[PanelPrincipal]
    B --> F[PanelAdministrador]
    B --> G[Apelaciones de cuenta restringida]
    E --> H[Simulador / Historial / Comparador / Perfil]
    F --> I[Clientes / Administradores / Apelaciones / Actividad]
    H --> J[Servicios C++]
    I --> J
    G --> J
    J --> DB
```

**Pantalla:** presenta información y recibe acciones. **Servicio:** aplica reglas y accede a la base. **Motor:** calcula sin depender de la pantalla. **Estructura de resultado:** transporta datos y error. Es una separación práctica de responsabilidades; el proyecto no implementa un MVC estricto ni un servidor web.

## Diccionario para leer los archivos

| Elemento | Significado en este proyecto |
|---|---|
| `.h` / `.cpp` | La cabecera presenta tipos y operaciones; el archivo fuente implementa operaciones. Algunas clases pequeñas se implementan completas en cabeceras. |
| `#include` / `#pragma once` | Incorpora declaraciones necesarias / evita incluir la misma cabecera repetidamente en una unidad de compilación. |
| `class` / `struct` | Ambos pueden tener datos y funciones. En una clase el acceso predeterminado es privado; en una estructura es público. |
| Constructor / destructor | Preparan el objeto / liberan sus recursos al terminar su vida. Se ven en `ConexionBD` y las transacciones. |
| `public`, `private`, `protected` | Interfaz disponible, interior reservado y acceso para la clase y sus derivadas, respectivamente. |
| `const T &` | Referencia a un objeto que no se modifica mediante ese parámetro; evita una copia innecesaria. |
| `T *` / `nullptr` | Puntero a un objeto / ausencia de objeto. Los widgets suelen tener padres que gestionan su destrucción. |
| `explicit` | Evita conversiones implícitas no deseadas a través de un constructor. |
| `static` | En funciones de una clase permite llamarlas sin crear una instancia; por ejemplo `ServicioAdministradores::validarDatos`. `MotorPrestamo`, en cambio, es un namespace. |
| `inline` | Permite definir determinadas funciones en cabeceras incluidas por varios archivos; no promete que desaparezca la llamada en máquina. |
| `auto` | El compilador deduce el tipo a partir del valor inicial. No significa ausencia de tipos. |
| `enum class Rol` | Conjunto de valores identificados: ninguno, cliente o administrador. No crea una jerarquía de herencia. |
| `Q_OBJECT`, `signals`, `emit`, `connect` | Metainformación y comunicación de Qt: se anuncia un evento y se ejecuta la función conectada. |
| Lambda `[...](...){...}` | Función escrita donde se utiliza. `[=]` captura valores; `[&]` captura referencias; `[this]` permite usar el objeto actual. |
| `std::function` | Guarda una operación que se pasará como argumento o se ejecutará después. |
| `std::shared_ptr` | Mantiene un estado compartido mientras alguna lambda lo conserve, como `EstadoCalculo`. No sustituye a la paternidad de Qt. |
| `std::optional` | Expresa «hay un valor o todavía no»; conserva las condiciones del último guardado del formulario. |
| `QString`, `QVector`, `QList` | Texto y colecciones de elementos. `QString::size()` cuenta unidades UTF-16; no siempre coincide con caracteres percibidos visualmente. |
| `QVariant` | Contenedor de diferentes tipos utilizado al leer SQL o almacenar datos internos en controles. |
| `QSqlQuery::prepare/bindValue` | Separa la consulta de sus valores. Un correo se trata como dato y no como una instrucción SQL. |
| Transacción / `commit` / `rollback` | Conjunto de operaciones que se confirman juntas o se revierten. |
| RAII | Un objeto libera su recurso al destruirse. Permite devolver un error en mitad de una operación sin olvidar revertirla. |
| `deleteLater` | Solicita a Qt destruir el objeto en un momento seguro del ciclo de eventos. |
| `QFutureWatcher` / `QtConcurrent::run` | Observador del resultado / ejecución de trabajo en segundo plano. La pantalla se actualiza en su hilo. |
| `QSignalBlocker` | Suspende temporalmente señales de un control mientras se rellena o se restablece. |
| `objectName` | Nombre interno para estilos y para localizar controles en pruebas. No es el nombre del cliente. |

## Cómo estudiar una operación completa

Por ejemplo, al guardar una simulación: empieza en la lambda del botón en `PanelPrincipal.cpp`; sigue a `ServicioSimulaciones::guardar`; revisa `MotorPrestamo::calcular`; identifica los INSERT de `simulacion` y `cuota`; vuelve al observador que recibe el resultado. Así conectas pantalla, algoritmo, persistencia y respuesta al usuario.

Las guías describen el comportamiento existente, incluyendo sus límites. No presentan como implementadas funciones futuras, no suponen que un mensaje educativo sea una validación automática y no confunden las pruebas escritas con pruebas ejecutadas durante esta tarea.
