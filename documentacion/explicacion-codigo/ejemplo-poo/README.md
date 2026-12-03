# Explicación de todas las cabeceras del modelo de exposición

Esta versión, basada en el diagrama proporcionado, contiene **nueve clases en nueve `.h` y una cabecera de entrada**. No contiene `.cpp` ni `main`. Los métodos están implementados dentro de las clases; no dependen de Qt o MySQL. El [guion de exposición](../expo-poo.md) explica los conceptos y las adaptaciones al diagrama. Aquí se explica el código por archivo, atributo y método.

La documentación del programa real permanece en [POO en la aplicación](../18-poo-en-la-aplicacion.md) y en los documentos de cada módulo. Estos archivos son una muestra independiente: no se mezclan con los tipos de nombres parecidos de la aplicación.

## 1. Organización y sintaxis común

| Elemento | Explicación |
|---|---|
| `#ifndef EXPO_...`, `#define`, `#endif` | Guardas para evitar que la misma cabecera se defina dos veces en una unidad de compilación. |
| `#include` | Incorpora declaraciones de las bibliotecas o clases utilizadas. Cada cabecera incluye lo necesario para poder leerse por separado. |
| `using namespace std;` | Permite escribir string o invalid_argument sin el prefijo std, siguiendo el estilo escolar solicitado. |
| `class` | Define un tipo con estado y operaciones. Un objeto es una instancia de ese tipo. |
| Constructor | Inicializa el objeto; no tiene tipo de retorno y lleva el nombre de la clase. |
| Lista después de `:` en un constructor | Construye primero la base o los miembros que necesitan parámetros. |
| `this->` | Señala un atributo del objeto actual y lo distingue de un parámetro del mismo nombre. |
| Método con `const` al final | No modifica los miembros ordinarios a través de this. |
| `const T &` | Consulta un objeto mediante referencia sin copiarlo ni modificarlo a través de esa referencia. |
| `T*`, `&objeto`, `puntero->metodo()` | Apuntador, dirección de un objeto y llamada a través de un apuntador. |
| `nullptr` | Indica que todavía no se señala ningún objeto. Hay que comprobarlo antes de acceder. |
| `throw` | Interrumpe la operación con una excepción cuando no puede producir un objeto o resultado válido. |
| `return false` | Informa de una operación rechazada sin lanzar excepción, por ejemplo un cambio idéntico. |

Las definiciones completas dentro de las clases son implícitamente `inline`. Esto permite incluirlas en varias unidades de compilación respetando las reglas del lenguaje; no garantiza que el compilador elimine las llamadas. Las funciones virtuales puras de Usuario son el contrato que implementan las hijas.

## 2. Usuario.h: base abstracta y encapsulamiento

[Abrir Usuario.h](Usuario.h).

`RolUsuario` es un `enum class` con CLIENTE y ADMINISTRADOR. `Permiso` enumera CONSULTAR_PERFIL, SIMULAR, CONSULTAR_HISTORIAL y ADMINISTRAR. Son valores con nombre, no clases hijas ni cadenas de texto libres.

### Atributos

`idUsuario` identifica la instancia; `nombres`, `apellidoPaterno`, `apellidoMaterno` y `correo` contienen su perfil. Son `protected`, como en el diagrama: las hijas pueden utilizarlos, pero el código externo no puede cambiarlos directamente.

### Métodos

