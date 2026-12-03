# Acuerdos de trabajo y memoria del proyecto

Actualizado: 30/11/2026. Este documento transmite decisiones y preferencias a una persona o chat que no puede ver la conversación. El punto de entrada es [00_SISTEMA_Y_REQUERIMIENTOS.md](00_SISTEMA_Y_REQUERIMIENTOS.md). No es un permiso para realizar todos los pendientes sin que el usuario pida la siguiente etapa. Las entregas fechadas conservan el historial; sus «próximos módulos» quedan sustituidos por el estado actual de 00 y la última indicación del propietario.

## 1. Cómo colaborar con el propietario

El proyecto es académico de POO y el usuario quiere poder explicar el código ante su profesor. Prefiere claridad, C++/Qt y SQL sencillo, avances entendibles y un acabado profesional. No añadir frameworks, servidores ni complejidad que no resuelvan una necesidad del alcance local.

- Hablar en español, con explicaciones sencillas y ejemplos cuando aclaren conceptos. Distinguir frontend, lógica de interfaz, backend, MySQL Server y Workbench.
- Antes de codificar una pantalla nueva, pensar en su uso: jerarquía, composición, estados, permisos, tamaño mínimo, filtros, vacíos, errores y confirmaciones. «Profesional» significa coherencia y facilidad de uso, no adornar cada elemento.
- Ante una petición de opinión/propuesta o «todavía no hagas nada», responder primero sin modificar. Si autoriza «hazlo», ejecutar el alcance acordado y comprobarlo; no volver a pedir permiso para lo mismo.
- Preguntar antes de elegir una regla funcional importante que no esté definida o cuando dos instrucciones actuales se contradigan. No pedir contexto que ya está en estos documentos/código. Avanzar en lo independiente de la respuesta.
- Mostrar concretamente qué se propone cuando pida opciones; no generar prototipos completamente distintos sin mantener identidad.
- Preservar trabajo del usuario, no sobrescribir cambios ajenos ni reiniciar la BD para facilitar pruebas. No cerrar su aplicación por fuerza para recompilar sin explicarlo.
- Informar brevemente avances durante trabajos largos y al terminar decir qué cambió, qué se comprobó y qué sigue pendiente. No afirmar «100 % terminado» solo porque se ve bien o compila.
- Ahorro de uso: comenzar por 00 y la sección del área afectada; búsquedas acotadas, lecturas por bloques y verificaciones pertinentes. No releer repetidamente toda la historia o el PDF. Usar búsquedas locales antes de preguntar.
- No crear otros chats ni delegar en agentes sin petición o instrucción aplicable. No enviar correos ni mensajes a las personas de los datos iniciales.

### Plan, nivel de Astra y autorización

1. Trabajar por módulos o etapas delimitadas, como lo vaya indicando el propietario. «Qué sigue» o «dame el plan» pide una propuesta; no autoriza codificar el siguiente módulo.
2. Antes de una nueva implementación, confirmar lo comprendido y presentar un plan concreto: objetivo, cambios visibles, comportamiento, validaciones, impacto en datos, comprobaciones y criterio de terminación. Preguntar solo si falta una decisión que afecte realmente al trabajo.
3. Indicar expresamente el nivel de pensamiento de **Astra** recomendado y una razón breve. Los nombres que el usuario tiene disponibles son **mínimo, medio, alto, muy alto, máximo y ultra**. No usar «extra alto». Es una recomendación para que el usuario lo seleccione, no afirmar que el asistente lo cambió.
4. Orientación del asistente: medio para documentación o ajustes acotados; alto para cambios funcionales localizados; muy alto para módulos con interfaz, validaciones, permisos, persistencia o varias pantallas. Máximo/ultra solo si la complejidad lo justifica y explicar por qué. En este chat se recomendó **muy alto** para los módulos integrados y la mejora visual reciente; no es necesario exigir el nivel máximo para todo.
5. Esperar la aprobación cuando el usuario pida revisar el plan primero. «Apruebo», «luz verde», «codifícalo», «realízalo» o «continúa» dentro de un alcance ya aprobado permiten ejecutarlo sin otra ronda de permiso. Respetar exactamente ese plan; las correcciones posteriores del usuario lo ajustan.
6. Después de la autorización, completar el trabajo acordado y los ajustes necesarios para hacerlo funcionar. No volver a responder únicamente con otro plan ni adelantar un módulo distinto. Un módulo puede requerir varias respuestas; no confundir la división del trabajo con una obligación de terminarlo en un solo mensaje.
7. Al terminar, resumir cambios, comprobaciones ejecutadas y pendientes reales. Si el usuario pide posponer pruebas o limitarse a documentación, hacerlo y dejar el punto de continuación por escrito; no presentar las pruebas pospuestas como realizadas.

## 2. Organización documental final: exactamente cinco archivos

