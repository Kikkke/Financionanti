# 18 · Evidencias de POO en la aplicación existente

Este documento conserva las evidencias de POO de la aplicación existente, incluidas las de Qt. La exposición principal, ahora centrada en un modelo de préstamos independiente de la interfaz, está en [expo-poo.md](expo-poo.md). Aquí los ejemplos proceden del código real; no se modificó para introducir conceptos.

Recomendación de preparación: Astra en **muy alto** para revisar relaciones y ensayar preguntas técnicas; **medio** para practicar un resumen oral ya estudiado. Son recomendaciones de trabajo, no requisitos para que el programa funcione.

## 1. Cómo presentar el proyecto

> FinancionantiMex es una aplicación de escritorio hecha en C++ con Qt y MySQL. Permite registrarse, iniciar sesión, simular préstamos, guardar y consultar cuotas, comparar simulaciones y administrar cuentas y apelaciones. Organizamos el código en componentes de interfaz, servicios que aplican reglas y estructuras que transportan datos. Voy a explicar encapsulamiento, herencia, polimorfismo y amistad con ejemplos que realmente utiliza la aplicación.

Una **clase** define datos y operaciones; un **objeto** es una instancia concreta. `ServicioAmortizacion` define cómo consultar un detalle; `ServicioAmortizacion servicio(bd)` crea un objeto conectado al manejador recibido. `AvatarCliente` define cómo dibujar un avatar; las instancias del lateral y de Mi cuenta son objetos distintos.

## 2. Mapa de evidencias para abrir en Qt Creator

| Concepto | Archivo y símbolo real | Qué señalar |
|---|---|---|
| Encapsulamiento | [Amortizacion.h](../../Amortizacion.h), `ServicioAmortizacion` | Operaciones públicas y conexión/lecturas privadas. |
| Encapsulamiento | [Apariencia.h](../../Apariencia.h), `Apariencia` | Los colores son privados: todos los piden por su nombre y solo `usar` puede cambiarlos. |
| Dos objetos de la misma clase | [VistaPrevia.h](../../VistaPrevia.h), `muestra` | La vista previa tiene su propia `Apariencia`; cambiarla no altera la de la aplicación. |
| Herencia propia | [PantallaApariencia.h](../../PantallaApariencia.h), `: public FondoAcceso` | QWidget → FondoAcceso → PantallaApariencia: obtiene el fondo sin repetir código. |
| Herencia y polimorfismo | [Presentacion.h](../../Presentacion.h), `FilaAdaptable::resizeEvent` | Qt avisa que cambió el tamaño y nuestra clase decide si se acomoda en fila o en columna. |
| Herencia y polimorfismo | [SelectorIconos.cpp](../../SelectorIconos.cpp), `BotonIcono::paintEvent` | Es un botón de Qt que redefine cómo se dibuja: icono arriba y nombre abajo. |
| Sobrecarga de operador | [Apariencia.h](../../Apariencia.h), `Preferencias::operator==` | Compara dos diseños para saber si hay cambios sin aplicar. |
| Encapsulamiento visual | [AvatarUsuario.h](../../AvatarUsuario.h), `foto` y `setFoto` | El exterior cambia foto mediante una operación que también solicita repintado. |
| Herencia | [AvatarUsuario.h](../../AvatarUsuario.h), `: public QWidget` | El avatar especializa un widget de Qt. |
| Herencia en varios niveles | [TareaAcceso.h](../../TareaAcceso.h), [VentanaAmortizacion.h](../../VentanaAmortizacion.h) | QDialog → DialogoGuardado → VentanaAmortizacion. |
| Polimorfismo dinámico | [CampoNacimiento.h](../../CampoNacimiento.h), `paintCell(... ) const override` | Qt invoca el comportamiento específico de nuestro calendario. |
| Otro polimorfismo dinámico | [HistorialSimulaciones.cpp](../../HistorialSimulaciones.cpp), `CeldaHistorial::operator<` | La tabla utiliza nuestra comparación numérica al ordenar. |
| **Clase abstracta, herencia y polimorfismo propios** | [Correo.h](../../Correo.h), `ServicioCorreo` y `CorreoSmtp` | `enviar` es virtual pura; cada clase hija la resuelve a su manera. |
| Sobrecarga | [Simulador.h](../../Simulador.h), dos `calcular` | El compilador elige por el tipo del argumento. |
| Amistad `friend` | [Amortizacion.h](../../Amortizacion.h), líneas 29–30 de esta revisión | Dos clases reciben acceso al interior del servicio. |
| Uso real de la amistad | [ServicioComparador.cpp](../../ServicioComparador.cpp), `servicio.leer` | El comparador llama a un método privado. |
| Segundo uso de amistad | [ServicioClientes.cpp](../../ServicioClientes.cpp), `leerGuardada` | La gestión administrativa reutiliza la lectura de cuotas. |

