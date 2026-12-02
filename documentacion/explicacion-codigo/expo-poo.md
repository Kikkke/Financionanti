# Exposición de POO · Modelo de préstamos sin Qt

La exposición principal utiliza un **programa de consola independiente**, creado como complemento didáctico de FinancionantiMex. Demuestra abstracción, encapsulamiento, herencia, polimorfismo y amistad mediante lógica de préstamos, sin depender de QWidget ni de MySQL.

**La aplicación original conserva sus archivos y comportamiento.** Este modelo nuevo no forma parte de su compilación y no es una jerarquía que ya existiera en ella. Las evidencias de POO de la aplicación real se conservan en [18 · POO en la aplicación](18-poo-en-la-aplicacion.md).

## Archivos para abrir durante la exposición

- [Guía detallada del ejemplo de POO](ejemplo-poo/README.md): explicación paso a paso de encapsulamiento, herencia, abstracción, polimorfismo y amistad, con accesos permitidos/prohibidos y preguntas para estudiar.
- [FinancionantiPOO.h](ejemplo-poo/FinancionantiPOO.h): clases, atributos, constructores, cálculos y relaciones. No contiene cin ni cout.
- [FinancionantiPOO.cpp](ejemplo-poo/FinancionantiPOO.cpp): main, captura, creación de objetos, llamadas e impresión.