| Archivo | Responsabilidad |
|---|---|
| 00_SISTEMA_Y_REQUERIMIENTOS.md | Índice, alcance, estado, decisiones, recorrido y texto íntegro extraído del PDF con sus IDs |
| 01_FRONTEND.md | Identidad, paleta, fondo, componentes, pantallas y regresiones visuales |
| 02_BACKEND_CPP.md | Validaciones, sesiones, permisos, cálculos, seguridad, casos límite y plan de pruebas |
| 03_BASE_DE_DATOS.md | SQL vigente, relaciones, conexión, datos iniciales y operaciones atómicas |
| 04_ACUERDOS_DE_TRABAJO.md | Esta memoria de colaboración, decisiones, dudas y mantenimiento |

Todos viven en `documentacion/`. El propietario pasó de proponer un solo documento a pedir cinco por responsabilidad; **la última decisión son estos cinco**. No crear un README por ventana, duplicar instrucciones en cada carpeta ni añadir un sexto Markdown sin solicitud nueva.
Actualizar cada regla en su documento principal y enlazarla desde los otros. No mantener dos tablas de valores definitivos que discrepen. Las decisiones posteriores del usuario prevalecen; fecha y motivo de cambios sustanciales deben quedar aquí o en 00.

Documentación histórica reemplazada y eliminada tras consolidarla:

| Markdown anterior | Contenido preservado / destino |
|---|---|
| aplicacion-cpp/README.md | Estado del prototipo, ejecución y ventanas en 00/01 |
| aplicacion-cpp/DISENO.md | Identidad, espaciado, estilos y referencia visual en 01 |
| aplicacion-cpp/PENDIENTES_AMORTIZACION.md | Detalle/PDF/compartir historial en 01/02; separar hecho y pendiente |
| aplicacion-cpp/ACUERDOS_BASE_DE_DATOS.md | Acuerdos de migración, folios y credenciales en 02/03 |
| aplicacion-cpp/DATOS_MUESTRA_MIGRACION.md | Inventario de ejemplos, resultados, fotos y límites en 03 |
| aplicacion-cpp/assets/README.md | Rutas, usos y recursos en 01 |
| aplicacion-cpp/assets/GENERACION.md | Criterios para ilustraciones, transparencia y paleta en 01 |
| aplicacion-cpp/assets/GENERACION-ACCESO.md | Persona/documento/círculo, rechazo de contorno blanco en 01 |
| aplicacion-cpp/bd/CONTEXTO_Y_DECISIONES.md | Ocho tablas y simplificaciones vigentes en 03 |
| base-datos/CONTEXTO_Y_DECISIONES.md | Decisiones históricas sustituidas; advertencia sobre SQL antiguo en 00/03 |
| Cascaron/README.md | Boceto HTML histórico separado de aplicación Qt en 00 |

Eliminar esos textos no significa borrar assets, el cascarón, código, SQL, PDF ni builds. El PDF original de requisitos y otros documentos históricos permanecen donde están. La consolidación conserva decisiones vigentes y contexto útil; no recicla reglas descartadas como si siguieran autorizadas.

## 3. Decisiones que no se deben volver a discutir por falta de memoria

### Producto y aspecto

- Nombre FinancionantiMex; «Una forma impresionanti de obtener un préstamo». No corregir la palabra distintiva impresionanti. Corregir solo espacios/ortografía accidental del resto.
- Fondo negro con cinta/halo cobre del login en todos los módulos; letras claras y acentos cobre. La paleta es prioritaria sobre imágenes externas y el antiguo DESIGN.md.
- Logo de moneda/bolsa con cuernos, común a acceso, laterales, ventanas y PDF. Avatar de persona es otra cosa: imagen por defecto cuando no hay foto personal.
- Login/registro conservan el detalle `:)` donde encaje. No restaurar leyendas retiradas del registro para hacer espacio a términos.
- Diseño del frontend aprobado. Al conectar datos se conserva; la autorización posterior para mejorar Actividad, Acerca de, apelaciones, Mi cuenta y aspectos relacionados permite pulir ese alcance manteniendo identidad, reglas y permisos.
- Referencia dashboard inspiró composición; referencia Samsung, tarjetas de ayuda totalmente clicables. No copiar sus marcas ni colores blancos.
- Fotos elegidas por cliente/admin deben verse en sidebar. Saludo usa todos los nombres y omite apellidos; menú de salida dice Cerrar sesión.

### Sistema y permisos