Las líneas pueden cambiar en una futura edición; los nombres de símbolos permiten localizarlos aunque se desplacen.

## 3. Encapsulamiento: proteger el interior y ofrecer operaciones claras

Encapsular significa reunir estado y comportamiento y controlar cómo se accede a ellos. No consiste solo en escribir getters/setters para cada dato.

Este fragmento resume la declaración real de `ServicioAmortizacion`; se omiten únicamente comentarios y líneas no necesarias para el ejemplo:

```cpp
class ServicioAmortizacion {
public:
    explicit ServicioAmortizacion(QSqlDatabase base):bd(base) {}
    ResultadoDetalle consultar(const Sesion &sesion,int id);
    ResultadoPdf exportar(const Sesion &sesion,int id,const QString &ruta);
private:
    friend class ServicioComparador;
    friend class ServicioClientes;
    ResultadoDetalle leerGuardada(int id,int clienteId);
    ResultadoDetalle leer(const Sesion &sesion,int id);
    QSqlDatabase bd;
};
```

- `public` permite construir el servicio, consultar y exportar.
- `private` oculta la conexión y los procedimientos internos al código ordinario.
- El constructor recibe la dependencia de base. `explicit` evita una conversión implícita accidental a servicio.
- `consultar` no entrega directamente lo primero que encuentre: abre una lectura controlada y comprueba identidad, propiedad y consistencia.
- `const Sesion &` evita copiar y no permite modificar la sesión mediante esa referencia.

**Utilidad en nuestra aplicación:** una pantalla solicita «consulta esta simulación» y recibe resultado/error, sin tener que conocer toda la secuencia de bloqueos, cuotas y comprobaciones.

Otro ejemplo todavía más visual:

```cpp
class AvatarCliente : public QWidget {
    QPixmap foto;
public:
    void setFoto(const QPixmap &imagen){foto=imagen;update();}
    // El resto del archivo define constructor y repintado.
};
```

Este es un extracto didáctico: el comentario indica lo omitido. `foto` es privada porque aparece antes de `public` dentro de una clase. `setFoto` cambia el estado y pide a Qt repintarlo. Así no se separa accidentalmente «cambiar dato» de «actualizar la imagen mostrada».

**Límite que debes reconocer:** `Sesion` y las estructuras de resultados tienen campos públicos; `PanelPrincipal::sesionActual` también es pública. Son decisiones del diseño actual. No afirmes que absolutamente todos los atributos están ocultos ni que el proyecto aplica encapsulamiento perfecto en cada línea.

## 4. Herencia: especializar una clase existente

La relación `class AvatarCliente : public QWidget` significa que nuestro avatar **es un widget**. Hereda la infraestructura para tamaño, eventos, visibilidad, paternidad, integración en layouts y repintado. Añadimos la foto y el dibujo específico.

