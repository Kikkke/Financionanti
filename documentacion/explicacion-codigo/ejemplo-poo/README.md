# Guía del ejemplo de POO: entender y explicar cada concepto

Este documento explica el código de [FinancionantiPOO.h](FinancionantiPOO.h) y [FinancionantiPOO.cpp](FinancionantiPOO.cpp). Es un programa de consola independiente para estudiar POO con el mismo tema de FinancionantiMex. No necesita Qt ni MySQL y no sustituye el código de la aplicación.

Puedes usar [expo-poo.md](../expo-poo.md) como guion de exposición y esta guía para entender por qué funciona el ejemplo. Los fragmentos marcados como **no compila** son ejercicios explicativos: no deben pegarse en el programa que vas a ejecutar.

## 1. Qué hace el programa y qué representa cada objeto

El programa solicita un cliente, el nombre de una simulación, un monto, un plazo y una tasa anual. Crea dos préstamos con el mismo monto y plazo: uno sin intereses y otro con tasa fija. Muestra sus mensualidades, intereses y totales teóricos; después indica cuál tiene menor total o si empatan.

Una **clase** define datos y operaciones. Un **objeto** es una instancia concreta con sus propios datos. En `Cliente cliente(nombreCliente);`, `Cliente` es la clase y `cliente` es el objeto. Los paréntesis llaman al constructor para inicializarlo.

| Clase | Datos propios o heredados | Trabajo que realiza |
|---|---|---|
| `Cliente` | Nombre privado. | Representar al titular y validar su nombre. |
| `Prestamo` | Nombre privado; monto y meses protegidos. | Definir las operaciones comunes y validar los datos generales. Es abstracta. |
| `PrestamoSinIntereses` | Conserva la parte heredada de `Prestamo`. | Calcular una mensualidad dividiendo monto entre meses. |
| `PrestamoTasaFija` | Parte heredada y tasa anual privada. | Calcular una mensualidad con interés fijo, incluyendo el caso de tasa cero. |
| `ComparadorPrestamos` | No almacena atributos. | Relacionar cliente y préstamo y comparar los totales de dos préstamos. |

Las clases hijas no son copias del padre: cada objeto hijo contiene su parte base y puede añadir estado y comportamiento. `Cliente` y `ComparadorPrestamos` no pertenecen a esa jerarquía de herencia.

## 2. Encapsulamiento: quién puede acceder y cómo

Encapsular consiste en reunir estado y operaciones en una clase y controlar cómo se utilizan. En el ejemplo, las reglas se establecen con `private`, `protected`, `public` y las validaciones de los constructores.

```cpp
class Prestamo {
private:
    string nombre;
protected:
    double monto;
    int meses;
// ... resto de la clase en el archivo original
};
```

- `private`: los métodos de la propia clase y sus amigos pueden acceder. Las hijas no pueden acceder directamente solo por heredar.
- `protected`: además del acceso de la propia clase y sus amigos, permite acceso desde las derivadas conforme a las reglas de C++. No permite acceso libre desde `main`.
- `public`: es la interfaz que puede utilizar el resto del programa.

En el ejemplo, el constructor de `Prestamo` verifica el monto y el plazo antes de asignarlos. Rechaza valores no finitos, montos fuera de 1 a 10000000 y plazos fuera de 1 a 480. El constructor de `PrestamoTasaFija` valida la tasa entre 0 y 200. Así se evita terminar la construcción normal de un objeto con esos datos inválidos.

```cpp
this->monto = monto;
```

Aquí `this` apunta al objeto que se está construyendo. `this->monto` es su atributo; `monto` es el parámetro recibido. Se usan nombres iguales, pero son variables distintas.

La consulta pública se realiza mediante métodos como este:

```cpp
double obtenerMonto() const {
    return monto;
}
```

Este método devuelve una copia del monto. El consumidor puede leerlo, pero no recibe una referencia que le permita modificar el atributo. No hay setters públicos para cambiar monto, meses o tasa después de construir los objetos.

**Comparación para explicar en clase**, suponiendo que `sinIntereses` ya existe:

```cpp
// Permitido desde main:
cout << sinIntereses.obtenerMonto();

// No compila desde main: monto es protegido.
// sinIntereses.monto = -100;

// No compila desde main: nombre es privado.
// cout << sinIntereses.nombre;
```

Esto no hace al objeto absolutamente inmutable: las derivadas pueden modificar los miembros protegidos y una clase amiga tiene permisos amplios. El ejemplo actual utiliza esos permisos para calcular y consultar. Encapsulamiento tampoco significa cifrado ni seguridad de acceso de usuarios.

**Cómo decirlo:** «Los datos están dentro de clases y el código externo utiliza operaciones públicas. Los constructores comprueban las reglas antes de aceptar el estado inicial».

## 3. Herencia: dos tipos de préstamo

```cpp
class PrestamoSinIntereses : public Prestamo {
// ...
};

class PrestamoTasaFija : public Prestamo {
// ...
};
```

`:` introduce la relación de herencia. `public Prestamo` expresa una especialización pública: un préstamo sin intereses **es un** préstamo, y un préstamo de tasa fija también. Eso permite tratarlos a través de un apuntador o una referencia a `Prestamo`.

Las hijas aprovechan la validación común, `obtenerMonto`, `obtenerMeses`, `calcularTotal` y `calcularIntereses`. Cada una define su propia mensualidad y descripción. `PrestamoTasaFija` añade `tasaAnual`, que pertenece exclusivamente a ella.

```cpp
PrestamoSinIntereses(string nombre, double monto, int meses)
    : Prestamo(nombre, monto, meses) {}
```

La lista de inicialización llama al constructor de la base. Primero se construye la parte `Prestamo`; después se ejecuta el cuerpo del constructor hijo. El cuerpo vacío `{}` no significa que no se inicialice nada: la base ya recibió los tres datos.

En `PrestamoTasaFija` sucede lo mismo y, después, su cuerpo valida y asigna la tasa. Si el constructor base detecta un monto inválido y lanza una excepción, no se continúa hasta crear normalmente el objeto hijo.

Cada hija tiene una sola base: es **herencia simple**. Como dos hijas comparten una base, el conjunto también se describe como una jerarquía de herencia. No es herencia múltiple.

**Cómo decirlo:** «La base reúne las características comunes de cualquier préstamo y las hijas aportan su fórmula particular, sin repetir los métodos comunes».

## 4. Abstracción: definir una operación sin imponer una fórmula

La abstracción selecciona los datos y las operaciones relevantes del problema. Aquí interesa calcular préstamos; no hacen falta ventanas, contraseñas o consultas SQL para demostrar esa idea.

La base contiene dos funciones virtuales puras:

```cpp
virtual double calcularMensualidad() const = 0;
virtual string obtenerTipo() const = 0;
```

| Parte de la declaración | Significado |
|---|---|
| `virtual` | Permite seleccionar la implementación según el tipo real del objeto. |
| `double` o `string` | Tipo del valor que devuelve el método. |
| `()` | En estos métodos no se reciben argumentos. |
| `const` al final | El método no modifica los miembros ordinarios del objeto a través de `this`. |
| `= 0` | Declara una función virtual pura; no es una instrucción para devolver cero. |

Estas funciones hacen que `Prestamo` sea una **clase abstracta**. No puedes crear directamente un objeto de esa clase. Sí puedes declarar `Prestamo*` o `const Prestamo&` para utilizar objetos concretos de las hijas.

```cpp
// No compila: Prestamo es abstracta.
// Prestamo ejemplo("Estudios", 12000, 3);

// Sí es válido: crea un objeto de una hija concreta.
PrestamoSinIntereses ejemplo("Estudios", 12000, 3);
Prestamo* base = &ejemplo;
```

La base puede tener constructor, datos y métodos completos aunque sea abstracta. Una hija debe implementar las operaciones puras pendientes para poder instanciarse como clase concreta.

**Diferencia con encapsulamiento:** la abstracción decide qué representa y qué ofrece el modelo; el encapsulamiento controla el acceso a su estado e implementación.

## 5. Polimorfismo: misma llamada, comportamiento del objeto real

