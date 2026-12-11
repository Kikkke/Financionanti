# 15 · Script MySQL completo, explicado

Fuente: [bd/Financionanti.sql](../../bd/Financionanti.sql). Esta guía describe el archivo; no ejecuta consultas ni modifica una base.

## Estructura del script

Los comentarios iniciales indican instalación nueva y validaciones de negocio en C++. `CREATE DATABASE financionantimex` crea el esquema y `USE` lo selecciona. Se crean nueve tablas en orden compatible con sus referencias. Después se insertan cuentas, roles, una suspensión y simulaciones con sus cuotas.

Es un script para una instalación nueva, no una migración ni una operación idempotente: no incluye DROP automático ni IF NOT EXISTS. Ejecutarlo sobre una base ya creada puede dar errores de objetos existentes.

## Todas las columnas

### usuario

| Columna | Función |
|---|---|
| id | Clave primaria INT autoincremental. Identidad compartida con el rol. |
| nombre | VARCHAR(120) de nombres. El formulario/servicio limitan a 40, aunque la columna sea mayor. |
| apellido_paterno, apellido_materno | VARCHAR(80) cada uno; el backend exige ambos y máximo 40. |
| correo | VARCHAR(254). Se normaliza y comprueba duplicidad desde la aplicación. |
| nacimiento | DATE, usado en validación de edad y perfil. |
| password_hash | VARCHAR(255) nullable en esquema; la aplicación genera PBKDF2 para cuentas creadas normalmente. |
| foto_ruta | VARCHAR(512) nullable; referencia al archivo, no imagen binaria. |
| creado_en | DATETIME de creación. |
| ultimo_acceso | DATETIME nullable; se usa para mostrar acceso/clasificar inactividad. |
| terminos_version | VARCHAR(32) nullable; versión aceptada. |
| terminos_aceptados_en | DATETIME nullable; cuándo se registró la aceptación. |

### administrador

`usuario_id` es clave primaria y foránea hacia usuario. `folio CHAR(13)` contiene el código administrativo. `eliminado_en DATETIME NULL` distingue vigente de baja lógica. La fila se conserva para sostener auditoría y referencias.

### cliente

Contiene `usuario_id`, clave primaria y foránea hacia usuario. Es una relación de rol, **no una clase C++ derivada de Usuario**. El backend rechaza cuentas presentes simultáneamente en cliente y administrador cuando exige rol exclusivo.

### deshabilitacion

`id` es primaria autoincremental; `cliente_id` referencia cliente; `motivo TEXT` explica el episodio; `creada_en` marca su comienzo y `reactivada_en NULL` indica que continúa abierto. Una cuenta puede tener episodios distintos a lo largo del tiempo.

### simulacion

| Columna | Función |
|---|---|
| id | Clave primaria autoincremental. |
| cliente_id | Propietario; FK a cliente. |
| nombre | VARCHAR(160), con límite de negocio 50. No es identificador único. |
| monto | DECIMAL(15,2), importe exacto a dos decimales. |
| tasa_anual | DECIMAL(7,4), porcentaje anual con hasta cuatro decimales guardados. |
| meses | INT del plazo. |
| moneda | CHAR(3); los flujos normales usan MXN. |
| creada_en, actualizada_en | Fechas originales y de actualización. |
| eliminada_en | Nullable; marca eliminación lógica. |

### cuota

`simulacion_id` referencia simulación y `numero` identifica el periodo. Juntos forman la clave primaria: impiden dos números iguales dentro de la misma simulación.

`interes DECIMAL(17,2)` y `abono_capital DECIMAL(15,2)` guardan los componentes. Pago, saldo inicial y saldo final se reconstruyen; no existen columnas separadas para esos tres valores.

### apelacion

`id` autoincremental; `deshabilitacion_id` referencia el episodio; `mensaje TEXT` contiene solicitud; `estado VARCHAR(20)` guarda PENDIENTE/APROBADA/RECHAZADA en el flujo de aplicación; `respuesta TEXT NULL` contiene resolución; `creada_en` y `resuelta_en NULL` describen tiempos; `resuelta_por NULL` referencia administrador.