```mermaid
classDiagram
    ServicioCorreo <|-- CorreoSmtp
    ServicioCorreo <|-- CorreoSimulado
    QWidget <|-- AvatarCliente
    QWidget <|-- FondoAcceso
    QWidget <|-- PanelPrincipal
    QWidget <|-- QDialog
    QDialog <|-- DialogoGuardado
    DialogoGuardado <|-- VentanaAmortizacion
    QCalendarWidget <|-- CalendarioNacimiento
    QTableWidgetItem <|-- CeldaHistorial
```

El diagrama muestra relaciones seleccionadas, no toda la biblioteca Qt. Las clases cuyo nombre empieza con Q son proporcionadas por Qt; nosotros escribimos las derivadas con los nombres del proyecto.

### Ejemplo de varios niveles

`DialogoGuardado : QDialog` reutiliza la ventana modal y cambia el rechazo/cierre durante operaciones. `VentanaAmortizacion : DialogoGuardado` reutiliza esa protección y añade consulta, tabla, métricas y PDF.

> Primero especializamos un diálogo para que no pueda cerrarse durante un guardado. Después nuestra ventana de amortización hereda ese diálogo protegido y agrega las funciones del préstamo.

`using QDialog::QDialog` hereda constructores para poder crear el diálogo con los parámetros de la base. No copia físicamente el código de QDialog a nuestro archivo.

### Herencia frente a composición

Un panel **es un** QWidget: herencia. Un panel **contiene** botones, layouts y un stack: composición. Que dos objetos estén relacionados por un puntero o se pasen datos no significa que exista herencia entre ellos.

**No tenemos** una jerarquía C++ `Usuario -> Cliente/Administrador`. Tenemos un `enum class Rol`, estructuras de sesión y tablas con relaciones. Sería incorrecto exponer una jerarquía de dominio inventada como si apareciera en nuestros archivos.

## 5. Polimorfismo dinámico: la misma operación, comportamiento específico

Una función virtual permite que la operación utilizada a través de una interfaz base dependa del tipo real del objeto. En Qt lo aprovechamos mediante redefiniciones con `override`.

### ServicioCorreo::enviar (ejemplo propio, sin Qt)

```cpp
class ServicioCorreo {
public:
    virtual ~ServicioCorreo() = default;
    virtual QString enviar(const MensajeCorreo &mensaje) = 0;
};
class CorreoSmtp : public ServicioCorreo { /* envía de verdad, por internet */ };
class CorreoSimulado : public ServicioCorreo { /* en las pruebas: solo guarda el mensaje */ };
```

`ServicioCorreo` es **abstracta**: el `= 0` hace que no se puedan crear objetos de ella y obliga a cada hija a escribir `enviar`. `ServicioVerificacion` guarda un puntero `ServicioCorreo *correos` y llama a `correos->enviar(...)` sin saber cuál recibió; en ejecución se usa la del objeto real.

> El servicio que manda los códigos no sabe si el correo sale por internet o si es una prueba. Le pide «envía» y cada clase lo hace a su manera. Eso es polimorfismo.

### AvatarCliente::paintEvent

Qt sabe que debe pintar un QWidget. Cuando el objeto real es AvatarCliente, ejecuta nuestro `paintEvent`: dibuja foto circular, iniciales o silueta predeterminada. Cuando es FondoAcceso, ejecuta su repintado de gradientes y cinta.

> Ambos son widgets, pero cada tipo responde de manera diferente al evento de pintura.

Desde el 05/12/2026 el dibujo del avatar está en una función auxiliar privada, `dibujar(p, imagen)`, y `paintEvent` la llama dos veces durante un cambio de foto: una con la foto anterior (semitransparente) y otra con la nueva. La redefinición sigue siendo la misma; solo reutiliza su propio código.

No es necesario que nuestro archivo escriba de nuevo la palabra `virtual` al redefinir una función que ya es virtual en la clase base. `override` le pide al compilador comprobar que la firma realmente corresponde a una operación virtual heredada.