Las dos hijas implementan `calcularMensualidad()` con la misma firma y `override`. La primera devuelve `monto / meses`. La segunda aplica la fórmula con tasa o la división si la tasa es cero.

`override` pide al compilador comprobar que el método sobrescribe una función virtual de la base. Ayuda a detectar errores en la firma; la selección dinámica del comportamiento procede del mecanismo virtual.

En `main` ocurre lo esencial:

```cpp
Prestamo* opciones[2] = {&sinIntereses, &tasaFija};
```

El arreglo contiene dos direcciones de objetos existentes. Los apuntadores tienen tipo `Prestamo*`, pero los objetos conservan su tipo concreto.

```cpp
Prestamo* prestamo = opciones[i];
prestamo->calcularMensualidad();
```

| Vuelta del recorrido | Tipo del apuntador | Objeto señalado | Método ejecutado |
|---|---|---|---|
| `i == 0` | `Prestamo*` | `PrestamoSinIntereses` | La división de monto entre meses. |
| `i == 1` | `Prestamo*` | `PrestamoTasaFija` | El cálculo que considera la tasa. |

Esto es **polimorfismo dinámico**: la implementación se selecciona según el objeto real durante la ejecución. No hace falta un `if` que pregunte qué clase de préstamo se recibió.

También ocurre dentro de un método común de la base:

```cpp
double calcularTotal() const {
    return calcularMensualidad() * meses;
}
```

`calcularTotal` no es virtual y se reutiliza tal cual. Sin embargo, la llamada que hace a `calcularMensualidad` sí es virtual. Para un objeto de tasa fija termina utilizando la fórmula de esa hija. `calcularIntereses` aprovecha este recorrido y resta el monto al total.

Con monto 12000, plazo 3 y tasa anual 12, la opción sin intereses tiene mensualidad 4000.00 y la opción con tasa aproximadamente 4080.27. La misma operación pública produce resultados distintos por el comportamiento de cada clase.

**No confundas sobrescritura y sobrecarga:** sobrescribir redefine una virtual heredada con una firma compatible; sobrecargar ofrece funciones del mismo nombre con diferentes parámetros. La demostración central aquí es la sobrescritura y el despacho dinámico.

**Cómo decirlo:** «El apuntador tiene el tipo general Prestamo, pero al llamar a una función virtual se ejecuta la versión del préstamo concreto al que apunta».

## 6. Hermandad: la amistad `friend` entre tres clases

El término técnico en C++ es **amistad**. En este ejemplo participan `Cliente`, `Prestamo` y `ComparadorPrestamos`.

Dentro de `Cliente` y dentro de `Prestamo` aparece:

```cpp
friend class ComparadorPrestamos;
```

Cada clase concede permiso al comparador para acceder a sus miembros privados y protegidos. La declaración se escribe en quien **concede** acceso. No basta con que el comparador anuncie que quiere leer datos ajenos.

```text
Cliente  ── concede acceso ──> ComparadorPrestamos
Prestamo ── concede acceso ──> ComparadorPrestamos
```

El uso más claro está en este método real:

```cpp
string identificar(const Cliente &cliente, const Prestamo &prestamo) const {
    return cliente.nombre + " / " + prestamo.nombre;
}
```

1. Recibe un cliente y un préstamo existentes por referencia constante.
2. Lee `cliente.nombre`, que es privado en `Cliente`.
3. Lee `prestamo.nombre`, que es privado en `Prestamo`.
4. Une ambos nombres con `" / "` y devuelve un texto.
5. El `.cpp` imprime el texto; el comparador no usa `cout`.

Si quitas la amistad de `Cliente`, la lectura de su nombre privado deja de estar permitida. Si quitas la de `Prestamo`, sucede lo mismo con el nombre del préstamo y otros accesos no públicos del comparador. No necesitas quitar ninguna declaración para exponer: basta con señalar qué permiso habilita cada lectura.

`menorTotal` también usa la amistad al consultar `a.monto`, `b.monto` y el nombre privado de la opción elegida. En cambio, llamar a `calcularTotal()` u `obtenerTipo()` no necesita amistad: son públicos.