Se siguió la organización de tu [ejercicio de referencia](chatgpt-conversation://6add47d0-afa4-83e8-a536-49783fc6e3e3): guardas ifndef/define/endif, using namespace std, this->, métodos completos dentro de las clases, arreglo sencillo de apuntadores y destructor virtual.

Nivel recomendado para preparar y revisar la exposición: **Astra muy alto**. Para practicar el guion revisado: **medio**.

## 1. Presentación inicial

> Nuestro sistema trabaja con clientes y simulaciones de préstamos. Para explicar sus conceptos de programación orientada a objetos preparamos este modelo de consola del mismo problema. Aquí podemos ver clases y cálculos directamente. Una clase abstracta define un préstamo y sus hijas calculan la mensualidad de maneras diferentes. Un comparador colabora con datos privados mediante friend.

Se compara el mismo monto y plazo en una opción sin intereses y otra de tasa nominal anual fija. La primera es una referencia educativa, no una oferta. No se inventan seguros o comisiones que el sistema original no calcula.

## 2. Las cinco clases

| Clase | Responsabilidad | Relación |
|---|---|---|
| Cliente | Conserva el nombre del titular. | Concede amistad al comparador. |
| Prestamo | Define nombre, monto, meses y operaciones comunes. | Base abstracta; concede amistad al comparador. |
| PrestamoSinIntereses | Calcula monto dividido entre meses. | Hereda de Prestamo. |
| PrestamoTasaFija | Calcula mensualidad con tasa nominal anual fija. | Hereda de Prestamo y conserva su tasa privada. |
| ComparadorPrestamos | Identifica titular/plan y compara totales. | Amiga de Cliente y Prestamo; no hereda de ellas. |

```mermaid
classDiagram
    class Cliente {
        -string nombre
        +Cliente(string nombre)
    }
    class Prestamo {
        <<abstract>>
        -string nombre
        #double monto
        #int meses
        +calcularMensualidad() double
        +obtenerTipo() string
        +obtenerMonto() double
        +obtenerMeses() int
        +calcularTotal() double
        +calcularIntereses() double
    }
    class PrestamoSinIntereses {
        +calcularMensualidad() double
        +obtenerTipo() string
    }
    class PrestamoTasaFija {
        -double tasaAnual
        +calcularMensualidad() double
        +obtenerTipo() string
    }
    class ComparadorPrestamos {
        +identificar(cliente, prestamo) string
        +menorTotal(a, b) string
    }
    Prestamo <|-- PrestamoSinIntereses
    Prestamo <|-- PrestamoTasaFija
    Cliente ..> ComparadorPrestamos : concede amistad
    Prestamo ..> ComparadorPrestamos : concede amistad
```

+ significa público, − privado y # protegido. Las flechas discontinuas representan permisos de amistad, no herencia.

## 3. Abstracción: lo esencial de un préstamo

Prestamo recoge nombre, monto, duración, mensualidad, intereses y total. No incluye botones, SQL o fotografías.

En el .h aparecen:

```cpp
virtual double calcularMensualidad() const = 0;
virtual string obtenerTipo() const = 0;
```

`= 0` declara funciones virtuales puras: la base exige que una hija concreta defina ese comportamiento. **No significa que devuelvan cero.** Prestamo es abstracta y no puede construirse directamente. Sí puede tener constructor, atributos, métodos completos y apuntadores que usen su tipo.

> Sabemos que cualquier préstamo debe calcular su mensualidad, pero la fórmula depende del tipo. La base declara la operación y las hijas la concretan.

Abstracción como principio y clase abstracta no son sinónimos. La clase abstracta es el mecanismo que elegimos para expresar ese contrato.

## 4. Encapsulamiento: datos y acceso controlado

Cliente::nombre, Prestamo::nombre y PrestamoTasaFija::tasaAnual son privados. Main no puede leerlos directamente mediante un punto.

Monto y meses son protegidos en Prestamo: las hijas los usan para calcular, pero main consulta mediante obtenerMonto y obtenerMeses.

| Acceso | Quién puede usarlo directamente |
|---|---|
| public | Main y otros consumidores del objeto. |
| protected | La clase, sus derivadas conforme a las reglas de C++ y las amistades explícitas. |
| private | La clase y sus amistades explícitas. Las hijas no reciben acceso privado directo por heredar. |

Los constructores validan texto no vacío, monto finito entre 1 y 10000000, plazo 1–480 y tasa finita 0–200. Si hay un dato inválido lanzan invalid_argument; main captura el error.

`this->monto = monto` distingue atributo y parámetro. `const` al final de un método expresa que no modifica el estado ordinario del objeto.

> Encapsular no es solo poner private: damos operaciones que respetan las reglas y evitamos cambios directos desde el exterior.

## 5. Herencia: «es un préstamo»

Las declaraciones reales son `class PrestamoSinIntereses : public Prestamo` y `class PrestamoTasaFija : public Prestamo`.

Ambas hijas reutilizan monto, meses, validación inicial y métodos comunes. No duplican calcularTotal ni calcularIntereses.

El constructor hijo llama al padre mediante su lista de inicialización:

```cpp
PrestamoSinIntereses(string nombre, double monto, int meses)
    : Prestamo(nombre, monto, meses) {}
```

La base se construye primero. TasaFija además valida y almacena su propio atributo. Cada hija tiene herencia simple; las dos especializaciones forman una organización jerárquica.

Cliente no hereda de Prestamo: puede ser titular, pero **no es** un préstamo. Comparador tampoco hereda de los objetos que compara.

## 6. Polimorfismo: una llamada, dos fórmulas

Las hijas implementan funciones con la misma firma y override. SinIntereses usa `return monto / meses;`. TasaFija convierte porcentaje anual a tasa mensual decimal y calcula el sistema francés.

El cálculo con log1p/expm1 equivale a:

**M = P × i / [1 − (1 + i)^−n]**, donde i = tasaAnual / 100 / 12.

Esas funciones ayudan a evaluar el denominador con precisión en tasas pequeñas. Para tasa cero se divide directamente y se evita un denominador cero.

Main crea objetos concretos y un arreglo:

```cpp
Prestamo* opciones[2] = {&sinIntereses, &tasaFija};
```

En el recorrido, `Prestamo* prestamo = opciones[i];` selecciona cada objeto. La llamada `prestamo->calcularMensualidad()` utiliza la implementación del objeto real: primero división y después tasa fija. **Este es polimorfismo dinámico sin Qt.**

`&` obtiene dirección; `->` accede mediante apuntador; `*prestamo` obtiene el objeto para pasarlo por referencia al comparador. El arreglo no copia objetos hijos como objetos base.

calcularTotal también llama a la mensualidad virtual. Aunque su cuerpo esté escrito una vez en la base, aprovecha el comportamiento de la hija.

El destructor de Prestamo es virtual para permitir destrucción correcta a través de un apuntador base si se utilizara ese patrón. Aquí los objetos son locales, no se crean con new y **no se hace delete sobre esos apuntadores**.

## 7. «Hermandad» o amistad friend entre tres clases

El término técnico es **amistad**. Participan **Cliente, Prestamo y ComparadorPrestamos**. Las dos primeras declaran:

```cpp
friend class ComparadorPrestamos;
```

Son dos permisos hacia la clase que los necesita, siguiendo el patrón Materia/Profesor/Alumno de tu ejercicio. No son tres permisos mutuos.

El uso real aparece en:

```cpp
string identificar(const Cliente &cliente, const Prestamo &prestamo) const {
    return cliente.nombre + " / " + prestamo.nombre;
}
```

Los dos nombres son privados. Main no puede leerlos directamente, pero este método sí porque ambas clases autorizaron a ComparadorPrestamos.

menorTotal también utiliza miembros de Prestamo para comprobar montos y devolver el nombre elegido. No recibe acceso al atributo privado tasaAnual de la hija: la amistad de la base no convierte automáticamente en amiga a la derivada.

Reglas que debes explicar:

- No hace públicos los atributos ni crea herencia.
- No es recíproca, transitiva ni se hereda automáticamente.
- La declaración se escribe en quien permite acceso.
- La clase amiga obtiene acceso a privados/protegidos de quien autoriza, no solo al campo que utiliza hoy.
- Es un permiso entre clases de C++; no valida usuarios, contraseñas ni folios.

> Cliente y Prestamo permiten al comparador relacionar sus nombres privados. Los demás consumidores continúan usando la interfaz pública.

## 8. Recorrido de TODO el .h

| Parte | Para qué sirve |
|---|---|
| ifndef / define / endif | Evitan redefinir la cabecera al incluirla varias veces. |
| string, cmath, stdexcept | Texto, funciones matemáticas y errores de datos. |
| using namespace std | Sigue la sintaxis del ejercicio sin repetir std::. No requiere cambiar las cabeceras originales. |
| Declaración adelantada de ComparadorPrestamos | Presenta el nombre antes de las declaraciones de amistad. |
| Cliente y constructor | Guardan nombre privado; rechazan vacío/longitud excesiva. |
| Prestamo y constructor | Guardan nombre privado y datos comunes protegidos; validan monto/plazo. |
| calcularMensualidad / obtenerTipo | Contrato virtual puro para las hijas. |
| obtenerMonto / obtenerMeses | Lectura pública sin setters que cambien los datos tras validarlos. |
| calcularTotal | Multiplica mensualidad teórica por meses mediante llamada virtual. |
| calcularIntereses | Resta el monto al total teórico. |
| Destructor virtual | Permite una cadena de destrucción polimórfica correcta. |
| PrestamoSinIntereses | Inicializa base, calcula por división y describe su tipo. |
| PrestamoTasaFija | Inicializa base/tasa privada, valida y calcula fórmula francesa o caso cero. |
| identificar | Lee dos nombres privados gracias a friend y devuelve texto para imprimir en main. |
| menorTotal | Comprueba mismo monto; convierte totales teóricos a centavos con llround, devuelve empate o nombre y tipo de menor total. |

Los métodos completos dentro de las clases son implícitamente inline. El .cpp solo necesita incluir la cabecera.

## 9. Recorrido de TODO el .cpp

1. Incluye cabecera, iostream para captura/impresión, iomanip para formato y sstream para convertir líneas numéricas.
2. Declara los datos y pide cliente/nombre de plan mediante getline.
3. Captura monto, plazo y tasa con getline + istringstream. Si no convierte o queda texto no blanco, explica error y termina con 1. Un plazo 3.5 no se acepta como si fuera 3.
4. Dentro de try crea cliente, ambas opciones y comparador. Los constructores comprueban rangos.
5. Crea dos apuntadores base a objetos que siguen vivos en ese ámbito.
6. Aplica fixed/setprecision(2), recorre opciones e imprime identidad, tipo, monto, meses, mensualidad, intereses y total.
7. Compara totales y explica el alcance educativo.
8. catch recibe invalid_argument por referencia constante e imprime su mensaje. Con éxito devuelve 0.

No hay login, base de datos ni escritura de archivos. Este programa no necesita credenciales MySQL.

## 10. Correspondencia con la aplicación original

| Modelo didáctico | Responsabilidad relacionada en FinancionantiMex |
|---|---|
| Cliente | Identidad en Sesion y tablas usuario/cliente. No sustituye esos tipos. |
| Prestamo y sus hijas | Casos de tasa cero y positiva del motor. El sistema existente los resuelve en funciones, no con esta jerarquía. |
| ComparadorPrestamos | Interpretación de opciones, relacionada con ServicioComparador y su pantalla. |
| Amistad del ejemplo | En la aplicación sí existe friend entre ServicioAmortizacion y Servicios Comparador/Clientes. |
| Constructores con reglas | Ilustran impedir objetos inválidos; el backend original valida más campos y contextos. |

**Precisión:** el ejemplo usa double y totales teóricos antes de redondear cada cuota. La aplicación calcula cuotas en centavos, ajusta el último pago y persiste todos los periodos. Mostrar dos decimales no convierte este modelo en una copia exacta del motor original.

**Texto y captura:** string::size cuenta bytes; los límites del ejemplo no reproducen el tratamiento Unicode de QString. El lector numérico del ejemplo acepta formatos reconocidos por un stream, incluida notación científica válida; el motor original impone una sintaxis decimal más estricta. No se capturan correo, nacimiento o contraseña. Estas simplificaciones no cambian ninguna regla de la aplicación.

## 11. Compilar de forma independiente

Abre una terminal en la carpeta de los dos archivos. En este equipo se verificó con el compilador MinGW 13.1 que está instalado junto a las herramientas de Qt; usar su compilador no enlaza Qt ni convierte este ejemplo en una aplicación gráfica:

```powershell
$env:PATH = 'C:\Qt\Tools\mingw1310_64\bin;' + $env:PATH
& 'C:\Qt\Tools\mingw1310_64\bin\g++.exe' -std=c++17 -Wall -Wextra -pedantic FinancionantiPOO.cpp -o FinancionantiPOO.exe
.\FinancionantiPOO.exe
```

No agregues estos archivos al CMake original: contienen su propio main. Tampoco reemplaces main.cpp ni Simulador.h.

En otro equipo con g++ correctamente configurado puedes usar `g++` en lugar de esa ruta. El antiguo g++ de C:\MinGW de este equipo presentó un error de DLL; por eso se comprobó con la ruta explícita anterior.

Ensayo: cliente Ana, simulación Estudios, monto 12000, meses 3 y tasa 12. La mensualidad teórica con tasa ronda 4080.27. Con tasa cero ambas opciones deben empatar.

### Verificación realizada el 1 de diciembre de 2026

Compilación independiente con C++17, Wall/Wextra/pedantic y Werror, sin diagnósticos. Pasaron doce ejecuciones: tasa positiva, tasa cero, límite superior, plazo decimal, monto con letras, monto negativo, nombre vacío, nombre largo, plazo fuera de rango, tasa fuera de rango, texto numérico sobrante y fin de entrada.

Una comprobación adicional verificó base abstracta, destructor virtual, llamadas polimórficas, lectura de nombres mediante amistad y respuesta a montos distintos. Los ejecutables y esa comprobación auxiliar se generaron en una carpeta temporal; no se recompiló ni ejecutó FinancionantiMex.

## 12. Guion de 8–10 minutos

1. **Contexto, un minuto:** presenta el problema y el modelo de consola de apoyo.
2. **Abstracción/encapsulamiento, dos minutos:** señala clase abstracta, virtual puro, accesos y constructor.
3. **Herencia, un minuto:** muestra las dos hijas y la inicialización de su padre.
4. **Polimorfismo, dos minutos:** enseña el arreglo Prestamo*, ejecuta las mismas llamadas y explica los resultados distintos.
5. **Friend, dos minutos:** muestra declaraciones y lectura de nombres privados; identifica las tres clases participantes.
6. **Relación con el sistema, un minuto:** conecta fórmulas y comparador con el proyecto y muestra su friend existente, sin confundir modelo didáctico con implementación original.

## 13. Preguntas de la profesora

| Pregunta | Respuesta |
|---|---|
| ¿Por qué Prestamo es abstracta? | Tiene funciones virtuales puras que las hijas concretas deben implementar. |
| ¿Puedo crear Prestamo p(...)? | No; sí puedo declarar Prestamo* para señalar hijas. |
| ¿= 0 devuelve cero? | No, declara una virtual pura. |
| ¿Qué hace override? | Comprueba que la firma redefine una virtual heredada. |
| ¿Dónde ocurre el polimorfismo sin interfaz? | En prestamo->calcularMensualidad según el objeto hijo señalado. |
| ¿Protected es público? | No; main utiliza métodos públicos y las hijas acceden al estado protegido. |
| ¿Friend se necesita para métodos públicos? | No; aquí permite leer nombres privados. |
| ¿Las tres clases son amigas mutuamente? | No; Cliente y Prestamo permiten acceso a ComparadorPrestamos. |
| ¿Comparador hereda de Cliente? | No: colaborar no significa especializarse. |
| ¿El arreglo copia los préstamos? | No, guarda sus direcciones. |
| ¿Por qué no hay delete? | Los objetos son locales; los apuntadores no son dueños de memoria dinámica. |
| ¿El ejemplo reemplaza el cálculo de Qt? | No; es un ejecutable aparte para la exposición. |
| ¿Por qué puede variar unos centavos? | La demostración calcula teóricamente; el motor original redondea cuota por cuota. |
| ¿Menor total siempre significa mejor préstamo? | Aquí solo comparamos ese criterio con mismo monto; no analizamos capacidad de pago. |

Frase de cierre:

> La abstracción define lo común; el encapsulamiento controla el acceso; la herencia especializa el préstamo; el polimorfismo permite una misma llamada con fórmulas diferentes; y friend concede colaboración explícita. Todos estos conceptos pueden verse y ejecutarse sin Qt.