### CalendarioNacimiento::paintCell

En el proyecto, `crearCampoNacimiento` instala una instancia de CalendarioNacimiento dentro del QDateEdit. Cuando Qt dibuja las celdas usa nuestra redefinición:

```cpp
void paintCell(QPainter *p,const QRect &r,QDate fecha) const override
```

El cuerpo llama primero a `QCalendarWidget::paintCell` y después añade resaltado bajo el puntero. Reutiliza el comportamiento normal y lo amplía. `const` forma parte de la firma que debe coincidir.

### CeldaHistorial::operator<

`QTableWidget` maneja elementos mediante la interfaz QTableWidgetItem. Nuestra subclase redefine:

```cpp
bool operator<(const QTableWidgetItem &otra) const override
```

Si la celda es numérica compara los enteros guardados en Qt::UserRole. Si es texto compara nombres normalizados; empata por ID. Esto evita ordenar importes como simples cadenas y protege la coherencia de las filas.

Aquí coinciden dos aspectos: se redefine un operador y esa función además es virtual en la base. No toda sobrecarga de operador en C++ es automáticamente polimorfismo dinámico.

### Más ejemplos reales

`SelectorDesplegable::showPopup`, `FilaSelector::sizeHint`, `EstiloSelectores::styleHint`, `DocumentoLectura::resizeEvent`, `EnterConfirma::eventFilter` y `DialogoGuardado::reject` especializan operaciones virtuales. En la Fase 2 se sumaron `TextoRecortado` (redefine `paintEvent` para terminar en «…» y `minimumSizeHint` para poder encogerse) y `ListaFilas::resizeEvent`, que oculta las columnas secundarias cuando la lista es angosta ([EstructuraPanel.h](../../EstructuraPanel.h)). En la Entrega A se sumaron `CifraAnimada::paintEvent` (dibuja el valor intermedio mientras `text()` conserva el final, [Animaciones.h](../../Animaciones.h)), `BarraFantasma::paintEvent` e `IndicadorNavegacion::eventFilter` (sigue al botón activo para deslizar la franja) y `SelectorDesplegable::paintEvent` (dibuja «Estado: Todos» sin cambiar `currentText()`). En la Entrega B, `ValidadorMonto::validate` ([CampoMonto.h](../../CampoMonto.h)) es un buen ejemplo para exponer: `QLineEdit` llama a `validate` a través de un puntero a `QValidator` y, gracias al despacho virtual, se ejecuta nuestra versión, que pone las comas del monto. `final` en EnterConfirma impide crear derivadas de esa clase, pero no elimina el polimorfismo que ya obtiene de QObject.

## 6. Sobrecarga: otra forma de seleccionar comportamiento

En [Simulador.h](../../Simulador.h) tenemos:

```cpp
namespace MotorPrestamo {
CalculoPrestamo calcular(const EntradaPrestamo &entrada);
CalculoPrestamo calcular(const CondicionesPrestamo &datos);
}
```

La primera recibe textos, los interpreta y valida su formato; luego llama a la segunda, que recibe valores tipados y calcula cuotas. El compilador elige según el tipo del argumento.

En cursos se denomina a menudo **polimorfismo estático**. Debes distinguirlo del despacho dinámico por funciones virtuales: estas dos funciones no dependen de una jerarquía de herencia.

`MotorPrestamo` es un **namespace**, no una clase. `MotorPrestamo::calcular` usa resolución de ámbito para localizar una función del espacio de nombres; no es un método estático de una supuesta clase MotorPrestamo.

`CondicionesPrestamo::operator==` también es sobrecarga: permite comparar todas las condiciones al decidir si ya se guardó el resultado. No tiene `override` y no demuestra herencia.

## 7. Amistad o «hermandad»: friend real del proyecto

El nombre técnico en C++ es **amistad**. Si tu profesora utiliza «hermandad», puedes relacionarlo con el tema solicitado y precisar que la palabra reservada es `friend`.