### Reglas que debes saber defender

- **No es recíproca:** que `Cliente` autorice al comparador no autoriza a `Cliente` a leer futuros miembros privados del comparador.
- **No es transitiva:** que otra clase sea amiga del comparador no le da acceso a `Cliente` o `Prestamo`.
- **No se hereda:** una hija del comparador no recibe automáticamente su amistad. Además, ser amigo de `Prestamo` no da acceso al miembro privado `tasaAnual` declarado en `PrestamoTasaFija`.
- **No es herencia:** el comparador no se convierte en cliente ni préstamo; no recibe sus atributos como parte de sí mismo.
- **No hace públicos los datos:** `main` sigue sin poder leer los nombres directamente.
- **El permiso es amplio:** `friend class` permite a los miembros de la clase amiga acceder a los privados y protegidos de quien autoriza. No restringe el permiso únicamente al método `identificar` ni únicamente a los nombres.
- **No es una validación de seguridad:** es una regla de acceso del lenguaje; no autentica cuentas.

Hay **tres clases participantes y dos concesiones de amistad**. No afirmes que todas son amigas mutuamente.

### ¿Por qué usarlo si podrían existir getters?

Se podría diseñar otra versión con consultas públicas para los nombres. Aquí se utiliza amistad de manera deliberada para mostrar cómo dos clases autorizan a un colaborador a acceder a su estado interno sin ofrecer esas consultas al resto del código. Es una decisión didáctica, no el único diseño posible ni una obligación de todo comparador.

La amistad debe usarse con cuidado porque aumenta la dependencia entre clases: si se cambia el nombre del atributo privado, también debe revisarse el comparador que lo usa directamente.

**Cómo decirlo:** «Cliente y Prestamo autorizan expresamente a ComparadorPrestamos. Su método identificar puede leer los dos nombres privados, mientras que main no puede hacerlo. Es colaboración con permiso, no herencia».

## 7. Referencias, apuntadores, `const` y vida de los objetos

| Sintaxis del ejemplo | Qué significa |
|---|---|
| `Prestamo* prestamo` | Variable que guarda la dirección de un préstamo. |
| `&sinIntereses` | Obtiene la dirección del objeto existente. |
| `prestamo->obtenerTipo()` | Llama a un método a través del apuntador. |
| `*prestamo` | Accede al objeto señalado, por ejemplo para pasarlo por referencia. |
| `const Prestamo &a` | Referencia a un objeto que este parámetro permite consultar sin modificarlo. |
| `identificar(...) const` | El propio método no modifica el estado ordinario del comparador a través de `this`. |

El `&` de un parámetro declara una referencia; el `&` delante de un objeto en una expresión obtiene su dirección. Son usos distintos del mismo símbolo.

Los préstamos son variables locales dentro de `try`. Siguen vivos mientras se usan sus apuntadores y se destruyen automáticamente al salir del ámbito. El arreglo no posee memoria dinámica y no se debe aplicar `delete` a esas direcciones.

La base tiene `virtual ~Prestamo() {}`. Un destructor virtual permite destruir correctamente un objeto derivado a través de un apuntador base cuando el objeto fue creado para ese uso con memoria dinámica. El ejemplo no usa `new`, pero la declaración mantiene preparada la base para ese patrón polimórfico.

Pasar objetos por referencia y usar apuntadores también evita copiarlos como objetos base y perder su parte derivada. Además, la base abstracta de este ejemplo no se puede copiar por valor para crear un objeto base independiente.

## 8. Separación del `.h` y el `.cpp`

El `.h` contiene el modelo: atributos, constructores, validaciones, relaciones y cálculos. Las funciones definidas dentro de las clases son implícitamente `inline`; eso permite incluir sus definiciones en distintas unidades de traducción respetando las reglas de C++. No garantiza que el compilador sustituya físicamente cada llamada por su cuerpo.

`#ifndef`, `#define` y `#endif` evitan incluir repetidamente las declaraciones de la cabecera dentro de una misma unidad de traducción. La declaración adelantada `class ComparadorPrestamos;` presenta el nombre antes de mostrar su definición completa.