| Método | Qué hace y por qué |
|---|---|
| `textoValido(texto, maximo)` | Auxiliar estático protegido. Comprueba que haya algún carácter distinto de espacio, tabulación o salto y que la longitud no exceda el máximo. Se reutiliza desde la base y Administrador. |
| `correoValido(correo)` | Comprueba un solo @, texto anterior, punto posterior con dominio y terminación, ausencia de espacios y longitud máxima 254. Es una comprobación escolar básica, no la validación completa del producto. |
| Constructor | Exige id positivo, tres nombres no vacíos con máximo 40 bytes cada uno y correo básico válido. Si falla lanza invalid_argument; si pasa asigna los atributos. |
| `obtenerId()` | Devuelve una copia del identificador. |
| `obtenerNombreCompleto()` | Une nombres y apellidos con espacios. |
| `obtenerCorreo()` | Devuelve una copia del correo. |
| `actualizarPerfil(...)` | Valida los cuatro textos antes de modificar nada; devuelve false si son inválidos o idénticos. Si hay cambios válidos, asigna todos los valores y devuelve true. |
| `obtenerRol()` | Virtual pura: cada hija debe decidir qué rol representa. |
| `obtenerPermisos(permiso)` | Virtual pura: cada hija decide si permite una acción concreta. |
| `obtenerResumen()` | Invoca obtenerRol, lo convierte a una etiqueta y concatena nombre completo y correo. Su llamada virtual demuestra despacho dinámico dentro del propio .h. |
| `~Usuario()` | Destructor virtual para permitir una cadena correcta de destrucción cuando se utiliza un apuntador base para destruir un objeto derivado creado dinámicamente. |

### Qué conceptos demuestra

**Abstracción:** identidad común y contrato de rol/permisos. **Encapsulamiento:** validación y acceso protegido. `static` en los auxiliares significa que no necesitan una instancia; no es polimorfismo. La clase abstracta no se instancia aunque su constructor tenga cuerpo.

## 3. Cliente.h: especialización de Usuario

[Abrir Cliente.h](Cliente.h).

`class Cliente : public Usuario` expresa que Cliente es un Usuario. Hereda las consultas de identidad y la actualización de perfil. Sus datos privados son `habilitado`, `motivoDeshabilitacion` y un objeto `historial`.

| Método | Explicación |
|---|---|
| Constructor | Construye la base con identidad y el historial con el id del cliente; inicia habilitado y sin motivo de deshabilitación. |
| `obtenerRol()` | Sobrescribe la virtual y devuelve CLIENTE. |
| `obtenerPermisos(permiso)` | Permite consultar perfil; permite simular o consultar historial si está habilitado; no concede ADMINISTRAR. |
| `crearSimulacion(id, nombre, monto, tasa, plazo)` | Comprueba permiso, crea un Prestamo, construye una Simulacion, la calcula y la devuelve por valor. No la guarda automáticamente. |
| `guardarSimulacion(simulacion)` | Si está habilitado, delega el registro de la referencia al historial. Recibe un objeto existente por referencia no constante. |
| `obtenerHistorial()` | Comprueba permiso y devuelve una referencia constante al historial propio. Evita una copia y evita modificarlo por esa referencia. |
| `estaHabilitado()` | Consulta el estado. No equivale al concepto de actividad reciente del sistema original. |
| `obtenerMotivoDeshabilitacion()` | Devuelve el motivo guardado. |

`friend class Administrador` concede acceso al estado privado del cliente para la operación de deshabilitar. No hace público ese estado ni convierte a Administrador en una hija de Cliente. Ambas son hijas de Usuario.

**Composición:** el historial es un miembro por valor del cliente y se destruye cuando se destruye este. Las simulaciones a las que apunta el historial tienen otra vida: no se destruyen con el historial.

## 4. Administrador.h: segunda especialización y colaboración

[Abrir Administrador.h](Administrador.h).

Su atributo propio `folioProtegido` es privado. El nombre se conserva del diagrama, pero el ejemplo guarda texto ficticio sin cifrar: private controla acceso en C++, no protege secretos mediante criptografía.

| Método | Explicación |
|---|---|
| Constructor | Inicializa Usuario y comprueba que el folio ficticio no esté vacío ni exceda 40 bytes. |
| `obtenerRol()` | Devuelve ADMINISTRADOR mediante override. |
| `obtenerPermisos(permiso)` | Concede CONSULTAR_PERFIL y ADMINISTRAR; no ofrece simulación personal. La misma firma responde distinto que en Cliente. |
| `validarFolio(folioIngresado)` | Compara el dato recibido con el atributo privado sin devolver el folio almacenado. |
| `deshabilitarCliente(cliente, motivo)` | Rechaza cliente ya deshabilitado o motivo vacío/excesivo; escribe el motivo y cambia habilitado a false gracias a la amistad declarada por Cliente. |
| `editarSimulacion(simulacion, nombre, condiciones, motivo)` | Comprueba motivo, crea calculadora local y delega a actualizarYRecalcular. La simulación recibida por referencia es la que cambia. |
| `eliminarSimulacion(historial, id, motivo)` | Comprueba motivo y solicita eliminación lógica al historial indicado. |