En [Amortizacion.h](../../Amortizacion.h) aparecen literalmente:

```cpp
friend class ServicioComparador;
friend class ServicioClientes;
```

Estas declaraciones permiten que los miembros de esas clases accedan a miembros privados y protegidos de ServicioAmortizacion. La concesión se escribe **en la clase que permite el acceso**.

### Primer uso: comparador

En [ServicioComparador.cpp](../../ServicioComparador.cpp):

```cpp
ServicioAmortizacion servicio(bd);
const auto primero=servicio.leer(sesion,qMin(a,b));
const auto segundo=servicio.leer(sesion,qMax(a,b));
```

Son líneas reales de un recorrido que además contiene comprobaciones de error entre ambas lecturas. `leer` es privada. El comparador abre una transacción común y reutiliza la lectura autorizada de ambas simulaciones; no necesita publicar ese procedimiento interno para cualquier pantalla.

### Segundo uso: clientes administrados

En [ServicioClientes.cpp](../../ServicioClientes.cpp) se utiliza:

```cpp
auto d=ServicioAmortizacion(bd).leerGuardada(sim,id);
```

Ese recorrido primero comprueba al administrador (con su folio, si va a cambiar algo) y determina el cliente. `leerGuardada` verifica simulación, propietario e integridad sin exigir que el administrador finja tener rol cliente. También se utiliza en edición/eliminación de simulaciones.

### Qué ganamos y qué compromiso implica

Ganamos reutilización del mismo lector de cuotas dentro de transacciones controladas, manteniendo la interfaz pública pequeña. A cambio las clases amigas conocen más del interior: existe mayor acoplamiento y hay que cuidar sus responsabilidades.

La declaración de **clase amiga** concede acceso al conjunto de privados/protegidos, no únicamente al método usado hoy. El código actual usa las lecturas indicadas; no hay que describir esa amistad como un permiso técnicamente limitado a una sola función.

### Reglas que debes saber contestar

- No crea una relación «es un» y no es herencia.
- No es recíproca: que A permita a B entrar no permite automáticamente a A entrar en B.
- No es transitiva: los amigos de B no se vuelven amigos de A.
- La amistad no se hereda por una clase derivada de la amiga.
- Es una regla de acceso de C++ comprobada al compilar; **no autentica cuentas de MySQL ni concede permisos a un usuario de la interfaz**.
- No obliga a declarar públicos todos los miembros.

> Usamos friend para permitir colaboración explícita entre servicios concretos. Los permisos administrativos siguen comprobándose con sesión, rol vigente y folio; friend resuelve acceso entre clases, no acceso entre personas.

## 8. Abstracción, señales y vida de objetos

**Abstracción:** `ServicioSimulaciones::guardar` expresa una operación del sistema y oculta detalles de INSERT, cuotas y rollback. No hace falta que una clase sea abstracta para aplicar el principio de abstracción. Nuestros servicios no forman una jerarquía propia de clases abstractas con métodos puros.

**Señales y slots:** `simulacionGuardada` comunica un hecho para que el historial recargue; `salirSolicitado` permite a la raíz cerrar la sesión. Es comunicación por eventos de Qt. Una conexión a una lambda no es, por sí sola, prueba de polimorfismo virtual C++.

**Constructores y destructores:** ConexionBD genera nombre al construir y libera conexión al destruir; los guardianes de transacción revierten si no se confirmó. Esto es RAII: asociar la duración de un recurso a la vida de un objeto.

**Paternidad de Qt:** un widget padre se responsabiliza de sus hijos. No se trata de herencia de clases: `parent` relaciona objetos concretos; `: public QWidget` relaciona tipos.

## 9. Guion oral sugerido, 8–10 minutos