El `.cpp` contiene `main`, todos los `cin` y `cout`, la captura y el recorrido de objetos. `istringstream` comprueba la conversión numérica y que no sobre texto; los constructores comprueban los rangos. `throw invalid_argument` comunica una infracción y `catch` muestra el motivo. Las excepciones son un mecanismo de C++, no un pilar adicional de POO.

`fixed << setprecision(2)` cambia la presentación del resultado, no el valor interno ni la forma de calcular las cuotas. Las sumas de este ejemplo son teóricas; la aplicación real conserva su motor de centavos y ajustes.

## 9. Recorrido completo para narrarlo frente al código

1. `main` lee nombres y convierte monto, meses y tasa desde líneas de texto.
2. Construye `Cliente`; su constructor valida y guarda el nombre privado.
3. Construye `PrestamoSinIntereses`; primero se ejecuta el constructor de `Prestamo`.
4. Construye `PrestamoTasaFija`; inicializa la misma base y después valida su tasa privada.
5. Construye el comparador, que no necesita almacenar datos.
6. Guarda las direcciones de las dos opciones en un arreglo de `Prestamo*`.
7. Para cada opción, `identificar` usa amistad para obtener los nombres privados.
8. Las llamadas virtuales seleccionan el tipo y la mensualidad correspondientes al objeto real.
9. Los métodos comunes obtienen intereses y total utilizando la mensualidad de cada hija.
10. `menorTotal` comprueba que los montos sean iguales, redondea ambos totales a centavos con `llround` y devuelve empate o el nombre y tipo de la opción con menor total.
11. Se imprime el resultado y los objetos locales se destruyen al salir del bloque. Si un constructor lanza `invalid_argument`, el flujo pasa al `catch`.

El comparador evalúa menor total con el mismo monto; no demuestra que una opción sea mejor para cualquier persona. En `main` también se utiliza el mismo plazo para ambas opciones.

## 10. Resumen para estudiar y preguntas de comprobación

| Concepto | Evidencia que debes señalar |
|---|---|
| Encapsulamiento | Atributos privados/protegidos, consultas públicas y validación en constructores. |
| Herencia | `: public Prestamo` en las dos hijas e inicialización de la base. |
| Abstracción | `Prestamo` reúne lo común y declara operaciones virtuales puras. |
| Polimorfismo | El arreglo `Prestamo*` y las llamadas a métodos virtuales de cada objeto real. |
| Amistad | Las dos declaraciones `friend class ComparadorPrestamos` y la lectura de nombres privados. |

**¿Pueden las hijas leer `Prestamo::nombre` directamente?** No; es privado. Pueden utilizar los miembros protegidos, como monto y meses, pero no reciben acceso privado por heredar.

**¿Por qué el comparador sí puede leerlo?** Porque la base lo declara amigo explícitamente.

**¿El comparador puede leer `PrestamoTasaFija::tasaAnual`?** No por estas declaraciones: la clase derivada no le concede amistad.

**¿Dónde está el polimorfismo si no hay ventanas?** En las llamadas virtuales a través de apuntadores y referencias a la base. Qt no interviene.

**¿`calcularTotal` debe ser virtual para usar la mensualidad de la hija?** No. Su cuerpo común llama a `calcularMensualidad`, que sí es virtual.

**¿Por qué no instanciamos `Prestamo`?** Porque sus funciones virtuales puras la hacen abstracta. Instanciamos hijas que implementan esas operaciones.

**¿Friend rompe todas las restricciones?** No elimina las restricciones del resto del programa, pero concede una excepción amplia a la clase amiga. Esa decisión debe ser explícita y justificada.

**¿Este código ya estaba dentro de FinancionantiMex?** No. Es un modelo independiente para explicar el mismo dominio. La evidencia del código real se encuentra en [POO en la aplicación](../18-poo-en-la-aplicacion.md).

Para compilar, ejecutar y ensayar con los datos propuestos, consulta [las instrucciones de la exposición](../expo-poo.md#11-compilar-de-forma-independiente).