Los motivos de edición y eliminación solo se validan: no se guardan en una bitácora en esta muestra. Las acciones no están ligadas automáticamente a validarFolio; el flujo de sesión/autorización del sistema real está fuera del ejemplo. No presentes esta clase como un módulo de seguridad completo.

## 5. Prestamo.h: condiciones privadas y primera amistad

[Abrir Prestamo.h](Prestamo.h).

Prestamo **no es abstracta y no tiene hijas en este modelo**. Guarda `monto`, `tasaAnual` y `plazoMeses`, todos privados.

| Método | Explicación |
|---|---|
| Constructor | Asigna las condiciones, llama validarDatos y lanza invalid_argument si son inválidas; redondea el monto aceptado a centavos. |
| `validarDatos()` | Exige monto y tasa finitos; monto 1–10000000, tasa 0–200 y plazo 1–480. Evita NaN e infinito. |
| `obtenerMonto()` | Consulta el capital inicial. |
| `obtenerTasaAnual()` | Consulta el porcentaje nominal anual. |
| `obtenerPlazoMeses()` | Consulta el número entero de meses. |
| `obtenerTasaMensual()` | Convierte porcentaje anual en fracción mensual: tasaAnual / 100 / 12. |

La declaración adelantada `class CalculadoraPrestamos;` presenta el nombre de una clase que se definirá después. `friend class CalculadoraPrestamos;` le concede acceso a los tres atributos privados.

## 6. Cuota.h: una parte de la simulación

[Abrir Cuota.h](Cuota.h).

| Atributo privado | Significado |
|---|---|
| `numero` | Número de pago, de 1 hasta el plazo. Cero identifica una casilla todavía no generada. |
| `saldoInicial` | Capital pendiente antes de la cuota. |
| `pago` | Importe de capital más intereses de ese periodo. |
| `intereses` | Costo del periodo calculado sobre saldo inicial. |
| `abonoCapital` | Parte del pago que reduce la deuda. |
| `saldoFinal` | Capital restante después del abono. |

El constructor deja todos los datos en cero para que pueda construirse `Cuota cuotas[480]` antes del cálculo. Los seis métodos `obtenerNumero`, `obtenerSaldoInicial`, `obtenerPago`, `obtenerIntereses`, `obtenerAbonoCapital` y `obtenerSaldoFinal` devuelven el atributo correspondiente sin modificarlo.

No hay setters públicos. La calculadora escribe los valores gracias a `friend class CalculadoraPrestamos`. Esta es la segunda concesión de amistad; junto con Prestamo y CalculadoraPrestamos forma la colaboración de tres clases que necesitas exponer.

## 7. CalculadoraPrestamos.h: cálculo y uso de friend

[Abrir CalculadoraPrestamos.h](CalculadoraPrestamos.h).

No conserva atributos entre llamadas. Trabaja con el préstamo recibido y llena el arreglo de salida. El auxiliar privado estático `centavos(valor)` aplica `round(valor * 100) / 100`.

### calcularMensualidad

Recibe `const Prestamo&`: no copia ni modifica las condiciones. Lee directamente sus atributos privados gracias a friend. Si tasaAnual es cero, divide monto entre plazo. Si es positiva, convierte tasa y usa la fórmula francesa con `log1p` y `expm1` para evitar pérdida de precisión en tasas pequeñas. Devuelve la mensualidad teórica antes del redondeo regular.

### generarAmortizacion

Recibe préstamo y `Cuota (&cuotas)[480]`. Los paréntesis significan **referencia a un arreglo de 480 elementos**; no es un arreglo de referencias ni un apuntador sin capacidad conocida. El método devuelve cuántas cuotas se generaron.