1. **Un minuto:** presenta finalidad y mapa pantalla → servicio → MySQL.
2. **Dos minutos:** abre Amortizacion.h. Explica constructor, public/private, conexión encapsulada y resultados.
3. **Un minuto:** abre AvatarUsuario.h. Señala herencia QWidget y distingue clase/objeto.
4. **Dos minutos:** muestra paintEvent o paintCell y explica quién lo llama. Añade el operador de ordenación del historial como consecuencia visible.
5. **Dos minutos:** vuelve a las dos declaraciones friend; sigue sus llamadas en comparador y clientes. Explica autorización de código frente a autorización de usuario.
6. **Un minuto:** muestra las dos sobrecargas calcular, precisa que MotorPrestamo es namespace y concluye con qué aporta cada concepto al funcionamiento.

Puedes cerrar así:

> El encapsulamiento concentra y protege operaciones; la herencia reutiliza la infraestructura de Qt; el polimorfismo adapta eventos a nuestros controles; y friend permite que dos servicios concretos colaboren con lecturas privadas ya implementadas. Cada concepto resuelve una necesidad visible del programa.

## 10. Preguntas de la profesora y respuestas

| Pregunta | Respuesta aplicada al proyecto |
|---|---|
| ¿Dónde está friend de verdad? | En ServicioAmortizacion; lo usan ServicioComparador::comparar y ServicioClientes::ejecutar. |
| ¿Por qué no hacer leer pública? | Se usa como procedimiento interno con transacción ya abierta. La amistad permite limitar qué clases pueden acceder, aunque sea una concesión amplia dentro de esas clases. |
| ¿Qué pasa si quito friend? | Esas llamadas externas a los métodos privados dejarían de compilar. No necesitamos quitarlo para demostrarlo. |
| ¿Quién llama paintEvent? | Qt al procesar una necesidad de repintado. update solicita ese repintado; no pinta inmediatamente por sí misma. |
| ¿Es lo mismo override que sobrecarga? | No. Override redefine una virtual heredada; las sobrecargas calcular se distinguen por sus parámetros. |
| ¿Se necesita escribir virtual y override juntos? | No; la virtualidad procede de la base. Override ayuda a detectar firmas incorrectas. |
| ¿Todos los atributos son privados? | No. Los servicios encapsulan estado interno; estructuras de transporte y algunos miembros de interfaz son públicos. |
| ¿Cliente hereda de Usuario en C++? | No existe esa jerarquía en el código actual. La herencia demostrable está en `ServicioCorreo` → `CorreoSmtp`, que es propia, y en los componentes derivados de Qt. |
| ¿QString y QVector son clases nuestras? | No, pertenecen a Qt; nuestros tipos las utilizan. |
| ¿Por qué dinero entero? | Para conservar centavos en cuotas y sumas; la cuota teórica usa cálculo de precisión ampliada y luego se redondea. |
| ¿friend elimina las validaciones? | No. Comparador revalida cliente; gestión de clientes autoriza al administrador y después consulta el registro del propietario indicado. |
| ¿La relación padre/hijo de widgets es herencia? | No; es propiedad y organización de objetos en ejecución. |
| ¿Puede el PDF cambiar la base? | La exportación utiliza lectura validada y escritura de archivo; no crea un préstamo ni modifica cuotas. |
| ¿Las señales son llamadas virtuales? | No necesariamente. Son el mecanismo de comunicación de Qt; para demostrar polimorfismo virtual señalaría los override. |

## 11. Qué conviene demostrar en pantalla

Abre Mi cuenta para reconocer el avatar, un calendario para ver su resaltado, Historial para ordenar montos y Comparador para relacionar el caso de friend con una función visible. Después muestra los símbolos en Qt Creator.

No es necesario modificar el programa, borrar datos ni exponer contraseñas/folios para explicar estos conceptos. La evidencia es la declaración y sus llamadas reales. Para estudiar cada operación completa continúa con los módulos del [índice](00-empieza-aqui.md).