- Simulador educativo local, MXN, cuota fija mensual francesa. No es prestamista ni portal de pagos; no modelar préstamos aprobados, cobros recibidos o transferencias reales.
- 0 % = sin intereses dentro del mismo método. 1 % no significa interés simple; no volver a introducir PrestamoInteresSimple solo para demostrar herencia. Usuario → Cliente/Administrador es una herencia natural para la POO.
- Cinco administradores iniciales, pero sin máximo de cuentas; todos tienen los mismos permisos. No rol superior o superadministrador.
- Registro público solo de clientes. Login usa correo y contraseña; nombre y apellidos separados pertenecen al alta/perfil, no a nuevas credenciales de login.
- Folio complementa credenciales y confirmaciones. Prefijo fijo tres letras + ddMMyy + dos letras + dos números; la comparación de unicidad usa todo el folio. No rotación de letras ni regeneración por cambiar datos.
- Conservar literalmente los cinco folios iniciales, incluso JAR para Christian Jared. No corregir nombres a costa de invalidar folios conocidos.
- Cada modificación administrativa se confirma con el folio de quien tiene la sesión activa. Para consultar fichas de administradores también. Para revelar su folio propio necesita el de un tercero distinto y vigente.
- Nadie puede revelar el folio ajeno. Foto administrativa solo propia. Los demás datos del administrador pueden editarse conforme a permisos iguales; folio nunca editable. Contraseña editable con doble campo y ambos vacíos para conservar.
- No eliminar al administrador en sesión ni al último disponible. Los clientes solo se deshabilitan/reactivan, no se eliminan sus cuentas.
- Activo/inactivo depende de últimos seis meses calendario; deshabilitado es otra condición y bloquea acceso. No autoeliminar ni autosuspender por antigüedad.
- Apelación es la vía interna de revisión: no hay chat, correo de soporte ni mensajería. Aprobación restaura acceso; no inventa login reciente.
- Todos los administradores ven toda Actividad, como consulta; no borran/editan eventos desde la aplicación.
- **Eliminación lógica de simulaciones** es la última decisión expresa, después de considerar borrado físico. Conservar cuotas/relaciones, ocultar de consultas normales. No agregar papelera/restauración sin nueva solicitud.
- Historial es fuente de simulaciones propias del comparador; detalle y PDF usan la misma amortización. No catálogos independientes por ventana en backend final.
- Comparador: carga inicial una vez por sesión; después actualización manual mediante el botón. Sin temporizador ni recarga al guardar o regresar. Nombres sin «#34», «#39» u otros IDs visibles; IDs internos conservados.
- Actualizar se muestra mediante icono, con tooltip y nombre accesible. Enter en el campo de folio equivale a Confirmar y conserva su validación; no convierte Enter de un mensaje multilinea en envío.
- Guardar condiciones + todas las cuotas; al editar, recalcular juntas. No tabla de versión de método ni historial completo de cuotas: actividad guarda resumen del cambio administrativo.

### Datos, validaciones y contraseñas

- Usuario pidió validaciones en C++ y SQL con comandos básicos; no restaurar CHECK/UNIQUE/ENGINE/COLLATE ni las tablas de normalización retiradas. Documentar límites de integridad por acceso directo a SQL sin ocultarlos.
- Base vigente está en aplicacion-cpp/bd/Financionanti.sql, no en base-datos/01_esquema_y_muestras.sql.
- Contraseñas: acuerdo consolidado PBKDF2-HMAC-SHA-256 mediante Qt, explicado en 02. No SHA-256 rápido simple ni cifrado reversible. Los parámetros de implementación recomendados no son texto literal del PDF.
- Proyecto local con MySQL y Workbench; root es el usuario de conexión pedido. La contraseña local se configura privadamente, no en estos archivos ni en CMake.
- Actualización 26/11/2026: el propietario proporcionó las cinco claves administrativas y aceptó las siete propuestas para clientes. Se incluyen solo sus hashes en el SQL; nunca usar el folio como contraseña.
- Conservar datos iniciales/asignaciones SQL y aclarar lo que era muestra de interfaz. Al conectar, eliminar accesos y leyendas demo; no presentar como real actividad administrativa inventada.
- Términos: lectura hasta abajo habilita posibilidad de aceptar, clic prematuro avisa, nunca aceptación automática. Guardar última versión/fecha. Excepción acordada: las 12 cuentas iniciales se consideran ya aceptadas por declaración del propietario.
- Nombre(s), apellido paterno y apellido materno obligatorios, con letras/acentos/espacios y máximo 40 caracteres cada uno, tanto en registro como en edición. Validar también correo, nacimiento y contraseña; rechazar guardar sin cambios y reutilizar la contraseña actual.
- El instalador existente debe quedar listo para abrir y ejecutar completo. Las actualizaciones de semillas se incorporan directamente a sus INSERT, no como UPDATE correctivos al final. Que el propietario haya aceptado recrear su base para aquella instalación no autoriza borrarla automáticamente en tareas posteriores.

## 4. Lecciones de errores visuales anteriores