1. Copia el monto a un saldo de trabajo y redondea la mensualidad.
2. Para cada mes calcula y redondea el interés sobre el saldo.
3. Calcula capital como mensualidad menos interés; evita un capital negativo.
4. Limita el capital al saldo y, en el último mes, toma todo el saldo restante.
5. Escribe número, saldo inicial, interés, capital y pago en los miembros privados de Cuota.
6. Descuenta capital, redondea el nuevo saldo y lo guarda como saldo final.
7. Reinicia a Cuota() las posiciones que quedan después del plazo, importante al recalcular un plazo menor.

Las escrituras `cuotas[i].pago = ...` y similares son el uso visible de la amistad. Las variables locales del cálculo desaparecen al terminar; el arreglo recibido queda actualizado.

### calcularIntereses y calcularTotal

Ambos reciben el arreglo por referencia constante y una cantidad. Comprueban que esté entre 0 y 480 y recorren únicamente las posiciones indicadas. El primero suma intereses; el segundo suma pagos. Devuelven la suma redondeada. No son funciones virtuales: la demostración de polimorfismo pertenece a Usuario y sus hijas.

## 8. Simulacion.h: composición y control de resultados

[Abrir Simulacion.h](Simulacion.h).

### Estado privado

- `idSimulacion` y `nombre`: identificación del registro de muestra.
- `prestamo`: copia por valor de las condiciones; existe dentro de la simulación.
- `calculada` y `eliminada`: controlan si se pueden consultar resultados o recalcular.
- `pagoMensualRegular`, `interesesTotales`, `totalPagar`: resultados almacenados.
- `cuotas[480]` y `cantidadCuotas`: capacidad fija y número de posiciones con cuotas generadas.
- `moneda` y `frecuencia`: constantes lógicas de la muestra, MXN y MENSUAL, sin setters.

### Métodos y auxiliares

| Método | Explicación |
|---|---|
| `nombreValido(nombre)` | Exige texto no blanco y máximo 50 bytes. Auxiliar estático privado. |
| `exigirResultados()` | Lanza logic_error si la simulación no está calculada o está eliminada. |
| Constructor | Inicializa Prestamo con la lista de inicialización, comprueba id/nombre y deja estado sin calcular, sin eliminar y resultados en cero. El arreglo construye automáticamente sus 480 Cuota. |
| `calcular(calculadora)` | Rechaza registros eliminados, genera cuotas, obtiene mensualidad regular y suma intereses y pagos; al finalizar marca calculada. |
| `actualizarYRecalcular(...)` | Rechaza eliminadas, nombre inválido y cambios idénticos. Asigna nombre/condiciones y vuelve a calcular. |
| `obtenerId`, `obtenerNombre` | Devuelven identidad. |
| `tieneResultados()` | Solo devuelve true si está calculada y no eliminada. |
| `estaEliminada()` | Consulta la baja lógica. |
| `obtenerPrestamo()` | Devuelve referencia constante a las condiciones propias, sin copia ni modificación externa. |
| `obtenerPagoMensualRegular`, `obtenerInteresesTotales`, `obtenerTotalPagar` | Exigen resultados y devuelven el valor correspondiente. |
| `obtenerCantidadCuotas()` | Exige resultados y devuelve el número de posiciones válidas. |
| `obtenerCuota(indice)` | Exige resultados, valida índice de cero a cantidad-1 y devuelve referencia constante a una cuota. |
| `obtenerMoneda`, `obtenerFrecuencia` | Devuelven las etiquetas MXN y MENSUAL. |

`friend class Historial` permite que el historial modifique la marca privada `eliminada`. El borrado es lógico: no destruye el objeto ni libera posiciones del arreglo del historial.

La composición es concreta: al destruir Simulacion se destruyen sus condiciones y cuotas. No se necesita herencia para que una clase contenga objetos de otras clases.

## 9. Historial.h: referencias a simulaciones existentes

[Abrir Historial.h](Historial.h).

`idCliente` identifica el propietario conceptual. `simulaciones[10]` guarda apuntadores a objetos externos y `cantidad` cuenta las posiciones utilizadas, incluidos registros eliminados. No contiene copias de las simulaciones ni las crea mediante new.

