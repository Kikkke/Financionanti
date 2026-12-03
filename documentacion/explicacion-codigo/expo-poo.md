# Exposición de POO: clases principales del diagrama

Actualizado el **2 de diciembre de 2026**. Este material sustituye el ejemplo anterior de `PrestamoSinIntereses` y `PrestamoTasaFija`. Ahora utiliza la estructura del diagrama proporcionado: **Usuario es la base abstracta de Cliente y Administrador; Prestamo es una clase concreta de condiciones financieras**.

Fuente de las clases y relaciones: [diagrama PDF proporcionado](C:/Users/kikkk/Downloads/FinancienantiMex_Diagrama_de_clases.drawio-1.pdf), página única. Las simplificaciones y amistades añadidas para la exposición se detallan más adelante.

Se entregan **solo cabeceras `.h` como código**, con los métodos completos dentro de cada clase. No hay `.cpp`, `main`, entrada por teclado, interfaz Qt ni conexión MySQL. Un futuro `.cpp` solo tendría que crear objetos, llamar a sus métodos y mostrar resultados. La lógica ya está en las cabeceras.

La sintaxis sigue el [chat de ejercicios de referencia](chatgpt-conversation://6add47d0-afa4-83e8-a536-49783fc6e3e3): guardas `#ifndef`, `#define`, `#endif`, `using namespace std`, asignaciones con `this->`, arreglos sencillos, constructores, `virtual`, `override` y `friend`.

**FinancionantiMex no fue modificado.** Este modelo independiente interpreta las clases principales del diagrama para la exposición; no describe una refactorización de la aplicación. La explicación del código real sigue en [18 · POO en la aplicación](18-poo-en-la-aplicacion.md) y en los documentos de cada módulo.

Recomendación: **Astra muy alto** para revisar o modificar el modelo; **medio** para practicar el guion una vez comprendido.

## 1. Qué abrir y en qué orden

La [guía detallada](ejemplo-poo/README.md) explica todos los atributos y métodos de las nuevas cabeceras. Para exponer, sigue este orden:

| Archivo | Qué debes señalar |
|---|---|
| [Usuario.h](ejemplo-poo/Usuario.h) | Base abstracta, estado protegido, validaciones y operaciones virtuales puras. |
| [Cliente.h](ejemplo-poo/Cliente.h) | Herencia pública, `override`, permisos y creación de simulaciones. |
| [Administrador.h](ejemplo-poo/Administrador.h) | Segunda especialización, permisos distintos y gestión de objetos. |
| [Prestamo.h](ejemplo-poo/Prestamo.h) | Condiciones privadas y primera concesión de amistad. |
| [Cuota.h](ejemplo-poo/Cuota.h) | Datos privados de cada pago y segunda concesión de amistad. |
| [CalculadoraPrestamos.h](ejemplo-poo/CalculadoraPrestamos.h) | Uso real de ambas amistades y cálculo de cuotas. |
| [Simulacion.h](ejemplo-poo/Simulacion.h) | Composición: un préstamo y un arreglo de cuotas dentro del objeto. |
| [Historial.h](ejemplo-poo/Historial.h) | Asociación con simulaciones existentes, búsqueda y eliminación lógica. |
| [Comparador.h](ejemplo-poo/Comparador.h) | Asociación al historial y comparación de dos opciones. |
| [FinancionantiPOO.h](ejemplo-poo/FinancionantiPOO.h) | Punto de inclusión de todo el modelo; no declara otra clase. |

## 2. Correspondencia con el diagrama y alcance

Se conservan las nueve clases principales indicadas en la tabla y sus responsabilidades. No se implementan `ConexionBD`, `Sesion`, `Apelacion`, `EventoAdministrativo`, `BitacoraAdministrativa` ni `ReporteAmortizacion`: quedan fuera de esta muestra centrada en la POO del dominio. Tampoco hay métodos vacíos que aparenten consultar una base de datos o exportar un PDF.

Las siguientes son adaptaciones explícitas respecto del diagrama:

| Diagrama | Cabeceras de exposición |
|---|---|
| `Usuario` abstracto con rol y conjunto de permisos. | `obtenerRol()` virtual puro y `obtenerPermisos(Permiso)` virtual puro que responde sí/no para un permiso concreto. |
| Identidad, fechas, foto y contraseña del usuario. | Se conserva identidad y correo. Se omiten autenticación, contraseña, fechas, mayoría de edad y foto: pertenecen a otras responsabilidades que no se reproducen aquí. |
| `actualizarPerfil(datos)` con `DatosPerfil`. | Cuatro argumentos de texto para evitar otra estructura auxiliar; rechaza valores inválidos o idénticos. |
| Cliente asociado a su historial. | Cliente contiene un `Historial`; este conserva `idCliente` en vez de una referencia de vuelta para evitar dependencias circulares. |
| Colecciones de simulaciones y cuotas. | Diez referencias a simulaciones mediante apuntadores y un arreglo de hasta 480 cuotas. El límite de diez es didáctico. |
| Identificadores asignados al guardar. | Se reciben identificadores positivos para trabajar sin base de datos. |
| Fechas de simulación y eliminación. | Se omiten fechas y se conserva `eliminada` como estado booleano. |
| Folio recuperable bajo autorización. | `folioProtegido` es texto ficticio privado; solo demuestra acceso restringido y comparación. No cifra ni autentica. |
| Listas, altas de administradores, apelaciones y auditoría. | Se omiten; Administrador conserva cambio de estado del cliente, edición y eliminación de simulaciones. |
| Relaciones de consulta y generación. | Se añaden permisos `friend` explícitos para demostrar amistad. El diagrama no los declara literalmente. |

`Historial::ordenarSimulaciones` no se reproduce; se conserva consulta, búsqueda, obtención individual y eliminación. `Simulacion::obtenerCuotas` se expresa como `obtenerCantidadCuotas()` y `obtenerCuota(indice)` para recorrer el arreglo sin permitir modificarlo desde fuera.

## 3. Relaciones que vas a explicar

```mermaid
classDiagram
    class Usuario {
        <<abstract>>
        #int idUsuario
        #string nombres
        +obtenerRol() RolUsuario
        +obtenerPermisos(permiso) bool
        +obtenerResumen() string
    }
    Usuario <|-- Cliente
    Usuario <|-- Administrador
    Cliente *-- Historial : contiene
    Historial o-- Simulacion : referencias existentes
    Simulacion *-- Prestamo : condiciones
    Simulacion *-- Cuota : arreglo de cuotas
    Simulacion ..> CalculadoraPrestamos : solicita calculo
    Prestamo ..> CalculadoraPrestamos : concede friend
    Cuota ..> CalculadoraPrestamos : concede friend
    Cliente ..> Administrador : concede friend
    Simulacion ..> Historial : concede friend
    Comparador --> Historial : consulta
    Comparador --> Simulacion : dos opciones
```

Este esquema representa **las cabeceras entregadas**, con las adaptaciones anteriores. La flecha triangular indica herencia; el rombo lleno indica composición; el rombo vacío indica referencias a objetos independientes. Las flechas de amistad señalan al destinatario del permiso.

## 4. Abstracción

Abstraer es representar los datos y las operaciones relevantes del problema. `Usuario` reúne identidad y perfil, pero deja que cada clase concreta determine su rol y permisos:

```cpp
virtual RolUsuario obtenerRol() const = 0;
virtual bool obtenerPermisos(Permiso permiso) const = 0;
```

`= 0` significa **función virtual pura**, no «devuelve cero». Por estas declaraciones no puede crearse directamente un objeto `Usuario`. Sí puede usarse un apuntador o referencia a esa base para trabajar con clientes y administradores.

La clase abstracta tiene constructor, atributos y métodos completos. La abstracción es el principio; una clase abstracta es uno de los mecanismos para expresarlo.

**Frase para exponer:** «Todos los usuarios tienen identidad, pero el rol y los permisos dependen del tipo de usuario; por eso esas operaciones se definen en las clases hijas».

## 5. Herencia

```cpp
class Cliente : public Usuario {
    // ...
};
class Administrador : public Usuario {
    // ...
};
```

Un cliente **es un** usuario y un administrador **es un** usuario. Reutilizan los atributos y métodos comunes, como `obtenerNombreCompleto` y `actualizarPerfil`. Cada hija tiene una sola base: herencia simple, organizada en una jerarquía con dos especializaciones.

En el constructor de Cliente:

```cpp
: Usuario(idUsuario, nombres, paterno, materno, correo), historial(idUsuario)
```

Primero se construye la parte `Usuario`, después los miembros del cliente y finalmente se ejecuta el cuerpo del constructor. El historial es un miembro propio; no es otra clase padre.

**Frase para exponer:** «Usamos herencia para compartir identidad y perfil. No hacemos que Cliente herede de Prestamo, porque un cliente puede crear un préstamo, pero no es un préstamo».

## 6. Polimorfismo

Las hijas sobrescriben las operaciones con `override`. Cliente devuelve el rol CLIENTE y permite simular mientras está habilitado; Administrador devuelve ADMINISTRADOR y concede el permiso ADMINISTRAR.

Este fragmento de estudio muestra cómo se utilizarían los objetos; no es un archivo `.cpp` entregado:

```cpp
Cliente cliente(1, "Ana", "Lopez", "Perez", "ana@example.com");
Administrador administrador(2, "Luis", "Ruiz", "Diaz", "luis@example.com", "DEMO");
Usuario* usuarios[2] = {&cliente, &administrador};

bool primero = usuarios[0]->obtenerPermisos(Permiso::SIMULAR); // true
bool segundo = usuarios[1]->obtenerPermisos(Permiso::SIMULAR); // false
```

La misma operación se resuelve según el **tipo real** del objeto. El tipo de los apuntadores es `Usuario*`, pero los objetos siguen siendo Cliente y Administrador. Eso es polimorfismo dinámico, independiente de Qt.

`Usuario::obtenerResumen()` ya contiene una llamada polimórfica dentro del `.h`: invoca `obtenerRol()`. Su código común produce un resumen con «Cliente» o «Administrador» según el objeto. No es necesario que el propio `obtenerResumen` sea virtual para que su llamada interna sí lo sea.

`override` comprueba que realmente se sobrescribe una virtual de la base. Sobrecargar sería utilizar el mismo nombre con distintos parámetros; no es lo que demuestra este ejemplo.

## 7. Encapsulamiento

Los atributos de `Prestamo`, `Cuota`, `Simulacion`, `Historial`, `Comparador` y los datos propios de las hijas son privados. La identidad de Usuario es protegida, como indica `#` en el diagrama.

| Acceso | Uso |
|---|---|
| `public` | Operaciones que el código consumidor puede invocar. |
| `protected` | La clase, sus amigas y las derivadas conforme a las reglas de C++. No es acceso público. |
| `private` | La clase y sus amistades explícitas. No permite acceso directo a las hijas solo por heredar. |

`Prestamo` valida monto, tasa y plazo al construirse. No expone setters que permitan dejar el monto negativo. `Simulacion::obtenerCuota` verifica que haya resultados y que el índice sea válido, y devuelve una referencia constante.

`this->nombres = nombres` distingue el atributo del parámetro de igual nombre. Los métodos marcados `const` no modifican el estado ordinario del objeto a través de `this`.

**Frase para exponer:** «Encapsular no es solo ocultar atributos: ofrecemos operaciones controladas y validamos que el estado tenga sentido».

## 8. Hermandad o amistad: `friend` entre tres clases

Las tres clases principales de esta demostración son **Prestamo, Cuota y CalculadoraPrestamos**. Tanto Prestamo como Cuota incluyen:

```cpp
friend class CalculadoraPrestamos;
```

En `calcularMensualidad`, la calculadora lee directamente `prestamo.monto`, `prestamo.tasaAnual` y `prestamo.plazoMeses`, aunque son privados. En `generarAmortizacion` escribe `cuotas[i].pago`, `intereses`, `abonoCapital` y los demás atributos privados de Cuota.

Son **dos concesiones de acceso entre tres clases participantes**, como Materia y Profesor concedían acceso a Alumno en el ejercicio de referencia. No es una amistad mutua entre las tres.

Sin la declaración en Prestamo no se permiten sus lecturas privadas; sin la declaración en Cuota no se permiten las escrituras privadas de las cuotas. Los getters públicos no requieren amistad. Aquí se usa `friend` deliberadamente para demostrar la colaboración del calculador con ambos tipos.

También hay dos amistades complementarias:

- Cliente concede amistad a Administrador para cambiar `habilitado` y `motivoDeshabilitacion`.
- Simulacion concede amistad a Historial para marcar `eliminada` sin ofrecer un setter público.

La amistad **no es recíproca, transitiva ni heredada**. No crea herencia, no vuelve públicos los atributos y no autentica a ningún usuario. `friend class` permite acceder a todos los privados y protegidos de quien autoriza, no solo al atributo utilizado hoy. Por ello aumenta el acoplamiento y debe justificarse.

**Frase para exponer:** «Prestamo y Cuota permiten que una clase colaboradora realice el cálculo con su estado privado. El resto del código sigue utilizando los métodos públicos».

## 9. Composición, asociación y vida de los objetos

Una simulación **tiene un** préstamo y **tiene cuotas**: los contiene por valor, y esas partes se destruyen con ella. Eso es composición. Cliente también contiene su Historial.

Historial guarda direcciones de simulaciones creadas fuera de él. No las destruye; es una asociación con agregación. Comparador guarda una referencia al historial y apuntadores constantes a dos simulaciones. No duplica ni posee esos objetos.

**Regla de uso:** las simulaciones deben vivir durante todo el tiempo que el historial y el comparador las utilicen; el historial debe vivir mientras exista el comparador. No se guardan objetos temporales ni se hace `delete` sobre estas direcciones. La guía detallada incluye un ejemplo con el orden correcto.

El destructor de Usuario es virtual para admitir destrucción polimórfica correcta si un consumidor llegara a utilizar memoria dinámica. Este material no usa `new` ni `delete`.

## 10. Qué hace el cálculo y cuáles son sus límites

Prestamo conserva monto, tasa nominal anual y plazo mensual. La calculadora usa `monto / plazo` para tasa cero y la fórmula francesa para tasa positiva:

`mensualidad = monto × tasaMensual / (1 − (1 + tasaMensual)^(-plazo))`

`log1p` y `expm1` permiten evaluar el denominador con mejor precisión para tasas pequeñas. La amortización redondea importes a dos decimales y ajusta el capital de la última cuota para terminar en saldo cero. Las cuotas sobrantes del arreglo se reinician cuando se recalcula con un plazo menor.

Este modelo utiliza `double`; **no es una copia exacta del motor original basado en centavos enteros**. Para montos muy pequeños y plazos extensos, el pago regular redondeado puede ser cero y la última cuota concentra el ajuste. El comparador informa menor mensualidad regular, menor total y menor plazo por separado. Si los montos difieren, hay que explicar esa diferencia; no se declara una recomendación financiera global.

Los límites de texto se cuentan en bytes de `string`, y las validaciones de nombres y correo son básicas. No reproducen el tratamiento Unicode, la validación completa ni la seguridad de la aplicación Qt. El historial admite diez referencias por muestra, conserva el espacio de registros eliminados y no persiste datos ni verifica propiedad global entre distintos historiales.

## 11. Verificación de esta versión

El 2 de diciembre de 2026 se comprobaron las diez cabeceras individualmente y juntas con GCC 13.1, C++17 y `-Wall -Wextra -Werror -pedantic`, sin advertencias.

Se ejecutaron comprobaciones de rol y permisos polimórficos, perfil, amistad en cálculo y gestión, historial, comparación, eliminación, suspensión, índices y datos inválidos. Se verificaron además 36 combinaciones de monto/tasa/plazo: capital amortizado, identidad de pagos, saldo final cero y totales. Tres pruebas de compilación negativa confirmaron que no se puede instanciar Usuario ni acceder desde fuera al monto privado de Prestamo o al pago privado de Cuota.

El código de comprobación se envió al compilador por entrada estándar y el ejecutable fue temporal: **no se creó un archivo `.cpp` en el material**. No se recompiló ni ejecutó la aplicación Qt.

## 12. Guion de exposición de 8 a 10 minutos

1. **Contexto:** «Modelamos usuarios y simulaciones de FinancionantiMex siguiendo las clases principales del diagrama».
2. **Usuario:** muestra identidad protegida, constructor y las dos virtuales puras. Explica abstracción y encapsulamiento.
3. **Cliente y Administrador:** señala `public Usuario`, inicialización de la base y `override`. Explica herencia.
4. **Polimorfismo:** muestra el fragmento `Usuario*` y después `obtenerResumen`, cuya llamada virtual ya está en el `.h`.
5. **Amistad:** abre Prestamo, Cuota y CalculadoraPrestamos. Señala las dos declaraciones y los accesos privados reales.
6. **Relaciones:** muestra que Simulacion contiene Prestamo y cuotas, mientras Historial guarda referencias.
7. **Cierre:** distingue el modelo de exposición del código real y explica que las cabeceras contienen toda su lógica.

## 13. Preguntas que debes poder responder

| Pregunta | Respuesta |
|---|---|
| ¿Qué clase es abstracta? | Usuario, por sus dos funciones virtuales puras. Prestamo es concreta. |
| ¿`= 0` devuelve cero? | No, declara una función virtual pura. |
| ¿Quién hereda de quién? | Cliente y Administrador heredan públicamente de Usuario. |
| ¿Por qué no son hijas de Prestamo? | Un usuario crea o administra préstamos, pero no es uno. |
| ¿Dónde está el polimorfismo sin `.cpp`? | En la interfaz virtual, sus sobrescrituras y la llamada de obtenerResumen a obtenerRol. Las pruebas también invocaron esas operaciones mediante Usuario*. |
| ¿Quién concede amistad? | La clase que escribe friend dentro de su definición. |
| ¿Las tres clases financieras son amigas entre sí? | No; Prestamo y Cuota conceden acceso a CalculadoraPrestamos. |
| ¿Friend es un permiso de una cuenta administradora? | No, es acceso entre clases C++; la autenticación no está en esta muestra. |
| ¿Historial destruye las simulaciones? | No; conserva apuntadores a objetos externos que deben seguir vivos. |
| ¿Los métodos de los `.h` quedan sin implementar? | No; todos tienen su cuerpo dentro de las clases, salvo las virtuales puras de la base, que implementan las hijas. |
| ¿Este modelo ya funciona conectado a la aplicación? | No; es independiente y no se añade a CMake. La documentación de la aplicación se conserva por separado. |

> La abstracción define las operaciones comunes; el encapsulamiento controla el estado; la herencia especializa usuarios; el polimorfismo selecciona el comportamiento de cada rol; y la amistad permite colaboraciones explícitas entre clases.