1. QSS global de desplegables puede modificar marcos de otros widgets. La mejora de filtros terminó afectando login; revisar alcance de selectores y scroll antes de cambiar dimensiones a ciegas.
2. Campos de apellidos en una fila hicieron que correo se encimara y los campos se aplastaran. Solución vigente: filas nativas separadas y scroll propio del registro; no alturas fijas insuficientes en contenedores.
3. Se perdió visualmente la casilla de términos. Ahora necesita indicador definido, marca visible y control de interacción; no basta el texto «He leído…».
4. El menú lateral era toggle independiente y quedaban varias opciones encendidas. El estado activo deriva de la pantalla actual y no se apaga al volver a pulsarla.
5. Los filtros no mostraban todas las opciones. El popup necesita máximo razonable y scroll vertical, navegación de teclado y flechas claras.
6. Etiquetas con fondo negro detrás de filtros rompían la continuidad. Mantenerlas transparentes y controles de igual altura; reacomodar columnas al reducir ancho.
7. Motivo largo de rechazo se desplazaba horizontalmente. Usar QTextEdit y ajuste de palabra, sin barra horizontal; revisar también su visualización después de guardar.
8. Sliders de foto parecían rotos. El recorte necesita escala real y rango de desplazamiento relacionado con el margen disponible; deshabilitar/explicar cuando no hay margen, no mover un valor sin cambiar imagen.
9. Dos iconos de historial parecían estar en columnas distintas. Reservar ancho suficiente de acciones y usar un único contenedor por fila.
10. PDF no se limita a una o dos páginas. Repetir encabezados, paginar, mostrar totales correctos; no reducir meses para ocultar un problema de renderizado.
11. Cambiar una foto/perfil debe refrescar todas sus vistas. Un pixmap nuevo en un diálogo no asegura que sidebar o lista representen al mismo usuario.
12. Compilar o medir widgets offscreen no demuestra que se vean bien. A veces offscreen produjo cuadrados por fuentes: validar ventana real y escalado Windows.
13. Las tarjetas de clientes/administradores deben tener padre desde su creación. Llamar setVisible antes de incorporarlas al layout sin padre produjo una mini ventana blanca transitoria; conservar esa corrección.
14. Un detalle técnico en JSON y párrafos extensos sin jerarquía no ofrecen una lectura cómoda. Usar etiquetas comprensibles, secciones, comparación Antes/Después y fechas/importes formateados, sin interpretar como HTML textos del usuario.
15. Apelaciones no debe reservar grandes zonas negras vacías ni estirar todas las acciones a todo el ancho. Separar suspensión, historial, respuesta y formulario, con controles proporcionados y desplazamiento cuando haga falta.

## 5. Qué se conoce y qué no se debe afirmar

Se revisaron fuentes, SQL, documentación y requisitos suministrados; los módulos acordados ya están integrados con MySQL. Hay evidencia de pruebas por módulo y revisiones visuales, detallada en 02. Las notas antiguas sobre perfiles, apelaciones o actividad temporales describen etapas superadas.
Estado vigente del 30/11/2026: después de reportar sus pruebas manuales y solicitar una entrega documental, el usuario autorizó la revisión final del asistente. Esa revisión ya se completó con la evidencia y límites de 02 y de la última sección de este documento. No atribuir al usuario casos específicos que no describió ni presentar su comprobación como sustituto de las pruebas ejecutadas por el asistente.
No afirmar acceso a conversaciones externas ni al último diagrama completo que no se haya abierto. El diagrama puede necesitar actualización al implementar roles/servicios: el modelo de 02 es una propuesta de organización coherente, no una certificación del PDF .drawio histórico.
El original de requisitos está en Descargas; su texto completo queda en 00. Texto extraído conserva requisitos, pero no toda la maquetación del PDF. Reglas corregidas se indican antes del anexo para no implementar contradicciones accidentalmente.

## 6. Dudas pendientes reales para la futura implementación

No bloquean la entrega de documentación. Preguntar solo cuando afecten la tarea que se vaya a implementar:

| Tema | Qué falta acordar / propuesta claramente identificada |
|---|---|
| Contraseñas iniciales | Resuelto: hashes PBKDF2 directamente en los INSERT; administradores según claves del propietario. |
| Apellidos | Resuelto: paterno y materno obligatorios, tanto en alta como en edición. |
| Nombres cortos de admin | Resuelto en el plan de administradores: rechazar únicamente el alta si no reúne tres letras A–Z normalizadas; clientes y ediciones mantienen sus reglas comunes. |
| Términos en cuentas semilla | Resuelto: el propietario declaró que ya los aceptaron. INSERT con versión 1 y fecha inicial; registro público conserva aceptación manual. |
| Foto máxima | Implementado en el módulo aprobado: hasta 10 MiB, máximo 12000 px por lado y PNG final 512×512. No presentarlo otra vez como decisión pendiente. |
| Textos de apelación/rechazo | Resuelto en el plan aprobado: máximo 2000 caracteres para solicitud y respuesta, con contador y sin aceptar solo espacios. |
| Usuario sin último acceso | Aprobado con el plan del 28/11: Inactivo con «Sin acceso», fechas nulas al final. No fecha inventada. |
| Acceso restringido por suspensión | Flujo integrado: la reactivación no falsea ultimo_acceso; se requiere cerrar sesión y volver a entrar. No añadir otro registro de acceso sin nuevo alcance. |
| Casos extremos de amortización | Resuelto el 26/11: permitir pagos cero por redondeo, ajustar la última cuota para liquidar, nunca generar capital negativo e indicar ajustes visibles. |
| Datos temporales/históricos | Cuentas SQL contienen fechas de acceso anteriores a la fecha común de alta de semilla. Corregir si se exige cronología estricta; no fabricar actividad de respaldo. |
| Auditoría de consultas | La entrega de Actividad es de solo lectura y no genera un evento por consulta. No añadir auditoría de consultas de fichas sin una regla nueva; los cambios administrativos sí se auditan. |