| Método | Explicación |
|---|---|
| Constructor | Exige idCliente positivo, inicia cantidad en cero y todas las posiciones en nullptr. explicit impide convertir automáticamente un entero en Historial. |
| `guardarSimulacion(simulacion)` | Rechaza capacidad llena, resultados no disponibles e id repetido; guarda la dirección e incrementa cantidad. No escribe en disco. |
| `obtenerSimulacion(id)` | Busca un registro no eliminado y devuelve apuntador constante, o nullptr si no existe. |
| `consultarSimulaciones(resultado)` | Limpia el arreglo de salida, lo llena con direcciones de registros no eliminados y devuelve su cantidad. |
| `buscarSimulacion(nombre, resultado)` | Hace lo mismo pero filtra por subcadena del nombre, distinguiendo mayúsculas. Una búsqueda vacía coincide con todos. |
| `eliminarSimulacion(id)` | Busca un registro no eliminado y marca su atributo privado eliminada mediante friend. Devuelve false si no lo encuentra o ya estaba eliminado. |
| `obtenerIdCliente()` | Consulta el identificador del propietario conceptual. |

`const Simulacion* (&resultado)[10]` es una referencia a un arreglo de diez apuntadores a simulaciones consultables, no modificables mediante esos apuntadores. El método puede cambiar qué direcciones guarda el arreglo de salida.

**Vida útil:** una simulación registrada debe seguir viva y mantener su identidad durante todo su uso. El modelo no controla registros globales, copias o asignaciones externas de objetos. No debe registrarse la misma instancia en historiales de distintos clientes como si hubiera un control de propiedad del backend.

## 10. Comparador.h: asociación y consultas por criterio

[Abrir Comparador.h](Comparador.h).

El atributo `historial` es una referencia constante a un objeto externo. `opcionA` y `opcionB` son apuntadores constantes a las simulaciones seleccionadas. La clase no contiene copias de sus cuotas.

| Método | Explicación |
|---|---|
| Constructor | Vincula el historial e inicia ambas opciones en nullptr. |
| `seleccionarOpciones(idA, idB)` | Busca los dos ids en el historial y devuelve si la selección permite comparar. Si no existe uno, su apuntador queda nulo. |
| `esMismaSimulacion()` | Devuelve true cuando ambas opciones existen y señalan el mismo objeto. |
| `puedeComparar()` | Exige dos opciones distintas con resultados disponibles; vuelve a detectar si una se eliminó después de seleccionarla. |
| `exigirOpciones()` | Auxiliar privado: convierte una selección inválida en logic_error. |
| `elegirMenor(a, b)` | Auxiliar privado: compara valores redondeados a centavos; devuelve Empate o el nombre de la opción de menor valor. Para plazos enteros conserva la igualdad exacta. |
| `tienenMismoMonto()` | Compara los capitales de las opciones válidas. |
| `obtenerMenorMensualidad()` | Usa mensualidades regulares, no necesariamente el último pago ajustado. |
| `obtenerMenorTotal()` | Usa los totales calculados de ambas opciones. |
| `obtenerMenorPlazo()` | Usa meses de ambas condiciones. |
| `obtenerDiferenciaMensualidad`, `obtenerDiferenciaTotal` | Devuelven diferencia absoluta, redondeada a dos decimales. |
| `obtenerDiferenciaPlazo()` | Devuelve diferencia absoluta de meses enteros. |

El comparador no es amigo de las simulaciones: utiliza sus métodos públicos. No toda relación de colaboración necesita friend. Los nombres de las opciones pueden coincidir; sus identificadores permiten seleccionarlas de forma distinta. No hay temporizadores ni consultas periódicas.

## 11. FinancionantiPOO.h: cabecera de entrada

[Abrir FinancionantiPOO.h](FinancionantiPOO.h).

Incluye Administrador.h y Comparador.h. Sus dependencias incluyen transitivamente el resto de clases. Las guardas evitan duplicados aunque varias cabeceras incluyan Usuario o Historial. No contiene otra clase, main ni lógica oculta.

Un consumidor futuro puede incluir esta única cabecera. **No se añade al CMake del programa original**, que ya tiene su propia implementación y tipos.

## 12. Uso de las clases sin escribir un `.cpp`

Este fragmento es material de lectura dentro del Markdown, no un archivo ejecutable. Muestra que la lógica ya está implementada en las cabeceras:

```cpp
Cliente cliente(1, "Ana", "Lopez", "Perez", "ana@example.com");
Simulacion opcionA = cliente.crearSimulacion(1, "Plan A", 12000, 0, 3);
Simulacion opcionB = cliente.crearSimulacion(2, "Plan B", 12000, 12, 3);
cliente.guardarSimulacion(opcionA);
cliente.guardarSimulacion(opcionB);

Comparador comparador(cliente.obtenerHistorial());
bool seleccionValida = comparador.seleccionarOpciones(1, 2);
string menorTotal = comparador.obtenerMenorTotal(); // Plan A
```

Las dos simulaciones permanecen vivas durante las consultas. Cuando termina ese ámbito, el comparador se destruye antes que las simulaciones. El cliente se destruye al final y su historial no intenta liberar esas direcciones.

El futuro `.cpp` podría imprimir `menorTotal` y los demás resultados, pero no debería volver a implementar las fórmulas o reglas de las clases.

## 13. Dónde están los cinco conceptos principales

| Concepto | Código concreto | Qué tienes que decir |
|---|---|---|
| Abstracción | Usuario y sus dos `= 0`. | La base expresa lo común y exige un comportamiento de cada rol. |
| Herencia | Cliente y Administrador con `public Usuario`. | Ambas especializaciones son usuarios. |
| Polimorfismo | Sus `override` y la llamada a obtenerRol desde obtenerResumen. | La misma operación ejecuta la implementación del objeto real. |
| Encapsulamiento | Atributos privados/protegidos, validaciones y consultas constantes. | El estado se usa mediante operaciones controladas. |
| Amistad | Prestamo y Cuota declaran amiga a CalculadoraPrestamos. | Un colaborador accede a datos privados por autorización expresa de ambas clases. |

Como conceptos complementarios, explica **composición**, **asociación/agregación**, constructores, destructor virtual, referencias, apuntadores, arreglos, `const`, métodos estáticos y excepciones. No afirmes que existe herencia múltiple, problema del diamante o una jerarquía de préstamos: esta versión no los utiliza.

## 14. Preguntas de amistad y errores que debes evitar

**¿Quién concede el permiso?** Prestamo y Cuota, al escribir friend dentro de sus definiciones. La calculadora no puede atribuirse ese permiso por sí sola.

**¿Son amigas las tres en todos los sentidos?** No. Hay dos permisos hacia CalculadoraPrestamos. La amistad no es recíproca, transitiva ni heredada.

**¿Los getters de Prestamo también necesitan friend?** No: son públicos. Los accesos directos `prestamo.monto` sí lo necesitan; por eso el ejemplo muestra ambos estilos y explica la diferencia.

**¿Friend autoriza solo la escritura de pago?** No. `friend class` concede acceso a los privados y protegidos de la clase que lo declara. El código elige usarlo para generar cuotas, pero el permiso del lenguaje es más amplio.

**¿La amistad entre Cliente y Administrador viene de tener el mismo padre?** No. La herencia común no otorga amistad. Cliente la declara expresamente para permitir modificar su estado privado.

**¿Puede el código externo escribir `cuota.pago = 1`?** No, no es amigo de Cuota. Debe consultar los resultados que genera la calculadora.

**¿Hay que poner cout dentro de estos métodos?** No. Los métodos devuelven información y realizan operaciones. La presentación futura podrá mostrarla sin mezclar captura e impresión con el modelo.

## 15. Verificación y límites de la muestra

Las diez cabeceras se comprobaron por separado y juntas con C++17 y advertencias tratadas como errores. Pasaron verificaciones de comportamiento y 36 combinaciones financieras, además de tres controles de compilación que debían fallar por abstracción o encapsulamiento. Los detalles se registran en [expo-poo.md](../expo-poo.md#11-verificación-de-esta-versión).

No hay persistencia, contraseñas, fechas, autorización de sesiones, bitácora ni exportación PDF. La validación de correo y texto es básica; las longitudes se miden en bytes. Los cálculos usan double y no garantizan equivalencia de centavos con el motor real. Son decisiones del material de exposición, no modificaciones ni defectos introducidos en la aplicación existente.