### actividad_administrativa

`id` autoincremental; `administrador_id` referencia actor; `autorizador_id NULL` referencia al segundo administrador en eventos anteriores al 10/12/2026 (ya no se llena); `accion VARCHAR(64)` identifica operación; `entidad VARCHAR(32)` indica tipo de objetivo; `entidad_id NULL` identifica ese objetivo; `descripcion TEXT` resume; `antes/despues TEXT NULL` contienen instantáneas JSON y `creada_en` marca fecha.

`entidad_id` es una referencia interpretada según `entidad`; no tiene una FK universal hacia todas las tablas. Los responsables sí cuentan con sus FK.

### codigo_verificacion

`id` autoincremental; `correo` y `proceso` indican a quién y para qué se envió; `codigo_hash` guarda el código protegido, nunca el número; `intentos` cuenta los errores; `creado_en`, `vence_en` y `usado_en NULL` controlan los límites, la vigencia y el uso único. No tiene FK porque al registrarse el usuario aún no existe.

## Relaciones principales

```mermaid
flowchart LR
    U[usuario] --> C[cliente]
    U --> A[administrador]
    C --> S[simulacion]
    S --> Q[cuota]
    C --> D[deshabilitacion]
    D --> P[apelacion]
    A --> P
    A --> E[actividad_administrativa]
```

Las flechas muestran relaciones de datos de propietario/referencia. No representan herencia C++.

## INSERT: qué hace cada grupo

1. **usuario:** carga 12 cuentas iniciales con perfiles, hashes, creación/acceso y aceptación de versión 1. La aceptación previa es el acuerdo de la semilla; no reemplaza el consentimiento del registro nuevo. Se documenta la estructura, sin copiar contraseñas, hashes ni datos personales.
2. **administrador:** asigna cinco de esas identidades a administración con sus folios iniciales.
3. **cliente:** asigna siete identidades al rol cliente.
4. **deshabilitacion:** carga un episodio inicial por inactividad para demostrar el acceso restringido.
5. **simulacion/cuota:** repite una cabecera de préstamo y sus filas de interés/capital por periodo. El archivo contiene 36 simulaciones y 619 cuotas. Cada grupo usa el ID de su cabecera para todas las cuotas, y el número corre desde el primer pago hasta el plazo.

Los cientos de valores de cuotas son datos, no cientos de algoritmos distintos. Su propósito es reconstruir tablas y practicar historial/comparación. La clave compuesta impide repetir el mismo periodo; la correspondencia entre plazo, número de cuotas y sumas la valida el lector C++.

No hay INSERT inicial de apelaciones ni de actividad: comienzan vacías y se llenan con operaciones reales. Los comentarios sobre PBKDF2 describen la representación de contraseñas, no un procedimiento SQL de cifrado.

## Qué garantiza SQL y qué garantiza C++

El script simplificado define primarias y foráneas, pero no declara UNIQUE de correo/folio ni CHECK para todas las reglas de negocio. Buena parte de las columnas permite NULL. Por eso el servicio comprueba obligatoriedad, rol exclusivo, correos, rangos, mensajes y consistencia.

`GET_LOCK` coordina flujos que comparten el bloqueo; `FOR UPDATE` o `FOR SHARE` protegen lecturas utilizadas dentro de transacciones. Los cambios y su auditoría se confirman juntos. Estas garantías dependen de usar una configuración MySQL con transacciones y bloqueos compatibles; no convierten una edición arbitraria hecha fuera de la aplicación en una operación validada.

La eliminación lógica de administrador/simulación y el cierre fechado de suspensión preservan historial. Cambiar condiciones de una simulación sí reemplaza sus cuotas dentro de una transacción; no debe confundirse con eliminar una simulación desde Historial, que solo la marca.