No volver a preguntar si el entorno será local, si todos los administradores ven actividad, si el folio se puede editar, si la foto administrativa puede ser ajena o si borrar simulaciones es físico: ya está resuelto.

## 7. Rutina de entrega para el siguiente programador

1. Leer índice/estado de 00 y sección relevante. Comprobar archivos actuales, ya que pueden cambiar después de 25/11/2026.
2. Delimitar lo pedido: frontend, documentación, SQL o backend. Si solo se pide opinión, no editar.
3. Para una nueva etapa, presentar plan y nivel recomendado según la sección 1. Revisar componentes compartidos antes de crear otro widget o replicar lógica; ya existen sesión por ID, validaciones y motor comunes.
4. Para cada acción anotar entradas, permisos, validación, cambio de datos, auditoría, errores y refresco visual. Mantener transacciones de operaciones relacionadas.
5. Implementar por fases pequeñas comprobables; no reemplazar todo el proyecto ni desarrollar un sitio web paralelo.
6. Probar casos normales, límites, cancelación, permisos y fallo real pertinentes. Para persistencia, cerrar/reabrir y revisar BD; para diseño, ventana real a varios tamaños. Si el propietario pospone las pruebas, registrar qué queda y respetar esa indicación.
7. Actualizar estado y requisitos en estos cinco documentos; quitar «pendiente» solo con evidencia. Escribir cambios en el lugar correcto, no nuevas notas dispersas.
8. Entregar resumen breve, rutas modificadas, comprobaciones y límites reales. Si falta algo externo, decir exactamente qué falta y qué se pudo terminar.

La entrega documental del 25/11/2026 sustituyó once Markdown antiguos por cinco documentos consolidados. En esa entrega no se implementó el backend ni se aplicó el SQL. El alcance de la implementación posterior se detalla al final de este documento.

## Acuerdo adicional: limpieza completa del prototipo

La integración incluye retirar todas las referencias visibles y comportamientos provisionales, incluso mensajes pequeños, tooltips, diálogos y PDF. Aplicar el alcance y los criterios de la sección «Retirada completa del prototipo al integrar el backend» de [01_FRONTEND.md](01_FRONTEND.md). Conservar los avisos informativos propios del simulador y el diseño aprobado. No declarar completada una función únicamente por quitar sus leyendas temporales.


## Alcance autorizado y entregado — 26/11/2026
El usuario autorizó implementar login, registro y cierre de sesión y actualizar el
SQL existente listo para ejecutar completo. No pidió borrar automáticamente su base.
Se conservaron folios, diseño, ocho tablas y datos de préstamos. Se requiere que el
usuario reinstale su base para utilizar los hashes precargados nuevos.
La sesión de clientes deshabilitados ya consulta sus propias apelaciones; el envío
y resolución persistente se dejan para administración, según la delimitación previa.
No extender esta entrega a cálculo, simulaciones o persistencia de perfiles sin
la siguiente indicación. Las claves administrativas no se reproducen en documentación.

## Perfil propio persistente — 26/11/2026
Mi cuenta y la ficha del administrador en sesión guardan datos y foto propios.
Validaciones compartidas: nombre y ambos apellidos obligatorios, letras/espacios y
máximo 40 caracteres; correo válido y único entre todas las cuentas; mayoría de edad;
nueva contraseña de 8–15 caracteres, mayúscula, minúscula, número y símbolo, sin espacios.
Para cambiarla se verifica la contraseña actual y se rechaza reutilizarla. Ambos campos
nuevos vacíos conservan la contraseña. Se rechaza guardar cuando no hay cambios reales.
ServicioAcceso revalida el rol/estado, usa transacción y bloqueo compartido con registro.
Los editores esperan el resultado fuera del hilo gráfico antes de actualizar las vistas.

Foto: se conserva selección/recorte; se limita entrada a 10 MiB y 12000 píxeles por lado,
y se guarda PNG 512×512 en AppDataLocation/fotos. MySQL guarda foto_ruta, no los bytes.
Guardar escribe un archivo nuevo, confirma SQL y retira el anterior solo dentro de la
carpeta gestionada. Fallo SQL retira el nuevo; restablecer guarda NULL. La misma foto
se rechaza. Respaldar base y carpeta de fotos juntas. No se requiere modificar el SQL.
Los cambios propios del administrador registran actividad sin claves, hashes ni folios.
Edición administrativa de terceros, directorio de clientes y sus vistas siguen pendientes.

## Aprobación del simulador — 26/11/2026
El propietario aprobó validación, cálculo, invalidación al editar, guardado transaccional
y pruebas, incluida la política de redondeo extremo. Etapa terminada: calcular/mostrar/
guardar. Próxima etapa: conectar historial, PDF y comparador; no presentar sus muestras
como registros persistidos. Se actualizaron también los límites del editor administrativo
provisional, sin convertir su edición en persistente ni ampliar el alcance a gestión.

## Trabajo por módulos y aprobación de historial — 27/11/2026
El propietario pidió presentar plan y nivel de pensamiento recomendado antes de cada
módulo. Niveles que utiliza: mínimo, medio, alto, muy alto, máximo y ultra. Para historial
se recomendó Astra en muy alto y el propietario dio luz verde para codificar.
Alcance entregado: listado real, búsqueda, orden, actualización, eliminación lógica,
permisos y pruebas. No se adelantó amortización/PDF: su botón queda deshabilitado y
explicado. Próximo módulo propuesto: consulta de cuotas persistidas y exportación PDF;
presentar su plan y recomendación de nivel, y esperar aprobación antes de implementarlo.


## Amortización y PDF entregados — 28/11/2026
Esta entrega sustituye las referencias anteriores a detalle deshabilitado o cálculo de muestras. ServicioAmortizacion consulta condiciones y cuotas persistidas, valida propietario, rol, suspensión, secuencia, capital y saldo final; deriva pagos y saldos sin recalcular intereses. VentanaAmortizacion abre por ID desde historial, muestra primer pago, último pago, totales y fechas reales; actualiza cada cinco segundos y permite reintentar. Si el registro deja de estar disponible limpia la tabla e impide exportar.
El PDF A4 conserva todas las cuotas, 22 por página, encabezados repetidos, numeración y totales finales. Revalida acceso bajo transacción y bloqueos de lectura hasta terminar; QSaveFile confirma el archivo completo sin escritura parcial. Cancelar no crea archivos; reemplazar requiere confirmación. No se modificó el esquema ni la base principal; no es necesario ejecutar Financionanti.sql.
Verificación: PruebasAmortizacion 7 passed/0 failed y PruebasHistorial 6 passed/0 failed en base aislada. Incluye 1, 22, 23, 44, 60 y 480 meses, tasa cero, permisos, cuotas inconsistentes, cancelación y eliminación mientras el detalle está abierto. Se inspeccionaron capturas Qt y PDF renderizados. Próximo módulo pendiente: comparador real; presentar plan y nivel recomendado antes de implementarlo.


## Aprobación del comparador — 28/11/2026
El propietario aprobó el plan del comparador real con Astra en muy alto: catálogo propio, dos IDs distintos, cuotas persistidas, siete conceptos, cuatro criterios con empates, actualización, validaciones y pruebas. Esta entrega sustituye las menciones anteriores al comparador como próximo módulo. La gestión administrativa, apelaciones y actividad siguen pendientes; presentar plan antes de la siguiente implementación.


## Comparador con actualización manual — 28/11/2026
Por indicación del propietario, se retira la revisión cada cinco segundos y las recargas al guardar o regresar al módulo. El catálogo se carga una vez por sesión al abrir el comparador; después solo se renueva con Actualizar. Las opciones se siguen comparando al seleccionarlas, con validación de acceso en cada consulta. Los resultados mostrados permanecen hasta una selección nueva o una actualización manual. Esta decisión sustituye las referencias anteriores a recargas automáticas del comparador.

## Aprobación y alcance de clientes — 28/11/2026
El propietario aprobó directorio, filtros, estados, ficha/edición, gestión de simulaciones, suspensión, auditoría y pruebas con Astra en muy alto. Se implementa sin eliminar cuentas, editar fotos ajenas, reactivar por inactividad ni resolver apelaciones. Se respeta la actualización manual del comparador. Próximo módulo propuesto: gestión de administradores; presentar su plan antes de codificar.
Se resolvió el bloqueo del ejecutable de Qt Creator conservando el anterior como CalculadorPrestamos.pre-clientes-<identificador>.exe dentro de su bin y compilando nuevamente. No se cerró por fuerza ninguna aplicación ni se cambiaron permisos de Windows. Los respaldos permanecen en la carpeta de build, excluida de Git.

## Aprobación y alcance de administradores — 29/11/2026
El propietario autorizó continuar el módulo: altas, consultas, edición propia/ajena, baja lógica, folio fijo y revelación propia con tercero, foto exclusivamente propia, validaciones y auditoría. El requisito de tres letras A–Z normalizables se aplica solo al alta administrativa; la fecha del folio corresponde al nacimiento. No se alteran los cinco folios iniciales. Cambiar contraseña administrativa exige folio y doble campo; la edición del cliente mantiene comprobación de su contraseña actual.
Esta entrega sustituye las referencias históricas a administración de terceros pendiente. No se modifica SQL ni se reinstala la base; no se amplía a apelaciones o pantalla de actividad. Se conserva la actualización exclusivamente manual del comparador después de su carga inicial y los nombres sin ID visible. Próximo módulo propuesto: apelaciones, con Astra en muy alto; presentar plan y esperar aprobación antes de codificarlo.

Cierre verificado: compilación de aplicación y Qt Creator, 8 resultados aprobados de administradores, 5 de regresión seleccionada de acceso/perfil y 8 de clientes, cero fallos. Capturas revisadas y documentación actualizada; detalles de pruebas en 02. El ejecutable de Qt Creator se recompiló sin necesidad de cerrar procesos ni renombrar archivos en esta entrega.

## Aprobación y alcance de apelaciones — 29/11/2026
El propietario aprobó el plan de envío desde la cuenta suspendida, historial propio, panel administrativo real, búsqueda/filtros/contadores, aprobar/rechazar con folio, auditoría, pruebas y documentación; recomendación Astra muy alto. Queda aprobado el límite de 2000 caracteres tanto para mensaje como respuesta. No se admiten mensajes vacíos ni de solo espacios, doble pendiente ni resoluciones repetidas. Tras rechazo puede solicitar de nuevo; aprobación reactiva sin cambiar el último acceso.
Esta entrega sustituye las referencias históricas al envío y resolución pendientes. No incluye consulta de Actividad ni cambia SQL. Próximo módulo propuesto: pantalla de Actividad administrativa, con Astra en muy alto, previa presentación del plan y autorización. Después corresponde la revisión integral final. Se conserva la actualización manual del comparador y la corrección del destello blanco.

Cierre de apelaciones: ocho resultados aprobados en la suite y tres en la comprobación posterior del ajuste de scroll, cero fallos. Se revisaron capturas y se actualizaron los cinco documentos. Qt Creator inicialmente no pudo sustituir el ejecutable abierto; el propietario confirmó que lo cerró y la compilación final fue correcta, sin cerrar procesos por fuerza ni cambiar permisos.

## Alcance de Actividad administrativa — 29/11/2026
Tras proponer Actividad como siguiente módulo con Astra en muy alto, el propietario indicó «Elaboralo :)». Se implementan consulta compartida, filtros administrador/acción/fechas, búsqueda, métricas, paginación de ocho filas y detalle real. No se amplía a edición/borrado de eventos, exportación adicional ni generación de actividad histórica ficticia. Se mantienen los eventos ya escritos atómicamente por los módulos anteriores; no se decide registrar consultas de fichas sin una regla nueva.
Queda pendiente la revisión integral final: presentar su alcance antes de realizarla. La entrega actual comprueba este módulo, sin afirmar que terminó una auditoría completa de todo el sistema. Mantener la actualización manual y los nombres sin IDs visibles del comparador.

Cierre de Actividad: compilación correcta en ambos builds, siete resultados aprobados en la suite y tres en la comprobación posterior de interfaz, cero fallos. Se revisaron capturas y se actualizaron los cinco documentos. No se cambiaron esquema, datos principales ni el comportamiento manual del comparador. Próximo trabajo propuesto: revisión integral final; no darla por realizada con estas pruebas del módulo.

## Mejora visual autorizada y punto de continuación — 30/11/2026

El propietario pidió formato más profesional dentro de los detalles de actividad, las tarjetas de Acerca de, apelaciones y Mi cuenta; también pidió que Enter en el campo de folio confirmara la operación. Se recomendó Astra en **muy alto**. Después autorizó codificar, mejorar otros aspectos visuales relacionados que hicieran falta y representar Actualizar con un icono.

El código contiene esa mejora, descrita en 01. La suite de presentación tuvo seis resultados aprobados y cero fallos, con los avisos de teclado documentados en 02. Se compilaron aplicación y pruebas en `build-codex` y se inspeccionaron algunas capturas; faltaba completar la regresión y comprobar el build habitual de Qt Creator con esta última versión. No presentar como repetidas las suites anteriores de apelaciones/actividad.

**Instrucción de aquella entrega documental, posteriormente sustituida:** informó que ya hizo sus pruebas, pidió dejar para una futura respuesta las comprobaciones restantes del asistente y solicitó actualizar los `.md` con el avance y las indicaciones aprendidas. Aquella respuesta se limitó a los cinco documentos, sin código, compilación, pruebas ni SQL. Su comprobación manual se registra como reporte del usuario, sin inventar casos.

Para continuar en otro chat: leer el estado de 00, esta sección y las comprobaciones pendientes de 02; no empezar de nuevo los módulos concluidos. Conservar plan previo, nivel recomendado con los nombres correctos, autorización persistente, trabajo por etapas y actualización documental. Mantener el trato cercano y las explicaciones claras que han acompañado el proyecto.

## Autorización y cierre de revisión final — 30/11/2026

El propietario preguntó «Ahora si puedes realizar la revisión final de nuestro proyecto?» y después indicó continuar. Esto autorizó la revisión y las correcciones dentro del alcance existente; se recomendó Astra muy alto y se retomó sin pedir nuevamente permiso por cada comprobación. La pausa documental anterior quedó superada.

Resultado: diez suites, 57 casos de prueba y 77 resultados QtTest contando inicio/cierre, cero fallos finales. Se corrigieron la pérdida visual de centavos para números JSON y el desbordamiento de palabras largas de apelación; también se estabilizaron pruebas asíncronas y se aisló una búsqueda de los datos de ejecuciones anteriores. Se revisaron capturas, se compilaron ambos ejecutables y se comprobó QMYSQL desde Qt Creator en la base aislada. Detalle, advertencias y límites en 02.

Lecciones: esperar condiciones reales en pruebas asíncronas en vez de pausas fijas; identificar los datos de cada ejecución sin asumir una base vacía; probar mensajes máximos también sin espacios; no redondear importes antes de aplicar el formato final. Conservar las validaciones y datos originales al corregir presentación.

Estado de continuación: revisión del alcance actual terminada. No iniciar otro módulo ni repetir automáticamente toda la matriz; atender cambios o incidencias nuevas con su plan y nivel recomendado. Mantener estos cinco documentos como memoria y conservar el proyecto anterior como referencia de consulta si el propietario inicia otro en una carpeta distinta.

## Revisión y ajustes con Claude — 02/12/2026

- Los niveles de pensamiento «Astra» de este documento son para Codex. Con Claude se recomienda modelo y esfuerzo de Claude: medio → medium, alto → high, muy alto → xhigh, máximo → max.
- `explicacion-codigo/` es material de referencia y estudio del código; no contradice la regla de cinco documentos principales.
- El propietario decidió dejar sin cambios el nombre con paréntesis de la simulación semilla 36.
- Se retiraron los valores de muestra del perfil y se permitió volver a guardar un cálculo cuya simulación se eliminó desde Historial. Evidencia en 02.

### Pulido visual A/B/C — 02/12/2026

- El propietario aprobó las tres fases («Si, ejecuta todo») con esfuerzo alto de Claude. Se conservó la paleta oscura/cobre: no se añadió modo claro.
- Antes de la fase C se guardó el estado A+B en `build-revision-claude/antes-fase-c.patch` y `build-revision-claude/antes-fase-c/`, ignorados por git, para poder volver si la fase C no convence (procedimiento en 01).
- Se respetó el contrato de 01 «aprobar primario, rechazar secundario»: Rechazar no usa el estilo de peligro.
- Lecciones nuevas:
  - Esperar a que Qt recalcule el layout antes de capturar: una captura inmediata mostró un distintivo cortado que no existía.
  - En las líneas compactas con varias instrucciones, un comentario `//` anula el resto de la línea; usar `/* */`.
  - La jerarquía de botones se marca con una propiedad (`rol`), no con `objectName`, porque las pruebas buscan por nombre.
  - Los cambios de QSS del registro se limitan a `registroContenido`, siguiendo la lección 1.
- Pendiente para el propietario: revisar la fase C en su equipo, recompilar el build de Qt Creator y decidir si se conserva. Evidencia en 02.
- El propietario revisó la fase C y la conservó («Bien, esta perfecto»).

### Mi cuenta y detalle de Acerca de — 02/12/2026

- El propietario aprobó todo el plan, incluido el resumen de actividad opcional («Si, incluye todo todo»), con esfuerzo alto de Claude. Diseño y procedimiento para revertir en 01; evidencia en 02.
- Respaldo previo en `build-revision-claude/antes-cuenta-ayuda.patch` y `build-revision-claude/antes-cuenta-ayuda/`, ignorados por git.
- Se mantuvieron estos acuerdos:
  - El texto educativo no cambió.
  - Los apellidos van en fichas separadas.
  - Los estilos nuevos usan `objectName` exclusivos (lección 1).
  - Las pruebas siguen encontrando un solo «Volver a los temas» y las 8 tarjetas `topicCard`. Las tarjetas de fuentes usan `fuenteCard` para no alterar ese conteo.
- Lecciones nuevas:
  - Un `QWidget` contenedor sin nombre hereda el fondo `#08090c` de la regla global `QWidget`. Las rejillas nuevas se nombran (`rejillaAdaptable`, `cuerpoTema`) y se declaran transparentes.
  - Si un artículo tiene ancho máximo dentro de un `QHBoxLayout`, hay que añadir un estiramiento final para que no quede centrado.
  - `sed -i` en Git Bash convierte CRLF a LF: en archivos CRLF se edita con Python o con la herramienta de edición.
- Pendiente para el propietario: revisar Mi cuenta y Acerca de en su equipo y recompilar el build de Qt Creator.

### Fichas y editores de personas — 03/12/2026

- El propietario aprobó las tres fases propuestas («Si, ejecuta todas las propuestas») con esfuerzo alto de Claude. Diseño y procedimiento para revertir en 01; evidencia en 02.
- Respaldo previo en `build-revision-claude/antes-fichas-editores.patch` y `build-revision-claude/antes-fichas-editores/`, ignorados por git.
- Decisión actualizada: la nota «Déjala vacía para conservar la actual» ya no se repite en cada campo; aparece una vez en la sección de contraseña.
- La sección de contraseña plegable quedó como opción para después; no se implementó.
- Se mantuvieron:
  - los apellidos en filas separadas;
  - los `objectName` que usan las pruebas;
  - el contrato de botones: principal para guardar o editar y peligro para deshabilitar.
- Lecciones nuevas:
  - Un `QLabel` vacío sigue ocupando una línea en un layout. `MensajeDialogo` informa tamaño cero mientras no tiene texto.
  - Las barras invertidas de una expresión regular pueden perder su escape al pasar por un script; esas líneas se editan con la herramienta de edición.
- Pendiente para el propietario: revisar los cinco diálogos en su equipo y recompilar el build de Qt Creator.
