# Backend C++ — contrato de implementación y validación

Consolidación: 25/11/2026. Actualizado: 30/11/2026. Alcance local, no API web. Referencias: [00](00_SISTEMA_Y_REQUERIMIENTOS.md), [frontend](01_FRONTEND.md), [SQL](03_BASE_DE_DATOS.md), [acuerdos](04_ACUERDOS_DE_TRABAJO.md).
Este archivo distingue el contrato de las entregas documentadas al final. Acceso, perfil propio, simulador, historial, amortización/PDF, comparador, gestión de clientes/administradores, apelaciones y actividad están integrados. La revisión final autorizada el 30/11/2026 está completada con la evidencia y límites de la última sección. Las correcciones aprobadas en 00 prevalecen sobre el texto original del PDF.

## 1. Organización de código propuesta

Mantener pantallas Qt existentes y extraer gradualmente la lógica de negocio de lambdas y headers. Separar:
- Modelos/datos: Usuario, Cliente, Administrador, Simulacion, Cuota, Deshabilitacion, Apelacion y ActividadAdministrativa. Usuario concentra datos comunes; Cliente y Administrador pueden heredar de Usuario para cumplir el enfoque POO. No inventar atributos exclusivos de Cliente: su identidad y sus relaciones ya lo distinguen.
- CalculadoraPrestamos: único motor de cuota fija; sin dependencia de widgets o SQL.
- Validaciones: reglas compartidas para alta y edición, usadas también fuera del formulario.
- ServicioAutenticacion/Sesion: credenciales, rol, estado, último acceso y autorización.
- Servicios de usuarios, simulaciones y administración: coordinan permisos, validación y transacciones.
- Repositorios Qt SQL: consultas preparadas. ConexionBD/configuración local no debe almacenar credenciales de clientes.
- ExportadorPDF o función extraída: recibe los mismos datos usados por la vista.

No es obligatorio crear una clase por cada nombre anterior. Elegir una organización clara para explicar en clase, sin frameworks adicionales, arquitectura distribuida ni abstracciones innecesarias. Métodos propuestos: registrarCliente, iniciarSesion, validarFolioSesion, calcular, guardarSimulacion, listarHistorial, eliminarSimulacion, editarSimulacion, resolverApelacion, actualizarPerfil y guardarFoto. Cada operación devuelve éxito/datos o error comprensible, nunca éxito tras fallar SQL.

### Guía para adaptar el diagrama de clases

Es una propuesta para el diagrama futuro, no clases ya implementadas con estos nombres. Los modelos no deben ejecutar SQL por cada getter ni encargarse de dibujar ventanas.

| Clase / componente | Datos propios principales | Responsabilidad o métodos propuestos |
|---|---|---|
| Usuario, base | id, nombre, apellidoPaterno, apellidoMaterno, correo, nacimiento, fotoRuta, creadoEn, ultimoAcceso | nombreCompleto(), nombresParaSaludo(); los datos de contraseña se reservan al servicio/repositorio, nunca al modelo que pinta tarjetas |
| Cliente : Usuario | Su identidad de cliente; relaciones con simulaciones y suspensiones | Identificar al propietario; estado calculado a partir de acceso/suspensión, no atributo fijo duplicado |
| Administrador : Usuario | folio inmutable, eliminadoEn | Identificar capacidades del rol; no getter público de folio usado por todas las vistas |
| Simulacion | id, clienteId, nombre, monto, tasaAnual, meses, moneda, fechas, cuotas | Representar condiciones/resultados y totales derivados |
| Cuota | numero, interes, abonoCapital; saldos/pago en vista derivada | Representar un periodo, no recibir un pago real |
| CalculadoraPrestamos | Sin sesión ni widgets | validarCondiciones(), calcular(), generarAmortizacion() |
| Historial / servicio de simulaciones | Repositorio + sesión | guardar(), buscar(), consultarDetalle(), eliminarLogicamente() |
| Comparador | Dos simulaciones vigentes diferentes | comparar(), detectarEmpates(); no propietario independiente de los préstamos |
| Deshabilitacion / Apelacion | IDs, fechas, motivo/mensaje, estado de resolución | Representar episodio y solicitud; servicio administrativo aplica cambios autorizados |
| ActividadAdministrativa | Actor, autorizador opcional, acción, objetivo, antes/después, fecha | Evento histórico sin métodos de edición/borrado para el usuario |
| ExportadorPDF | Datos de simulación y amortización consultados | exportar(); no requiere tabla Constancia ni PDF guardado en BD |

Herencia: flecha con triángulo hueco desde Cliente/Administrador apuntando a Usuario. Asociación: Cliente tiene muchas Simulacion. Composición: Simulacion contiene sus Cuota (rombo lleno junto a Simulacion); borrar lógicamente no destruye físicamente esos objetos persistidos. Dependencia: Calculadora/Comparador/Exportador usan simulaciones y cuotas, no heredan de ellas. Historial es una vista/servicio del conjunto del propietario, no otra copia de todos sus registros.
En UML, `+` público es parte de la interfaz invocable; `-` privado queda dentro de la clase; `#` protegido puede usarse por la clase y sus derivadas. Preferir datos privados y métodos públicos controlados; no hacer todos los atributos protegidos solo por existir herencia. Si se destruyen derivados a través de Usuario, diseñar destructor virtual. No inventar una jerarquía de tipos de interés para justificar polimorfismo.

## 2. Sesión y autorización transversal

Sesión mínima: usuarioId, rol, autenticación completada, modo operativo o restringido por suspensión. No usar nombre, correo, posición de una lista o folio como ID interno estable. No guardar contraseña ni folio de sesión en texto para compararlos eternamente.

- Antes de cada operación de negocio, comprobar sesión, rol y estado vigente. Ocultar un botón no es autorización.
- Cliente: consultar, comparar, exportar y eliminar solo registros cuyo cliente_id coincida con usuarioId y eliminada_en sea NULL.
- Administrador no eliminado: consultar clientes y gestionar sus simulaciones/cuentas; gestionar administradores; resolver apelaciones y ver toda la actividad.
- Revalidar permisos/estado antes de escribir; una ventana abierta no autoriza para siempre.
- Folio de sesión para operaciones administrativas que modifican otra cuenta; ver fichas y editar la cuenta propia no lo piden. Cancelar/folio inválido no produce cambios ni evento de éxito.
- Revelar el propio folio exige un código enviado al correo de la cuenta. No hay forma de revelar el de otra persona.
- La foto administrativa se cambia solo por el propietario activo; la foto de un cliente solo por ese cliente.
- Al salir, invalidar sesión y datos visibles de la cuenta anterior; no reutilizar modelos del usuario previo. Reabrir o volver atrás no recupera autorización.
- Uso local significa una aplicación/BD en el equipo; no da protección contra quien controla Windows o accede como root. El folio es una comprobación adicional acordada, no autenticación multifactor independiente.

## 3. Contraseñas: acuerdo definitivo

**PBKDF2-HMAC-SHA-256 mediante QPasswordDigestor::deriveKeyPbkdf2**, incluido en Qt Network. No requiere internet ni una biblioteca externa de hashing. Agregar Network en CMake junto a Widgets y Sql al implementar. No usar PBKDF1, SHA-256 simple ni cifrado reversible para contraseñas. El SHA-256 de las ediciones temporales actuales debe reemplazarse.

Formato propuesto autocontenido en password_hash (VARCHAR(255)):
`pbkdf2-sha256$600000$SAL_BASE64$RESULTADO_BASE64`.
Parámetros de partida: sal aleatoria criptográfica de 16 bytes, 600000 iteraciones, salida 32 bytes. Generar sal nueva en cada alta/cambio, incluso si dos usuarios usan la misma contraseña. QRandomGenerator::system permite obtener bytes del generador del sistema; no usar rand, fecha, nombre ni folio como sal.

Registro/cambio: validar contraseña y confirmación → generar sal → derivar con Qt → serializar algoritmo/parámetros/sal/hash → guardar. Login: parsear con límites, validar formato/longitudes, derivar con la sal y parámetros almacenados y comparar el resultado. Contraseña nunca se recupera; solo se verifica. No eliminar espacios ni cambiar mayúsculas de la contraseña antes de derivarla.
Ejemplo orientativo de llamada: `QPasswordDigestor::deriveKeyPbkdf2(QCryptographicHash::Sha256, clave.toUtf8(), sal, 600000, 32)`; no es todo el flujo de autenticación.
Hash NULL, vacío o formato inválido: cuenta sin credencial válida, jamás aceptar entrada vacía ni asumir clave predeterminada. No convertir un hash SHA-256 viejo a PBKDF2 como si fuera la contraseña; establecer una clave válida nuevamente.
Comparación del resultado: utilizar una rutina revisada que no revele el primer byte diferente; no improvisar algoritmos criptográficos. Evitar registrar contraseña, hash o sal junto a credenciales en logs. Medir coste para que no congele la interfaz; si se usa worker, Qt SQL mantiene conexiones por hilo, no compartir QSqlDatabase entre ellos.
No debilitar iteraciones solo por parecer muchas: Qt hace el trabajo internamente. Si se cambia parámetro, documentar y conservarlo en cada hash para verificar los existentes.
Fuentes técnicas: [Qt QPasswordDigestor](https://doc.qt.io/qt-6/qpassworddigestor.html) y [OWASP Password Storage](https://cheatsheetseries.owasp.org/cheatsheets/Password_Storage_Cheat_Sheet.html). Esta elección reemplaza la propuesta anterior de Argon2id por simplicidad de integración y explicación académica.

## 4. Validaciones comunes de cuentas

| Dato | Regla y tratamiento |
|---|---|
| Nombre(s)/apellidos | Letras Unicode y espacios; admitir acentos y ñ. Rechazar números, guiones y signos conforme RN-08. Recortar espacios externos y normalizar espacios internos; no convertir a ASCII el nombre visible. |
| Longitudes | No sobrepasar SQL: nombres 120, cada apellido 80, correo 254. El PDF no fija mínimo 3 para nombres: no generalizar la validación temporal de EditarPerfil. |
| Campos obligatorios | Nombre, apellido paterno y apellido materno son obligatorios por confirmación expresa del propietario. La regla se comparte entre alta y edición. |
| Correo | Formato válido, sin espacios exteriores, no duplicado entre clientes y administradores. Política propuesta comparar sin distinguir mayúsculas, también al editar excluyendo el ID propio. Una regex no verifica propiedad o entrega; desde el 09/12/2026 el registro comprueba el correo con un código (ver el final). |
| Nacimiento | Fecha válida, no futura, al menos 18 años cumplidos usando fecha local; aplicar en alta y edición. Documentar y probar cumpleaños y 29 de febrero. No guardar edad. |
| Contraseña | 8–15 caracteres, al menos mayúscula, minúscula, número y carácter especial (RN-10/RF-19). No recortar ni alterar. Confirmación exacta. Política implementada: símbolo no alfanumérico ni marca combinante; se rechazan espacios y caracteres no imprimibles. |
| Edición sin clave | Ambos campos de clave vacíos conserva hash actual. Uno lleno o distintos → error. Nunca borrar el hash por dejar campos vacíos. |
| Unicidad | Backend comprueba correo/folio; no confiar en índices UNIQUE porque usuario pidió SQL sin ellos. Resolver dentro de operación serializada/transacción en la aplicación local. No prometer unicidad frente a escritores SQL externos. |

Normalización de búsqueda es distinta a almacenamiento: buscar «lopez» puede encontrar López, pero no quitar acentos del dato guardado. Definir de forma consistente conteo de caracteres Unicode; los límites son caracteres, no bytes UTF-8.

## 5. Login, registro y términos (RF-01–24)

### Login
1. Leer correo y clave; si faltan, mostrar error sin ir al panel.
2. Buscar usuario con parámetros; validar hash. Mensaje uniforme «Correo o contraseña incorrectos» para credenciales inválidas.
3. Determinar exactamente un rol. Rechazar rol ambiguo/inexistente o administrador eliminado.
4. Cliente: si suspensión abierta, sesión limitada a sus apelaciones; no usar clientes[0]. Si habilitado, establecer sesión operativa y actualizar ultimo_acceso.
5. Administrador: después de contraseña válida, pedir SU folio; uno de otro administrador no sirve aunque sea válido. Cancelar mantiene login. Solo al superar ambos establecer sesión y último acceso.
6. Cargar foto/nombres/datos por ID. Credenciales de una persona no deben abrir modelos estáticos de otra.

Último acceso representa sesión operativa exitosa; propuesta no actualizarlo por un intento denegado ni por una sesión restringida de apelaciones, para no convertir actividad restringida en reactivación. Esta precisión completa RF-11 y debe quedar consistente en pruebas.

### Registro público
Validar todos los campos anteriores y aceptación. Crear usuario + cliente en una transacción. Guardar PBKDF2, versión actual de términos y fecha/hora real de aceptación. La confirmación de contraseña no se almacena. No crear Administrador desde este flujo.
Tras éxito, mantener la navegación aprobada al inicio con sesión real (alta fallida no emite inicioSolicitado). Actualizar ultimo_acceso si se inicia sesión automáticamente. Repetir clic mientras se guarda no crea dos cuentas. Errores preservan los campos no sensibles para corregirlos.

### Aceptación
Fuente de texto actual TerminosRegistro.h, v1 de 17/11/2026. Una constante compartida debe identificar la misma versión en UI y BD. Abrir modal no cuenta como aceptación; llegar al final habilita retorno, pero la casilla la marca el usuario. Pulsarla antes debe advertir sin marcar y también funcionar con barra espaciadora. Crear cuenta comprueba flag de recorrido + casilla, además de controles visibles.
Al cerrar antes del final no habilitar. Si el contenido cabe entero, está visible completo y se puede habilitar. No usar temporizador que marque aceptación sin acción. Reiniciar flags para nueva alta/cambio de versión. El almacenamiento solo conserva la última versión y fecha: no hay tabla histórica de aceptaciones.
Por instrucción posterior del propietario, las 12 semillas tienen aceptación inicial de versión 1 en sus INSERT. No se les pide aceptarla al iniciar. Las nuevas cuentas la aceptan manualmente al registrarse.

Contenido aprobado que debe preservarse al integrar: naturaleza informativa; cuenta personal y mayoría de edad; datos veraces; prohibición de contenido obsceno, amenazas, discriminación, suplantación y usos ilícitos; acceso administrativo a datos/simulaciones; edición/eliminación administrativa justificada y registrada; suspensión y apelación; inactividad sin bloqueo automático; privacidad; PDF sin carácter contractual; actividad accesible a todos los administradores y actualización de términos. No agregar un chat de soporte. Los PDF ya descargados no desaparecen al eliminar lógicamente el registro. El texto existente menciona un aviso de privacidad independiente: dicho aviso no está implementado ni redactado aquí y no debe darse por cubierto con la casilla de términos.

## 6. Simulador y motor (RF-25–38, RN-12–23)

### Entradas definitivas
- Nombre 1–50 caracteres tras trim; letras Unicode/acento, números, espacio y `_`. Sin saltos de línea ni solo espacios. Se permiten nombres repetidos: identificar siempre por ID.
- Monto numérico finito de 1.00 a 10000000.00 MXN, hasta dos decimales.
- Tasa nominal anual de 0.00 a 200.00 %, hasta dos decimales. 12 significa 12 %, no 0.12. No CAT ni tasa efectiva.
- Plazo entero entre 1 y 480 meses. No aceptar decimales redondeándolos silenciosamente.
- Validar también llamadas directas al servicio, no solo spinboxes. Rechazar NaN/infinito/desbordamientos, campos vacíos y formato ambiguo. Definir parseo español mexicano y evitar convertir entrada inválida a cero.
- Límites actuales mayores en PanelPrincipal y editor administrativo deben cambiar conjuntamente. SQL DECIMAL más amplio no autoriza saltarse la regla.

### Cálculo único
P = monto; n = meses; r = tasa anual en porcentaje / 1200.
Si r = 0: cuota teórica = P / n.
Si r > 0: cuota teórica = P*r / (1-(1+r)^(-n)).
Para tasas pequeñas utilizar una expresión numéricamente estable o probar cancelación con long double; no aplicar la rama de tasa cero a tasas positivas arbitrariamente.
Redondear cuota regular a centavos. Cada periodo: interés = redondeo(saldo inicial*r); capital = cuota regular - interés, limitado al saldo restante; pago = capital + interés. En el último periodo, capital = saldo restante y pago = interés + capital, para cerrar exactamente.
Guardar importes definitivos en centavos enteros o una representación decimal acordada; no acumular dinero en double sin una política de redondeo central. El código existente usa std::round, útil como referencia, no prueba de robustez en todo el dominio.
Cuota guarda interés y capital. Reconstruir saldo inicial desde P menos capital anterior, saldo final y pago; obtener totales sumando. No almacenar otras copias para cada pantalla. Mismo resultado para simulador, edición admin, historial, comparador y PDF.
Invariantes: n cuotas consecutivas; pago = interés+capital; saldo final = inicial-capital; siguiente inicial = anterior final; sum(capital)=P; último saldo=0; sum(pagos)=P+sum(intereses). No sumar saldos como totales.
Para montos diminutos/plazos largos (p.ej. 1 MXN/480, tasa 0), el redondeo puede dar cuotas regulares 0 y liquidación final distinta. No dividir por cero ni rechazar silenciosamente un extremo permitido: aplicar la política aprobada el 26/11: permitir pagos cero, indicar el último pago y comprobar las invariantes; explicar ajuste final. También verificar que redondeo no produzca capital negativo para tasa alta/plazo largo.

### Calcular y guardar
Calcular valida y construye un resultado asociado a una copia exacta de entradas. Cambiar nombre/monto/tasa/plazo invalida resultado para guardar; mostrar «Vuelve a calcular antes de guardar». Calcular otra vez actualiza resumen y todas las filas, no solo etiquetas.
Guardar requiere cliente habilitado y resultado válido actualizado. Transacción: insertar simulacion con propietario de sesión, condiciones y timestamps reales; insertar todas las cuotas; validar invariantes; commit. Fallo → rollback, no simulaciones sin cuotas ni duplicados por doble clic. Después actualizar historial y selectores del comparador desde repositorio.
Los valores fijos y botones Próximamente se retiran solo al conectar este flujo.

## 7. Historial, detalle, PDF y comparador (RF-39–60)

Historial: cargar solo propietario, eliminada_en NULL. Buscar nombre sin diferenciar acentos/mayúsculas en UI o SQL según política; orden numérico real, conteo coherente. Tabla/acciones transportan ID estable, no índice de fila que cambie al ordenar.
Detalle: volver a comprobar propiedad/estado y consultar condiciones + cuotas persistidas. No generar nuevas cuotas cada vez ocultando inconsistencias guardadas. Mostrar fecha de guardado real y fecha de emisión separadas.
PDF: diálogo de ruta, cancelar sin archivo; validar escritura, extensión .pdf, error de permisos/espacio y fallo parcial; no mostrar éxito sin terminar. Multipágina con cabecera y número; tabla completa hasta 480 periodos, totales solo al final y no sumar saldos. No limitar pagos a una página. Mantener mismo resultado de centavos. No necesita tabla PDF ni BLOB SQL.
Eliminar cliente: confirmar nombre, validar propietario, hacer UPDATE eliminada_en + actualizada_en. Conservar cuotas; ocultar en todas las listas, búsqueda y comparador. Repetir petición sobre eliminado no produce otro borrado. Ventanas de detalle ya abiertas deben detectar que fue eliminado o cerrarse; no exportar desde un acceso normal obsoleto. No papelera/restauración.

Comparador lee exactamente la fuente del historial. Opciones por ID distinto (no por nombre distinto), con al menos dos registros vivos. Nombre escrito es búsqueda, no una nueva simulación: seleccionar coincidencia real; texto sin selección no habilita comparación. Si hay nombres duplicados, distinguir con monto/plazo/ID o fecha en lista, sin exponer datos ajenos.
Conforme RF-52, informar cuando no hay coincidencias o el texto contiene caracteres no permitidos por RN-12; no convertir un texto arbitrario en una selección válida ni generar un préstamo nuevo a partir de una búsqueda.
Comparar al seleccionar ambas opciones; no botón adicional. Filas: monto, tasa, meses, primer pago, último pago, intereses y total. Comparar menor primer pago, intereses totales, total y plazo separadamente; empates exactos según centavos, sin ganador arbitrario. Si todos iguales, mensaje explícito. Diferentes montos generan advertencia de contexto, no prohibición nueva. Al borrar/editar un registro recargar opciones y resultados, sin usar catálogo precargado.

## 8. Mi cuenta y fotos (RF-61–76)

Leer perfil por sesión. Actualización parcial conserva campos no cambiados. Aplicar mismas validaciones de alta salvo contraseña vacía conservada y unicidad de correo excluyendo ID propio. Actualizar nombres visibles, saludo solo Nombre(s), correo y fecha en todas las vistas relevantes. No cambiar usuarioId ni rol desde perfil. Cancelar no modifica modelo ni archivos.

Foto: seleccionar local con QImageReader, comprobar que es decodificable, formatos soportados PNG/JPG/JPEG/WEBP/BMP, dimensión actual máxima 12000 por lado. Reducir original de trabajo a 2048, recorte cuadrado final 512; conservar el algoritmo de preview del frontend. No confiar solo en extensión; no aceptar rutas como SQL sin verificar propiedad. Propuesta adicional pendiente: limitar archivo a 10 MiB y establecer máximo de píxeles antes de decodificar.
Guardar únicamente al confirmar; restaurar default implica foto_ruta NULL tras guardar. Usar ruta gestionada bajo datos de la aplicación (QStandardPaths::AppDataLocation), nunca depender de Descargas o ruta original. ID/nombre generado para archivo, no texto introducido. Escribir nuevo archivo temporal y validar antes de actualizar BD; si falla SQL retirar el nuevo archivo, si commit retirar el anterior de forma controlada. No borrar un archivo fuera del directorio de fotos.
No hay transacción única SQL+filesystem: prever compensación. Foto circular es máscara de visualización, guardar PNG cuadrado. Con esquema actual se conserva recorte final, no original ni posiciones editables; RF-70 se satisface en el resultado. Reabrir editor puede partir del recorte final. Conservar ajustes exactos/original requeriría ampliar esquema: no implementarlo sin necesidad.

## 9. Clientes y ficha administrativa (RF-77–98)

Listar clientes con foto, nombre completo, correo, nacimiento, último acceso, estado y count de simulaciones NO eliminadas. Buscar por nombre/correo; ordenar A–Z/Z–A, último acceso reciente/antiguo y cantidad asc/desc. Estado Todos/Activo/Inactivo/Deshabilitado; simulaciones Todas/Con/Sin. Limpiar restablece búsqueda vacía, todos y A–Z. Orden estable con ID para desempatar; fecha NULL como «Sin acceso», propuesta ubicarla al final del orden de acceso.
Estado: suspensión abierta prevalece. Si no la hay, ultimo_acceso en últimos seis meses inclusive → Activo; anterior → Inactivo. Usuario sin acceso: propuesta Inactivo con «Sin acceso». No calcular seis meses como 180 días; usar meses calendario y regla uniforme.
Ficha muestra datos y simulaciones por ID; admin no puede cambiar foto del cliente ni eliminar su cuenta.
Deshabilitar: motivo predefinido Inactividad/Uso inapropiado; confirmar folio sesión; comprobar que no exista episodio abierto; transacción insertar episodio + actividad. No inventar bloqueo automático por seis meses: solo clasificación hasta decisión administrativa. Cuenta ya deshabilitada → mensaje claro/acción inhabilitada.
Editar simulación: mismas reglas 1–50/monto/tasa/plazo; folio sesión; consultar anterior, recalcular motor único, actualizar condiciones, reemplazar cuotas y registrar antes/después dentro de una transacción. No guardar cuotas viejas con condiciones nuevas. Antes/después incluye condiciones y resultados relevantes, sin credenciales. Conservar simulacion.id y cliente_id.
Eliminar simulación: folio propio + confirmación, UPDATE eliminada_en y evento en transacción. No DELETE físico. No registrar la operación si cancela o falla. Puede operar sobre cuentas deshabilitadas en su función administrativa, sin habilitarlas implícitamente.
Moderación: las condiciones de uso permiten revisar contenido ofensivo/ilícito. No crear un filtro automático arbitrario de palabras ni inferir ilegalidad por una palabra. El admin toma la decisión y queda motivo/descripcion. Incorporar campo de motivo cuando se necesite justificar; no confundirlo con RN-12 de caracteres permitidos.

## 10. Administradores (RF-99–125)

Listados excluyen eliminado_en no NULL; mostrar sesión propia y rol igual para todos. Buscar nombre/correo, IDs estables, sin folios en tarjetas.
Consultar ficha propia o ajena no pide folio. Muestra datos, contraseña protegida y folio reservado. Prohibir revelar otro folio mediante cambio de ID.
Alta: nombre(s), dos apellidos, correo, nacimiento, clave y confirmación. Validadores comunes + autorización del actor. Transacción usuario + administrador + actividad. Generar folio solo una vez y entregarlo después de commit; copia seleccionable, no publicación general. Dar a conocer datos de acceso no significa guardar contraseña legible.
Algoritmo folio: normalizar Nombre(s) a letras A–Z (quitar diacríticos, espacios para prefijo), tomar primeras tres; + fecha ddMMyy + dos letras A–Z aleatorias + dos dígitos 0–9, incluidos ceros iniciales. Longitud 13; patrón ^[A-Z]{3}[0-9]{6}[A-Z]{2}[0-9]{2}$. Verificar folio completo, reintentar sufijo con límite/error claro si no consigue uno. Un prefijo repetido NO es colisión. RN-37 corregida; no desplazar prefijos.
Nombre normalizado de menos de tres letras no genera prefijo: el plan administrativo aprobado exige al menos tres letras A–Z únicamente al crear un administrador. Nunca rellenarlo inventando letras. No aplicar esta limitación a clientes ni a la edición de un administrador con folio ya asignado. La fecha ddMMyy corresponde al nacimiento.
Edición ajena: folio de la sesión. Edición propia: sin folio, pero cambiar la contraseña pide la actual. Mismas validaciones; confirmar nueva contraseña, ambos vacíos conserva. Folio nunca editable ni regenerado; foto exclusivamente propia. Registrar cambio de contraseña como hecho, SIN valores de clave/hash; folio tampoco va a auditoría.
Eliminación lógica: no eliminar a sí mismo ni al último administrador no eliminado. Revalidar conteo dentro de la operación, marcar eliminado_en y registrar evento. Conservar usuario y relaciones; no permitir nuevo login/revelación/autorización con administrador eliminado.
Revelar propio folio: código enviado al correo guardado, de un solo uso. Actor=propietario activo; el registro no incluye el folio. No agregar un botón para ver folios de terceros. No guardar confirmación como permiso reutilizable para futuras acciones.
Funciona también si queda un solo administrador (decisión del 10/12/2026; antes lo autorizaba otro administrador).

## 11. Apelaciones (RF-126–142)

Cliente restringido se identifica con credenciales válidas; muestra nombre, motivo y fecha real de episodio abierto, su historial de solicitudes y respuestas. Texto claro indicando la suspensión y botón de apelar. No hay chat ni canal externo de contacto implementado.
Enviar: mensaje no vacío tras trim; límite aprobado de 2000 caracteres. Una pendiente por cliente en total, no por pantalla; verificar episodio actual, no resuelto y propiedad. Insertar en transacción, impedir doble envío; error si otra pendiente ya existe. Tras rechazo puede enviar una nueva: no sobrescribir anterior. Estados canónicos sugeridos PENDIENTE/APROBADA/RECHAZADA, traducidos en UI.
Administración: contadores por estado, buscar nombre/correo, filtros, ordenar fechas y tarjetas con mensaje/respuesta ajustados. Solo actuar sobre pendiente y episodio abierto vigente.
Rechazo: motivo obligatorio (límite aprobado de 2000 caracteres), folio sesión; guardar estado, respuesta, resuelta_en, resuelta_por y auditoría juntos. Suspensión queda abierta.
Aprobación: folio sesión; guardar estado aprobado/resolución, cerrar episodio con reactivada_en y registrar auditoría juntos. No falsear ultimo_acceso. Cuenta recupera acceso y puede seguir Inactiva hasta login válido. Evitar dos resoluciones por doble clic o ventana obsoleta.
Cancelar motivo/folio no cambia estado. Respuesta legible para el cliente en siguiente consulta/login restringido. Refrescar contadores y fichas después de commit.

## 12. Actividad administrativa (RF-143–156)

Evento real de cada alta/edición/eliminación administrativa, suspensión, aprobación/rechazo, cambio de contraseña/foto y revelación autorizada. Según RN-51/48, propuesta registrar también consultas protegidas de fichas; no registrar cada tecla o navegación.
Actor y autorizador IDs, acción, entidad, entidad_id, descripcion y timestamp. antes/despues como JSON serializado dentro de TEXT o formato estable legible; son instantáneas históricas, no acceso al estado actual. Sin contraseñas, hashes, folios o datos confidenciales innecesarios.
Actividad debe persistir en la MISMA transacción de los cambios que describe; si el evento falla, no declarar el cambio auditado. No interfaz de edición/borrado de actividad. Todos los administradores no eliminados tienen acceso.
Un actor eliminado sigue siendo identificable por su usuario conservado. Nombres pueden consultarse por JOIN; si se requiere nombre histórico exacto, incluirlo en la instantánea del evento, no confundir con nombre actual.
Búsqueda por actor, cliente, simulación o descripción. Conservar identificadores/descripciones del objetivo aun si fue ocultado lógicamente. No truncar injustificadamente textos en detalle.
Filtros administrador, acción y fechas: desde <= hasta. Incluir todo el último día (>= inicio y < día siguiente a hasta), no hasta 00:00 del día final. Limpiar vuelve a 30 días y todos. Las métricas usan el mismo conjunto filtrado, no solo la página: acciones, administradores distintos, apelaciones resueltas. PDF «participaciones» se interpreta como administradores participantes según frontend; no confundir con total de eventos.
Paginación actual 8 filas: ORDER BY creada_en DESC,id DESC, LIMIT y OFFSET validados. Reiniciar página al cambiar filtros; ajustar si disminuyen resultados. Cero resultados muestra ceros, sin página negativa ni siguiente activo.

## 13. SQL, atomicidad y errores (RNF-01)

Usar QSqlQuery::prepare y bindValue; nunca concatenar nombre, correo, folio, mensaje o contraseña en SQL. ORDER BY solo selecciona de una lista fija de expresiones autorizadas; no enlazar directamente una cadena de usuario como identificador. Parámetros también en filtros; escapar comodines si la búsqueda se define literal.
Conexión local configurada fuera del código/versionado; errores comprensibles, sin mostrar contraseña de root ni consultas con datos sensibles. Si falla conectar, no caer silenciosamente al modo demo.
Transacciones para alta, cambio de perfil+auditoría cuando aplica, guardar/recalcular simulación+cuotas, suspensión+evento, resolución+reactivación+evento y borrados lógicos+evento. Verificar cada exec, commit y rollback. Deshabilitar botón mientras procesa para no duplicar acciones; rollback también por excepción.
El usuario pidió esquema sin UNIQUE/CHECK/DEFAULT/índices auxiliares. Por tanto comprobar duplicados en backend y serializar escrituras. Conexiones externas a la aplicación pueden saltarse esas reglas; documentar esta limitación del alcance local, no afirmar garantías que SQL no impone.

## 14. Plan de entrega y pruebas

Las fases siguientes describen el orden de implementación seguido; no son módulos todavía por iniciar. Los servicios están integrados. La revisión final, aplazada durante la entrega documental, se completó tras la autorización posterior del propietario; consultar la última sección. La matriz es un contrato de aceptación, no un registro de ejecuciones.

Fase 1: conectar QMYSQL en base nueva de pruebas; validar esquema, FK e inserts; ninguna cuenta accede con hash NULL.
Fase 2: PBKDF2, validadores, bootstrap de contraseñas, registro/login/rol/folio/estado/salir; aceptar términos sin falsear datos iniciales.
Fase 3: perfiles y fotos persistentes; nombres compuestos y actualizaciones parciales.
Fase 4: motor, cálculo e invalidación, guardar, historial, PDF, comparador único.
Fase 5: servicios administrativos, episodios y apelaciones, auditoría real.
Fase 6: retirar constantes de prototipo, leyendas, catálogos paralelos y accesos demo; actualizar Acerca de; revisar UI y reiniciar aplicación para comprobar persistencia.

| Prueba | Resultado esperado |
|---|---|
| Correo repetido entre roles o edición ajena | Rechazado, sin cambios parciales |
| 17 años / cumple 18 hoy / fecha futura / fecha inválida | Solo mayoría de edad y fecha válida se admite |
| Claves 7/8/15/16, falta cada categoría, confirmación distinta | Límites PDF; campos vacíos en edición conservan hash |
| Misma clave en dos cuentas | Hash serializado diferente por sal, ambos verifican |
| Hash NULL/corrupto, contraseña errónea | Login denegado; no navegación directa |
| Folio ajeno durante login o modificación | Denegado, sin eventos de éxito |
| Términos arriba/abajo/cerrar/clic prematuro/espacio | Advertencia o habilitación correctas, nunca autocheck |
| Cambiar entradas tras calcular | Guardar bloqueado hasta recalcular |
| Monto 0.99/1/10 millones/exceso; tasa negativa/0/200/exceso; meses 0/1/480/481/fracción | Límites iguales en servicio y UI |
| 12000,0 %,3 meses | 4000 por pago; capital total 12000; interés0; saldo0 |
| 150000,15.5 %,60 meses | Referencia semilla: cuota3607.98, última3607.86, interés66478.68, total216478.68 |
| Monto pequeño, tasa alta, plazo máximo, tasa casi0 | Sin negativos/NaN; invariantes y redondeo explicado |
| Guardado falla en una cuota o auditoría | Rollback total |
| Dos clientes, ID de simulación manipulado | No acceder/comparar/eliminar/exportar registro ajeno |
| Borrado lógico | Sigue en BD y cuotas; desaparece de consultas normales incluso tras reiniciar |
| Opciones mismo ID / nombres iguales distinto ID / empate / monto distinto | Regla por ID; empate/aviso coherentes |
| PDF 1/22/23/60/480 pagos; cancelar/error escritura | Completo, paginado, sin éxito falso ni recortes |
| Suspender, una apelación, segundo envío, rechazar, nueva, aprobar | Restricciones y episodios consistentes |
| Editar foto ajena / revelar folio ajeno / eliminar sesión o último admin | Denegado |
| Registro de acciones con cambio clave/folio | No filtra valores sensibles |
| Salir y entrar como otro usuario | Ningún perfil/dato/autorización heredados |
| Inyección en búsquedas y textos SQL | Tratada como dato; sin ejecutar instrucciones |
| MySQL caído y reabrir aplicación | Error claro; no pérdida silenciosa ni retorno a muestras |

Los límites ya implementados de foto y mensajes se describen en sus entregas; no volver a presentarlos como decisiones abiertas. Las cuentas semilla ya tienen términos aceptados por decisión del propietario. Atribuir cada resultado a la suite y versión verificadas; la matriz por sí sola no acredita una ejecución.

## Acuerdo adicional: limpieza completa del prototipo

La integración incluye retirar todas las referencias visibles y comportamientos provisionales, incluso mensajes pequeños, tooltips, diálogos y PDF. Aplicar el alcance y los criterios de la sección «Retirada completa del prototipo al integrar el backend» de [01_FRONTEND.md](01_FRONTEND.md). Conservar los avisos informativos propios del simulador y el diseño aprobado. No declarar completada una función únicamente por quitar sus leyendas temporales.


## Implementación de acceso — 26/11/2026
- Acceso.h/.cpp: DatosRegistro, Sesion (ID, rol, identidad, suspensión),
  ResultadoAcceso, Validaciones, Claves y ServicioAcceso.
- Hash: PBKDF2-HMAC-SHA-256, 600000 iteraciones, sal de 16 bytes del generador
  del sistema y salida de 32 bytes. Verificación de formato y longitudes; comparación
  de todos los bytes sin salida temprana. Formatos desconocidos/NULL se rechazan.
- Las operaciones usan prepare/bindValue. Registro guarda usuario/cliente/términos
  y último acceso en una transacción. Un bloqueo nombrado MySQL (GET_LOCK por base)
  serializa altas entre procesos cooperantes; no protege contra SQL externo arbitrario.
- Login devuelve requiereFolio sin sesión tras verificar un administrador. Al enviar
  el folio vuelve a verificar las credenciales y el rol vigente. Solo después se
  actualiza último acceso. Una cuenta con ambos roles, sin rol o administrador
  eliminado se rechaza. La suspensión no cambia último acceso operativo.
- TareaAcceso ejecuta SQL y PBKDF2 en QtConcurrent con una ConexionBD propia del
  hilo. QFutureWatcher entrega el resultado a la ventana; los widgets nunca se
  manipulan desde el trabajador. Al terminar la app se espera a los trabajos.
- VentanaAcceso crea un panel nuevo por sesión y lo retira al salir. El panel cliente
  recibe su identidad real; la sesión administrativa usa ID y valida el folio en BD.
  Los cambios de perfil/gestión siguen temporales y no cambian claves persistidas.
- No se implementó un servicio web ni una jerarquía artificial de tipos de interés.

Pruebas automatizadas: pruebas/PruebasAcceso.cpp, activadas por PROBAR_ACCESO=ON.
Se ejecutan únicamente en financionantimex_pruebas_acceso_20261126, con configuración
FINANCIONANTI_CONFIG y claves de prueba locales excluidas de Git. Necesitan instalación
fresca del SQL para la suite completa. Cubren las 12 claves, reglas de campos, salts,
errores de folio, suspensión, duplicados, rollback forzado mediante trigger de prueba,
roles inválidos, persistencia entre conexiones, términos y navegación/cierre.
Los triggers y cambios de diagnóstico pertenecen exclusivamente a esa base de pruebas,
no al instalador entregado ni a la base real.

Resultado comprobado el 26/11/2026: ocho casos de la suite y un caso adicional del
diálogo administrativo pasaron sin fallos (más inicialización y cierre de QtTest).
El caso adicional verifica cancelar, rechazar folio incorrecto y acceder como Pedro
con su propio folio, sin actualizar último acceso en los intentos incompletos.
Se revisaron capturas de ventanas reales de login, registro, acceso restringido y
panel administrativo. Los informes y capturas quedan en build-codex, fuera de Git.

Validación de correo: regla compartida en Validaciones::correo, aplicada antes del
registro y al abandonar el campo. Comprueba formato, longitudes total/local/dominio
y conserva la comprobación de duplicados en MySQL. No verifica propiedad del buzón.

Registro: nombre(s), apellido paterno y apellido materno admiten hasta 40 caracteres
por campo. Los campos impiden introducir números y símbolos; permiten letras Unicode
(incluidas ñ y vocales acentuadas) y espacios. El servicio también comprueba el límite
y rechaza campos vacíos o compuestos únicamente por espacios.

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

Verificación: perfilPersistente, editorPerfilYFotoAdmin y validaciones pasaron en
la base aislada; incluyen escritura/lectura entre conexiones, claves, duplicados,
no-op, foto/restauración y auditoría administrativa. Editor probado en ventana real.

## Motor y guardado entregados — 26/11/2026
MotorPrestamo recibe texto estricto o CondicionesPrestamo tipadas. Nombres 1–50,
monto 100–1000000000 centavos, tasa 0–20000 centésimas de punto y meses 1–480.
La captura admite dígitos ASCII y punto decimal con hasta dos decimales; rechaza
comas, exponentes, NaN, infinitos, signos y exceso de precisión. No redondea entradas.

Cuota teórica con long double, log1p/expm1 para estabilidad; cuota regular redondeada
al centavo. Interés mensual exacto en enteros: (saldoCentavos*tasaCentesimas+60000)/120000.
La división entera implementa mitad hacia arriba. Capital acotado entre cero y saldo;
última cuota paga todo el saldo restante más interés. Se mantienen todos los periodos,
incluso si hay pagos cero. Si el interés superara la cuota regular por redondeo, el
pago cubre ese interés sin capital negativo y se informa. Se muestra el último pago.
Todos los saldos, capitales, pagos, intereses y acumulados usan qint64 en centavos.

ServicioSimulaciones recalcula al guardar desde las condiciones validadas; el cliente
no suministra cuotas editables. Revalida ID/rol y ausencia de suspensión en transacción,
inserta simulacion y sus cuotas y confirma solo después de completar todas. SQL enlazado;
DECIMAL recibe cadenas exactas con punto. No cambia ultimo_acceso. La interfaz usa una
conexión propia del trabajador, bloquea doble clic y conserva la última condición guardada.
No es una deduplicación global: nombres repetidos e iguales condiciones en otra sesión
siguen permitidos. Ante pérdida de confirmación del commit se avisa comprobar el registro.

PruebasSimulador: entradas inválidas, extremos tipados, ejemplos de referencia, 180
combinaciones de monto/tasa/plazo con invariantes de saldo y sumas, persistencia desde
otra conexión, rechazo de rol/suspensión, rollback por trigger que falla en la segunda
cuota y prueba de ventana real con cambio de condiciones y doble clic. Cuatro casos
más inicialización/cierre: 6 passed, 0 failed. El target requiere PROBAR_ACCESO=ON y
FINANCIONANTI_CONFIG apuntando a la base aislada financionantimex_pruebas_acceso_20261126.
La integración del motor en historial/PDF/comparador se realizará en su próxima etapa.

## Servicio de historial entregado — 27/11/2026
ServicioHistorial::listar/eliminar reciben la sesión autenticada; solo eliminar recibe
un ID de simulación. Dentro de transacción se revalidan rol exclusivo de cliente y
suspensión vigente. Las consultas filtran cliente_id y eliminada_en IS NULL. El UPDATE
incluye ID, propietario y estado; exige una fila afectada. No revela datos de terceros.
Actualiza eliminada_en y actualizada_en, sin tocar creada_en, usuario ni cuota.
La lista posterior se lee dentro de la misma transacción y se devuelve solo tras commit.
No se utiliza DELETE. Un fallo revierte la operación; repetir un borrado ya hecho falla.

La vista usa QtConcurrent/QFutureWatcher y una ConexionBD creada dentro del trabajador.
No comparte la conexión SQL entre hilos. Un contador de revisión descarta respuestas
obsoletas y vuelve a cargar si hay otra solicitud pendiente. Cambiar de cuenta borra
la lista y la búsqueda. El ID estable y desempate por ID evitan confusiones al ordenar.
Montos se leen en centavos enteros; tasas en diezmilésimas para conservar el DECIMAL
existente. El filtrado de nombres ocurre en memoria, sin concatenar búsquedas a SQL.
PanelPrincipal emite simulacionGuardada tras commit para refrescar el historial.

PruebasHistorial (PROBAR_ACCESO=ON): cuatro casos más inicialización/cierre, 6 passed,
0 failed. Comprueba aislamiento de cuentas, rol/suspensión, conservación de cuotas,
fechas de eliminación y persistencia desde otra conexión; búsqueda, orden, cancelación,
doble clic, fallo SQL mediante trigger temporal, error/reintento de conexión, respuestas
obsoletas y actualización automática tras guardar/entrar. Solo opera en la base aislada
financionantimex_pruebas_acceso_20261126. Capturas e informe quedan en build-codex.


## Amortización y PDF entregados — 28/11/2026
Esta entrega sustituye las referencias anteriores a detalle deshabilitado o cálculo de muestras. ServicioAmortizacion consulta condiciones y cuotas persistidas, valida propietario, rol, suspensión, secuencia, capital y saldo final; deriva pagos y saldos sin recalcular intereses. VentanaAmortizacion abre por ID desde historial, muestra primer pago, último pago, totales y fechas reales; actualiza cada cinco segundos y permite reintentar. Si el registro deja de estar disponible limpia la tabla e impide exportar.
El PDF A4 conserva todas las cuotas, 22 por página, encabezados repetidos, numeración y totales finales. Revalida acceso bajo transacción y bloqueos de lectura hasta terminar; QSaveFile confirma el archivo completo sin escritura parcial. Cancelar no crea archivos; reemplazar requiere confirmación. No se modificó el esquema ni la base principal; no es necesario ejecutar Financionanti.sql.
Verificación: PruebasAmortizacion 7 passed/0 failed y PruebasHistorial 6 passed/0 failed en base aislada. Incluye 1, 22, 23, 44, 60 y 480 meses, tasa cero, permisos, cuotas inconsistentes, cancelación y eliminación mientras el detalle está abierto. Se inspeccionaron capturas Qt y PDF renderizados. Próximo módulo pendiente: comparador real; presentar plan y nivel recomendado antes de implementarlo.


## Servicio de comparación — 28/11/2026
ServicioComparador::comparar recibe sesión y dos IDs distintos. Abre una transacción de lectura, consulta ambos en orden de ID con el lector privado de ServicioAmortizacion y libera bloqueos por rollback. Reutiliza validación de propietario, rol, suspensión e integridad sin recalcular cuotas. Si falla una lectura no devuelve resultados parciales. Importes y diferencias usan centavos enteros; tasas conservan la precisión SQL.
ComparadorSimulaciones ejecuta una sola tarea a la vez con conexión propia por trabajador. Cada cambio incrementa una revisión; las respuestas obsoletas se descartan antes de pintar. Una recarga pendiente tiene prioridad sobre la comparación. PanelPrincipal recarga al entrar y tras simulacionGuardada.

Validación de esta entrega: PruebasComparador 7 passed, PruebasHistorial 6 passed y PruebasAmortizacion 7 passed; cero fallos. Incluyen inicialización y cierre de cada suite. Comparador cubre permisos, suspensión, cuotas guardadas sin recálculo, integridad, extremos a 480 meses, empates, búsquedas, IDs con nombres repetidos, cambios rápidos, estados vacíos, error/reintento, eliminación y guardado/navegación. Compilación correcta en build-codex y build de Qt Creator. Informes y capturas auxiliares en build-codex, excluido de Git.


## Comparador con actualización manual — 28/11/2026
Por indicación del propietario, se retira la revisión cada cinco segundos y las recargas al guardar o regresar al módulo. El catálogo se carga una vez por sesión al abrir el comparador; después solo se renueva con Actualizar. Las opciones se siguen comparando al seleccionarlas, con validación de acceso en cada consulta. Los resultados mostrados permanecen hasta una selección nueva o una actualización manual. Esta decisión sustituye las referencias anteriores a recargas automáticas del comparador.

## ServicioClientes — 28/11/2026
listar, consultar, editarPerfil, deshabilitar, editarSimulacion y eliminarSimulacion usan conexiones del trabajador y transacciones. Se revalida el administrador no eliminado, rol exclusivo y folio de su sesión (salvo listar y consultar). Cliente objetivo se comprueba por ID y rol exclusivo. Los privilegios no se simulan creando una sesión de cliente: leerGuardada es un lector privado de ServicioAmortizacion que solo usa el servicio después de autorizar al administrador. Permite gestionar simulaciones de clientes suspendidos sin reactivarlos.
Operaciones comparten GET_LOCK de registro/perfil para serializar validación de correos y escrituras locales. Se bloquean actor, cliente, suspensión y simulaciones/cuotas pertinentes. El folio no se conserva como autorización para acciones futuras. Perfil y simulaciones tienen una huella opaca del estado leído para rechazar ventanas obsoletas; no se expone el hash de contraseña al widget.
Perfil normaliza nombres/correo, rechaza correo duplicado, cambios vacíos y nueva clave igual a la actual; PBKDF2 compartido. El administrador confirma con su folio, sin pedir la contraseña del cliente. No altera foto, último acceso, aceptación de términos ni rol. Estado: suspensión abierta prevalece; último acceso desde seis meses calendario inclusive significa Activo; NULL significa Inactivo / Sin acceso.
Recálculo conserva simulacion.id, cliente_id y creada_en. Actualiza condiciones, sustituye cuotas completas, verifica integridad y audita antes/después en una transacción. Eliminación lógica conserva cuotas. Suspensión solo acepta Inactividad o Uso inapropiado y rechaza episodios duplicados. Actividad se confirma junto al cambio o todo se revierte. JSON incluye condiciones y cuotas para cambios de simulación; contraseñas solo como indicador de cambio, sin claves/hashes/folios. Consultas de fichas no generan eventos de modificación.

Verificación de clientes: PruebasClientes 8 passed / 0 failed (incluidos inicio/cierre), historial 6/6, comparador 7/7 y amortización 7/7. Se verificaron persistencia desde otra conexión, permisos, validaciones, contraseña igual, protección de datos de auditoría, cuotas hasta 480, rechazo de ediciones obsoletas, rollback por fallos inyectados en cuota/actividad, suspensión, filtros y acciones reales de los cuatro diálogos. La base principal no se modificó durante las pruebas.

## ServicioAdministradores — 29/11/2026
listar, consultar, crear, editar, eliminar y revelarPropio revalidan la sesión, rol exclusivo y baja lógica. Los cambios en otras cuentas exigen folio propio; revelarPropio no recibe ID objetivo y exige el código del correo. Se usa el mismo GET_LOCK de registro/perfil/clientes, transacciones y bloqueos de filas. El correo es único entre todas las cuentas, incluidas las bajas; el folio completo también se contrasta con administradores eliminados. Cien intentos de sufijo como máximo, sin modificar prefijos históricos.
Edición verifica una huella del perfil y hash leídos al abrir la ficha; rechaza datos obsoletos, ausencia de cambios y reutilización de contraseña. Contraseñas con PBKDF2 compartido; foto y folio no se cambian desde el editor. ServicioAcceso::actualizarPerfil queda limitado a clientes para que ninguna ruta antigua omita la autorización administrativa. guardarFoto admite únicamente foto propia y conserva la compensación de archivos ante fallo SQL.
Alta, edición, baja y revelación confirman su evento en la misma transacción; si falla la actividad se revierte toda la operación. No se entregan folios antes del commit. Eventos guardan actor, entidad, antes/después y autorizador cuando procede, sin claves, hashes ni folios. Baja mantiene usuario e historial; cada operación posterior rechaza administradores eliminados. Las consultas normales no entregan credenciales. Nuevos administradores no reciben aceptación ficticia de términos: los campos permanecen NULL; se conserva la excepción de las doce semillas y la aceptación manual del registro público.

Verificación del 29/11/2026: PruebasAdministradores 8 passed/0 failed; regresiones seleccionadas de PruebasAcceso (folioCancelacionYAccesoAdmin, perfilPersistente, editorPerfilYFotoAdmin) 5 passed/0 failed; PruebasClientes 8 passed/0 failed. Totales de QtTest incluyen inicialización y cierre. No se ejecutó la aserción de conteos de instalación de PruebasAcceso sobre la base reutilizada. Se cubrieron altas, edición, bajas, sesiones inválidas, cambios obsoletos, folios, foto, cancelación, error/reintento y rollback por fallo de auditoría. Folio propio se rechaza también ante duplicados introducidos fuera de la aplicación.
Compilación correcta en build-codex y build/Desktop_Qt_6_12_0_MinGW_64_bit_Debug. Informes resultado-administradores.txt, resultado-acceso-admins.txt y resultado-clientes.txt en build-codex, excluido de Git.

## ServicioApelaciones — 29/11/2026
listar devuelve todas las solicitudes al administrador vigente, y exclusivamente las propias al cliente. La cuenta se revalida en MySQL por ID y especialización exclusiva; el administrador eliminado no puede consultar ni resolver. Los clientes conservan solo su acceso restringido hasta volver a autenticarse tras la reactivación.
enviar exige sesión de cliente restringida, mensaje válido de hasta 2000 caracteres y el ID de suspensión mostrado. Se comprueba en la base que sea el único episodio abierto y que no exista otra solicitud pendiente del mismo cliente, incluso de un episodio previo. Una solicitud rechazada permanece en el historial y permite otra nueva. GET_LOCK compartido con registro/perfil/administración y bloqueos de filas serializan estos flujos entre conexiones de la aplicación.
resolver revalida el folio propio, la huella de los datos consultados, estado PENDIENTE y episodio abierto vigente. La respuesta es obligatoria; al aprobar la interfaz propone un texto editable. Guarda estado, respuesta, fecha y responsable; aprobar además cierra deshabilitacion. Resolución y actividad se confirman en una sola transacción: fallar auditoría revierte ambas. No actualiza ultimo_acceso. Rechaza resoluciones repetidas, fichas obsoletas, roles ambiguos y episodios/pendientes inconsistentes. No repara datos alterados manualmente ni reactiva una suspensión posterior usando una apelación antigua.
La huella incluye solicitud, estado, fechas, episodio y responsable; no contiene credenciales. Actividad registra actor, acción, entidad/ID, cliente, episodio, estado anterior/nuevo y respuesta, sin folios ni contraseñas. Enviar como cliente crea apelacion, no una actividad administrativa con actor ficticio. Las conexiones nacen y mueren en cada trabajador; la interfaz espera el resultado sin bloquear el hilo gráfico.

Verificación de apelaciones — 29/11/2026: PruebasApelaciones, 8 passed / 0 failed, incluyendo inicialización y cierre. Cubre validación de texto, permisos y propiedad, pendiente única, rechazo/reenvío/aprobación, último acceso conservado, consultas obsoletas, episodio posterior, rollback forzado por fallo de auditoría, envíos y resoluciones simultáneos en conexiones independientes, cancelación, filtros, error/reintento y recorridos Qt de ambos roles. Se comprobó también login restringido, ausencia de módulos operativos, cierre de sesión y reingreso al simulador tras aprobación.
El ajuste final de desplazamiento de la pantalla restringida se volvió a comprobar con loginRestringidoYReingreso: 3 passed / 0 failed (incluye inicialización/cierre), sin la advertencia anterior de geometría. Compilación correcta en build-codex y en el build habitual de Qt Creator. Informes resultado-apelaciones.txt y resultado-apelaciones-login.txt dentro de build-codex, excluido de Git. No se modificó la base principal ni se ejecutó Financionanti.sql.

## ServicioActividad — 29/11/2026
consultar y detalle son operaciones de solo lectura. Revalidan administrador vigente, rol exclusivo y sesión no restringida en cada llamada, con bloqueo compartido de la fila del administrador. Catálogos, métricas y página se consultan en una misma transacción de lectura; no hay INSERT/UPDATE/DELETE de actividad ni un evento por consultar el historial.
La búsqueda usa LOCATE parametrizado: % y _ son texto literal, no comodines. Abarca nombres/correos de actor y objetivo, simulación, descripción y código de acción. Filtros por ID del actor y código de acción; fechas >= inicio de Desde y < inicio del día posterior a Hasta. Desde <= Hasta, búsqueda hasta 200 caracteres y página no negativa. COUNT total, COUNT DISTINCT del ID de actor y suma de APROBAR_APELACION/RECHAZAR_APELACION usan el mismo WHERE que los registros. ORDER BY creada_en DESC,id DESC; LIMIT 8, OFFSET validado. Página solicitada fuera de rango se ajusta a la última; vacío retorna página cero y métricas cero.
Actores y objetivos se resuelven por JOIN sin excluir bajas lógicas. Los nombres identificativos son los actuales; antes/después permanecen como instantáneas guardadas, no se recomputan. Detalle se vuelve a consultar por ID y revalida acceso antes de entregarlo. Las instantáneas JSON se presentan con sangría y una lista de campos permitidos, aplicada recursivamente: datos de perfil, cambios de estado, condiciones/cuotas, respuesta y marcadores de cambio. Se omiten campos ajenos al contrato, claves, hashes y folios. JSON inválido se sustituye por un aviso; NULL/vacío indica ausencia de instantánea. Ampliar la lista explícitamente si un nuevo servicio añade campos legítimos. Descripción y respuestas son textos de negocio, nunca se interpretan como HTML.
La interfaz usa conexión por trabajador, espera breve de 200 ms al editar filtros, una consulta a la vez y número de versión para descartar respuestas antiguas. Filtros siguen disponibles durante la consulta; cambiar uno limpia la tabla vieja y reinicia página. Actualizar conserva filtros/página, Limpiar vuelve a todos y desde hace 30 días. Errores limpian resultados y métricas y admiten reintento. El QTimer solo agrupa cambios de controles: no hay actualización periódica.

Verificación de Actividad — 29/11/2026: PruebasActividad 7 passed / 0 failed (incluye inicio/cierre). Cobertura: roles y bajas, consulta sin escrituras, fechas desde medianoche hasta 23:59:59, exclusión del día posterior, orden estable, tres páginas, ajuste de página fuera de rango, métricas globales, actores con nombre idéntico, búsqueda literal con %/_ e intento de inyección, objetivos eliminados lógicamente, campos sensibles anidados omitidos, JSON inválido y acciones desconocidas. Interfaz cubre filtros rápidos, detalle real, vacíos, fechas invertidas, limpiar y error/reintento.
Tras el ajuste final de estilo y ayuda se repitió interfazFiltrosDetalleYError: 3 passed / 0 failed. Aplicación compilada en build-codex y en el build habitual de Qt Creator. Informes resultado-actividad.txt y resultado-actividad-interfaz.txt en build-codex. Pruebas sobre base aislada; no se ejecutó SQL contra la base principal ni se reinstaló el esquema.

## Presentación y teclado — estado documentado el 30/11/2026

El último cambio es de presentación y manejo de teclado; mantiene los servicios, permisos y transacciones existentes.

- `Presentacion.h`: `usarIconoActualizar` conserva el botón y su señal, sustituye el texto visible por un icono y añade tooltip/nombre accesible. `confirmarConEnter` instala un filtro en el campo de folio: consume Return/Enter, ignora la repetición automática y solo activa un botón habilitado. Los campos multilinea no reciben ese filtro.
- `DocumentoLectura`: contenido de ayuda con estilo común y altura ajustada al documento; el desplazamiento pertenece a la página exterior. No se usa para interpretar mensajes de clientes.
- `DetalleActividad.h`: transforma las instantáneas permitidas del servicio en campos comprensibles y una comparación Antes/Después; omite filas iguales, formatea valores y conserva las cuotas registradas. Si no hay campos comparables muestra una explicación. Escapa descripción, valores y nombres antes de generar HTML.
- `ServicioActividad` conserva su lista de campos permitidos y el filtrado recursivo de datos sensibles. El JSON sigue siendo el formato interno de las instantáneas; la interfaz ya no lo presenta directamente con sangría. No añadir claves, hashes o folios al detalle para enriquecer su formato.
- Se agregó el ejecutable de prueba `PruebasPresentacion` bajo la opción existente `PROBAR_ACCESO`. La prueba de resolución de apelaciones también se adaptó para confirmar desde el campo de folio con Enter; esa versión aún requiere ejecución.

### Evidencia disponible antes de posponer las pruebas

| Comprobación | Resultado y límite |
|---|---|
| Compilación en `build-codex` | Se compilaron la aplicación, `PruebasPresentacion` y `PruebasApelaciones` con los cambios recientes. Compilar una prueba no equivale a ejecutarla. |
| `PruebasPresentacion` | **6 passed / 0 failed**, incluidos inicio y cierre: icono/accesibilidad, Enter sin doble activación, mensajes multilinea, formato/escape de actividad, navegación por ayuda/perfil y confirmación de folio en clientes/administradores. |
| Avisos de QtTest | Cuatro avisos `Keyboard event not accepted by receiving widget` en `folioEnModulos`, sin aserciones fallidas. Revisar al retomar; no describir la ejecución como libre de advertencias. |
| Capturas nativas | Inspección parcial descrita en 01; no acredita todavía el nuevo diseño de todos los diálogos ni todos los escalados. |
| Pruebas del propietario | El 30/11/2026 informó que ya probó y que aparentemente está terminado. No especificó casos ni resultados individuales. |

Informe existente: `build-codex/resultado-presentacion.txt`. La suite exige `financionantimex_pruebas_acceso_20261126` y consulta cuentas de prueba para las fichas; no modifica la base principal. Los resultados anteriores de Apelaciones y Actividad siguen siendo evidencia de aquellas entregas, no de todos los cambios visuales posteriores.

### Comprobaciones pendientes para una futura respuesta

Por instrucción del propietario, el 30/11/2026 se detuvo la continuación de pruebas para documentar. No se ejecutaron nuevas pruebas ni compilaciones durante esta actualización de los Markdown.

1. Ejecutar la versión actual de `PruebasApelaciones`, incluida confirmación mediante Enter, rechazo/reenvío/aprobación y acceso restringido desde login. Inspeccionar ambos roles, respuesta, vacío y mensaje largo con el diseño nuevo.
2. Recompilar y ejecutar la comprobación pertinente de interfaz de `PruebasActividad`: apertura del diálogo real, permisos, vacíos y errores. Revisar textos largos y todas las cuotas sin truncamiento; la prueba aislada del formateador no sustituye ese recorrido.
3. Completar la revisión de Acerca de y del editor de Mi cuenta, y la regresión pertinente de edición/foto/validaciones. Mantener nombres y apellidos obligatorios hasta 40 caracteres, correo, nacimiento, contraseña distinta y rechazo de guardado sin cambios.
4. Verificar los iconos de actualización en las siete vistas y las entradas de folio afectadas, con foco, tooltip, bloqueo durante operación y Enter. Confirmar que la política manual del comparador se conserva.
5. Comprobar el ejecutable del build habitual de Qt Creator con los últimos cambios. No se ha acreditado aquí una nueva compilación de ese build para esta mejora; no confundirla con la compilación correcta de la entrega anterior. Si el usuario lo tiene abierto, solicitar que lo cierre antes de sustituirlo, sin finalizar su proceso por fuerza.
6. Informar resultados y corregir los defectos comprobados dentro del alcance autorizado. Para una revisión integral más amplia, delimitar el plan y el nivel recomendado con el usuario; no declarar todo el sistema certificado a partir de una sola suite.

Ejecutar pruebas de persistencia únicamente en la base aislada y comprobar su identidad antes de escribir. La base de pruebas reutilizada contiene registros de suites anteriores: las aserciones de conteos de instalación requieren una instalación aislada apropiada, no borrar la base principal para hacerlas pasar.

## Revisión final completada — 30/11/2026

El propietario autorizó retomar la revisión final; se recomendó Astra muy alto. Se revisaron las comprobaciones aplazadas, se compilaron las suites actuales y se ejecutaron secuencialmente sobre `financionantimex_pruebas_acceso_20261126`. Se corrigieron los defectos encontrados y se repitieron las comprobaciones afectadas.

### Resultados finales

| Suite | Casos de prueba | Resultados QtTest, incluyendo inicio/cierre | Fallos finales |
|---|---:|---:|---:|
| Acceso, registro y perfil | 10 | 12 | 0 |
| Simulador | 4 | 6 | 0 |
| Historial | 4 | 6 | 0 |
| Amortización y PDF | 5 | 7 | 0 |
| Comparador | 5 | 7 | 0 |
| Clientes | 6 | 8 | 0 |
| Administradores | 6 | 8 | 0 |
| Apelaciones | 7 | 9 | 0 |
| Actividad | 5 | 7 | 0 |
| Presentación | 5 | 7 | 0 |
| **Total** | **57** | **77** | **0** |

Informes locales en `build-codex/final-acceso.txt` y `build-codex/final-Pruebas*.txt`. No se ejecutó `esquemaYSemillas` sobre la base reutilizada porque exige exactamente los conteos de instalación; las doce cuentas iniciales sí se autenticaron mediante `accesoSemillas`. La instalación del script mantiene su evidencia previa; no se reinstaló para esta revisión.

Cobertura: validaciones, hashes y términos, registro y persistencia, roles y folios, cancelación/cierre/reingreso, edición y foto, límites del motor y rollback, propiedad y eliminación lógica, cuotas y PDF de hasta 480 meses, comparador manual y empates, administración y auditoría, concurrencia de apelaciones, filtros/paginación/seguridad del detalle y teclado. Se consultaron capturas nativas de las áreas afectadas, descritas en 01.

### Correcciones realizadas

1. `DetalleActividad.h`: un valor numérico JSON se convertía a texto con cero decimales antes de formatearse como dinero. Se conserva su precisión hasta aplicar el formato monetario; tasas admiten representación numérica o textual. La regresión comprueba centavos, 480 cuotas completas y ausencia de instantáneas comparables.
2. `GestionApelaciones.cpp`: las etiquetas de solicitud/respuesta no ajustaban palabras de longitud extrema. Se utiliza `DocumentoLectura` con escape HTML, ajuste por carácter cuando hace falta y enlaces externos deshabilitados. La prueba nueva comprueba solicitud de 2000 caracteres sin espacios, respuesta larga con marcado literal y ausencia de barra horizontal.
3. Las pruebas antiguas de acceso usaban esperas fijas de 100 ms y asumían que una pantalla y sus hijos ya estaban habilitados/eliminados. Se esperan las condiciones reales de carga y eliminación diferida; no se modificó el cierre de sesión de la aplicación para adaptar la prueba.
4. La prueba de búsqueda de actividad contaba un nombre de simulación reutilizado por ejecuciones anteriores. Ahora delimita el actor sintético de la ejecución y comprueba el ID del evento encontrado. No se borraron datos para forzar el resultado ni se debilitó la búsqueda del servicio.

Se conservan seis avisos de QtTest de evento de teclado no aceptado: cuatro en confirmaciones de fichas y dos en resolución de apelaciones. Corresponden al envío sintético de liberación de Enter cuando la pulsación ya deshabilitó el diálogo para la operación asíncrona. Las aserciones verifican la autorización, resultado y ausencia de doble activación; no hubo fallos asociados. No afirmar «cero advertencias».

### Compilación, entorno y límites

Aplicación compilada correctamente en `build-codex` con MinGW 15.1 y en `build/Desktop_Qt_6_12_0_MinGW_64_bit_Debug` con el kit MinGW 13.1 configurado en Qt Creator. Después de la última corrección se recompilaron la aplicación y las pruebas afectadas. El ejecutable final de Qt Creator pasó `--comprobar-bd`, con código 0 y mensaje de conexión/lectura correctas, usando exclusivamente la configuración de pruebas. Informe `final-conexion-creator.txt` y log `compilacion-final-creator.txt` en `build-codex`.

No se alteró la base principal, el instalador ni sus INSERT. No se cerraron procesos del usuario por fuerza. La revisión cubre el alcance académico local y los casos descritos; no es una certificación de seguridad para despliegue público, una prueba de carga masiva ni una validación de otros sistemas operativos/equipos. No quedan fallos reproducidos sin corregir en las comprobaciones ejecutadas; nuevas incidencias o funciones requieren su alcance correspondiente.

## Revisión con Claude y ajustes — 02/12/2026

El propietario pidió revisar que el sistema funcionara y después autorizó corregir dos detalles. Se recompilaron aplicación y pruebas en `build-codex` (MinGW 15.1) sin errores ni advertencias, y se ejecutaron las diez suites sobre `financionantimex_pruebas_acceso_20261126`.

Antes de los ajustes: 77 resultados aprobados. `esquemaYSemillas` falló como se esperaba, porque la base reutilizada tiene 229 usuarios y la prueba exige la instalación limpia de 12 (igual que en la revisión del 30/11, donde se excluyó). Persisten los seis avisos de teclado ya documentados. Una compilación aparte con `-Wall -Wextra` dio 26 advertencias de estilo (`misleading-indentation` por varias instrucciones en una línea y un parámetro sin usar), revisadas una por una: ninguna es un defecto. Se verificó por lectura del script que 35 de las 36 simulaciones semilla coinciden centavo a centavo con `MotorPrestamo`.

Ajustes:
1. `PanelPrincipal.cpp`: `PerfilCuenta` ya no tiene «Cliente de muestra»/`cliente@demo.mx` como valores iniciales; el saludo usa «Usuario» solo si el nombre está vacío.
2. `HistorialSimulaciones` emite `simulacionEliminada(id)` tras confirmar la baja lógica. `EstadoCalculo` recuerda `guardadoId`; si se elimina justo esa simulación, Guardar vuelve a habilitarse con aviso. Se conserva la protección contra guardar dos veces lo mismo. Una baja hecha por un administrador desde otra sesión no avisa a la pantalla abierta del cliente.

Comprobación después de los ajustes: PruebasHistorial 7 passed (incluye el nuevo `guardarDeNuevoTrasEliminar`), PruebasSimulador 6, PruebasComparador 7, PruebasPresentacion 7 y PruebasAcceso 12 (sin `esquemaYSemillas`), cero fallos. No se revisó a ojo en ventana real ni se recompiló el build de Qt Creator.

Se decidió conservar el nombre con paréntesis de la simulación semilla 36 (03, sección 8). Solo afecta a la edición administrativa de ese registro, que exige quitar los paréntesis para guardar. No se modificaron el SQL ni la base principal.

## Evidencia del pulido visual — 02/12/2026

Cambios solo de presentación (fases A, B y C de 01); no se tocaron servicios, SQL ni la base principal. Se recompilaron aplicación y pruebas en `build-codex` (MinGW 15.1, Qt 6.12.0) sin errores. Si ninja falla al copiar `runtime`, es un choque de copias en paralelo: repetir la compilación con `-j 1`.

Suites sobre `financionantimex_pruebas_acceso_20261126`: Presentacion 7, Clientes 8, Administradores 8, Apelaciones 9, Actividad 7, Simulador 6, Historial 7, Comparador 7, Amortizacion 7 y Acceso 12 (sin `esquemaYSemillas`). En total 78 aprobados y 0 fallos, con los seis avisos de teclado conocidos. Informes `final-*.txt` en `build-codex`.

Ajustes en pruebas: `PruebasSimulador` y `PruebasApelaciones` esperan 100 ms antes de su primera captura. Las pruebas localizan los botones por `objectName`; la jerarquía visual usa la propiedad `rol` para no cambiar esos nombres.

Capturas de 100 %, 125 % y 150 % en `build-revision-claude/capturas/`. Las generó un arnés temporal (fuente fuera del repositorio, compilado en `build-revision-claude/capturas-build`). Entra con sesiones leídas de la base aislada, sin contraseñas, y no guarda datos. No se recompiló el build de Qt Creator: hay que recompilarlo desde Qt Creator para ver los cambios ahí.

### Mi cuenta y Acerca de — 02/12/2026

Cambio solo de presentación (ver 01), sin tocar servicios, SQL, la base principal ni el texto educativo. El resumen «Tu actividad» de Mi cuenta solo lee: llama a `ServicioHistorial::listar` en un hilo con su propia `ConexionBD`, igual que Historial. Si falla, muestra un aviso y no altera datos. Una consulta más reciente descarta la anterior.

Se recompiló `build-codex` sin errores. Suites sobre la base aislada: Presentacion 7, Clientes 8, Administradores 8, Apelaciones 9, Actividad 7, Simulador 6, Historial 7, Comparador 7, Amortizacion 7 y Acceso 12. Total: 78 aprobados y 0 fallos, con los seis avisos de teclado conocidos. No se modificaron pruebas.

Capturas `cuenta-*` y `tema*-*` en `build-revision-claude/capturas/`, a 100/125/150 %, en página visible y completa. No se recompiló el build de Qt Creator.

### Fichas y editores de personas — 03/12/2026

Cambio solo de presentación (ver 01). Las validaciones, el folio, `conFolio`/`autorizar`, `ServicioClientes`, `ServicioAdministradores` y `ServicioAcceso::actualizarPerfil` no cambiaron. Se recompiló `build-codex` sin errores ni avisos.

Resultados sobre la base aislada:
- Las 10 suites: 78 aprobados y 0 fallos, con los seis avisos de teclado conocidos.
- Administradores, Clientes y `editorPerfilYFotoAdmin` repetidas con `QT_SCALE_FACTOR` 0.8 y 1.2: también sin fallos.

No se modificaron pruebas.

### Fase 0 de la mejora profesional — 04/12/2026

Solo interfaz; servicios, SQL y pruebas sin cambios. Diseño en 01.
- Nuevo `DialogoConfirmacion.h` (`Confirmacion`, `armarConfirmacion`, `resumenConfirmacion`, `campoFolio`, `botonesConfirmacion`, `ajustarConfirmacion`, `pedirFolio`). `FichaPersona.h` añade `barraDialogo`, `UnidadCampo`/`agregarUnidad` y `campoConEtiqueta`. `IconosVisuales.h` añade los iconos 16 a 18.
- `conFolio` (clientes) y `autorizar` (administradores) reciben una `Confirmacion` en lugar de un texto. `editarSimulacion` recibe el nombre del cliente.
- `usarRol` vuelve a pulir el estilo del botón; sin eso, `QMessageBox` y `QInputDialog` ignoraban el rol.
- Se conservaron los `objectName`, títulos de ventana y textos de botón que usan las pruebas.
- Resultados sobre la base aislada: compilación sin errores ni avisos; 10 suites, 78 aprobados y 0 fallos. Quedan solo los 6 avisos conocidos de teclado. Los 4 avisos `setGeometry` que aparecieron en la primera corrida desaparecieron al reservar la línea del mensaje.

### Fase 1 de la mejora profesional — 05/12/2026

Solo interfaz; servicios, SQL y pruebas sin cambios. Diseño en 01.
- Nuevo `ComponentesVisuales.h`: `AvisoBreve`/`avisoBreve`, `MensajeVacio` (`setMensaje`, `accion`, `mostrarAccion`), `pulirTabla` y `FocoTeclado`/`activarFocoTeclado` (instalado en `main.cpp`).
- `Presentacion.h` añade `Espacio`, `tonoParaEstado` y `tonoDistintivo`. `AvatarUsuario.h` añade `setIniciales`. `avatarPersona` acepta nombre y apellido. `IconosVisuales.h` añade el icono 19 (lupa).
- `HistorialSimulaciones` emite `crearSimulacion` y su `vacio` pasa a ser `MensajeVacio` (mismo `objectName`). `GestionClientes`, `GestionAdministradores` y `GestionApelaciones` añaden `vacio`; las dos primeras, la bandera `cargado`.
- Se conservaron los `objectName`, textos y tipos que usan las pruebas; las etiquetas de estado siguen mostrando carga y errores.
- Resultados sobre la base aislada: compilación sin errores ni avisos; 10 suites, 78 aprobados y 0 fallos, con solo los 6 avisos conocidos de teclado.

### Fase 2 de la mejora profesional — 05/12/2026

Solo interfaz; servicios, SQL y pruebas sin cambios. Diseño en 01.
- Nuevo `EstructuraPanel.h`:
  - Navegación: `iconoNavegacion`, `botonNavegacion`, `marcaLateral` y `bloqueUsuario`.
  - Encabezado: `encabezadoPagina`.
  - Listas: `TextoRecortado`, `ColumnaLista`/`ListaFilas`, `celdaPersona`, `celdaTextos`, `filasPorPagina`, `textoContador`, `Paginacion`/`paginacion`/`actualizarPaginacion` y `desplazarHasta`.
- `IconosVisuales.h` separa el dibujo en `dibujarIcono` y añade los iconos 20–24. Se eliminó `IconoAdministracion` de `PanelAdministrador.h`. `FichaPersona.h` añade `datosCompactos` y `agregarPar`.
- `GestionClientes` y `GestionAdministradores`:
  - Cambian tarjetas y rejilla por `ListaFilas` con paginación; ya no redefinen `resizeEvent`.
  - `mostrar` conserva la página; `filtrar` vuelve a la 1; `ordenar` y `pintar` separan el cálculo del dibujo.
  - `GestionAdministradores` arma su propio encabezado con `agregarAdmin`.
- `ActividadAdministrativa::detalle`: el estilo del `QTextBrowser` ahora lleva selector (`QTextBrowser#textoDetalleActividad`) y la barra vertical aparece cuando hace falta.
- Se conservaron los `objectName`, textos y propiedades que usan las pruebas (`verCliente`/`clienteId`, `verAdmin`/`eliminarAdmin`/`adminId`, `agregarAdmin`, `revelarMiFolio`, `editarSimCliente`/`eliminarSimCliente`/`simulacionId`, «Bienvenido, …», «Mostrando N de»).
- Resultados sobre la base aislada: compilación sin errores ni avisos; 10 suites, 78 aprobados y 0 fallos, con solo los 6 avisos conocidos de teclado. En una corrida previa, con el equipo unas 3 veces más lento, falló una vez `PruebasAmortizacion::ventanaCancelacionYRegistroEliminado` («reemplazoCancelado», depende de tiempos; `VentanaAmortizacion.cpp` no cambió en esta fase); al repetir pasó.

### Pulido global y animaciones (Entrega A) — 05/12/2026

Solo interfaz; servicios, SQL y pruebas sin cambios. Diseño en 01.
- Nuevos `Animaciones.h` y `Animaciones.cpp` (añadidos a `CMakeLists.txt`): `animacionesActivas`, `activarAnimaciones` (llamada en `main.cpp`), `entradaSuave`, `sacudir`, `ocupableAlPulsar`, `marcarOcupado` y la clase `CifraAnimada`.
- `EstructuraPanel.h`: `categoriaRepetida`; `encabezadoPagina` pone la acción en la fila del título; nuevas clases `IndicadorNavegacion` y `BarraFantasma`; `ListaFilas::mostrarCarga`; filas con relleno vertical de 8 px.
- `SelectorDesplegable::setPrefijo` (dibujo «Estado: Todos»; `currentText()` sin cambio). `FiltrosClientes` sin etiquetas, con `incorporarBusqueda` y cuatro modos de acomodo.
- Ganchos: `botonesConfirmacion` aplica `ocupableAlPulsar` a «Confirmar»; también registro, perfil, enviar apelación y Exportar PDF. El inicio de sesión y «Guardar simulación» usan `marcarOcupado`. `sacudir` en los errores de folio (clientes, administradores, apelaciones) y de inicio de sesión.
- `GestionClientes::recargar` y `GestionAdministradores::recargar` muestran filas «fantasma» solo en la primera carga.
- Las pruebas corren sin animaciones (`animacionesActivas` es falso para ejecutables «Pruebas…»). Los `objectName`, textos y tipos que usan las pruebas se conservaron.
- Resultados sobre la base aislada: compilación sin errores ni avisos; 10 suites, 78 aprobados y 0 fallos, con solo los 6 avisos conocidos de teclado. Se repitieron con `FINANCIONANTI_ANIMACIONES=1` (animaciones activas): también 78 y 0. 126 capturas en `build-revision-claude/fase2-5/` (3 escalas × 3 tamaños).

### Animaciones (Entrega B) y monto con comas — 05/12/2026

Solo interfaz; servicios y SQL sin cambios. `MotorPrestamo` sigue rechazando «1,000.00»: la pantalla le entrega el número sin comas.
- Nuevo `CampoMonto.h`: `ValidadorMonto` (un `QValidator` que reescribe el texto con comas, limpia lo pegado, limita a 8 cifras enteras y 2 decimales y recoloca el cursor; su `eventFilter` salta la coma con Retroceso/Suprimir), `formatoMonto(campo)` y `montoSinComas(campo)`.
- `PanelPrincipal.cpp` (`montoSimulacion`) y `GestionClientes.cpp` (`montoSimCliente`, ahora hasta 14 caracteres) usan `formatoMonto` y leen con `montoSinComas`.
- `Animaciones.h/.cpp`: `entradaLateral`, `salidaSuave`, `colapsarFilaTabla`, `resaltar`, `resaltarFilaTabla`, `girarIconoAlPulsar`, `desplazarSuave`; `activarAnimaciones` habilita `UI_AnimateCombo`, `UI_AnimateTooltip` y `UI_FadeTooltip`.
- Ganchos: `AvisoBreve` sube al aparecer; `usarIconoActualizar` aplica `girarIconoAlPulsar`; `desplazarHasta` usa `desplazarSuave`; nuevo `filaDeLista` en `EstructuraPanel.h`; `VentanaAcceso` anima la tarjeta y el cambio entre formularios; `PantallaAyuda` desliza el índice.
- `HistorialSimulaciones`: `resaltarAlMostrar(id)` (lo llama `PanelPrincipal` tras guardar), `showEvent` y `aplicarResalte`; al eliminar, la fila se cierra con `colapsarFilaTabla` y «Actualizar» se reactiva junto con la tabla redibujada.
- `GestionAdministradores`: `porResaltar` (alta) abre la página del nuevo administrador y lo resalta; `eliminar` usa `salidaSuave` antes de `recargar`.
- Prueba nueva `PruebasSimulador::montoConComas`: teclear, decimales, límite de cifras, Retroceso/Suprimir sobre la coma, «.5», ceros a la izquierda, pegar con «$» y «MXN», valor inicial y que el motor siga estricto.
- Resultados sobre la base aislada: compilación sin errores ni avisos; 10 suites, 79 aprobadas (78 de antes y la nueva `montoConComas`) y 0 fallos, con los 6 avisos conocidos de teclado. Con `FINANCIONANTI_ANIMACIONES=1`, las 9 suites de pantallas también pasan. 66 capturas en `build-revision-claude/entregaB-capturas/`.

### Animaciones opcionales 16–18 — 05/12/2026

Solo interfaz; servicios, SQL y pruebas sin cambios.
- `ActividadAdministrativa.cpp`: las tres métricas (`metricAccent`) son `CifraAnimada` y llaman a `animar()` después de recibir los totales.
- `CifraAnimada::animar` ([Animaciones.cpp](../Animaciones.cpp)) formatea los valores intermedios con `QLocale(English, UnitedStates)` y, si el valor final no trae comas, con `QLocale::OmitGroupSeparator`. Antes, Actividad mostraba «1,216» a media cuenta aunque el valor final era «1466».
- Nueva `fundidoAlCambiar(zona, cambio, duracion)` en `Animaciones.h/.cpp`: toma una imagen de la zona (`grab`), ejecuta el cambio y deja encima una capa `capaFundido` (un `QLabel` con esa imagen) cuya opacidad baja de 1 a 0. Sin animaciones, o con la zona oculta, solo ejecuta el cambio. `VentanaAcceso.cpp` envuelve el cuerpo de `salir` con ella.
- `AvatarCliente` ([AvatarUsuario.h](../AvatarUsuario.h)): nuevos `cambiarFoto(imagen)` (fundido cruzado de 300 ms si la imagen es distinta, por `cacheKey`, y el avatar está visible) y `dibujar(p, imagen)`, que contiene el dibujo de siempre. `paintEvent` dibuja la foto anterior con opacidad `1 − mezcla` y luego la nueva. `setFoto` sigue cambiando en el acto.
- `cambiarFoto` se usa en `PanelPrincipal.cpp` (botón de cámara: avatar y lateral), `PanelAdministrador.h` (`perfilSesionActualizado`) y `GestionAdministradores.cpp` (editor de foto propia).
- Resultados sobre la base aislada: compilación sin errores ni avisos; 10 suites, 79 aprobadas y 0 fallos, con los 6 avisos conocidos de teclado, tanto normal como con `FINANCIONANTI_ANIMACIONES=1`. Capturas en `build-revision-claude/opcionales-capturas/`.

### Fase 3: ajustes por pantalla — 05/12/2026

Solo interfaz; servicios y SQL sin cambios. Se conservan los `objectName` que usan las pruebas.
- `PanelPrincipal.cpp`: panel único `panelResultadosSimulador` con las tres `CifraAnimada`; `agregarUnidad(monto,"$")` y `agregarUnidad(tasa,{},"%")` ([FichaPersona.h](../FichaPersona.h)).
- `ComparadorSimulaciones.cpp`: renglón superior con la etiqueta «Elige dos simulaciones» y `actualizarComparador` (sigue siendo hijo del comparador, como esperan `PruebasComparador`); tarjetas A y B iguales; texto de ayuda en `detalles` sin selección.
- `HistorialSimulaciones.cpp`, `VentanaAmortizacion.cpp`, `ComparadorSimulaciones.cpp`: `horizontalHeader()->setFixedHeight(44)`.
- `Presentacion.h`: `DocumentoLectura::limitarAltura(maximo)`; por encima del límite activa su barra vertical.
- `GestionApelaciones.h/.cpp`: `textoSolicitudApelacion` y `textoRespuestaApelacion` con `limitarAltura(160)`; contadores en la fila `contadoresApelaciones` (tres `badge` con propiedad `tono` del tema y un `caption`), oculta hasta recibir datos; `resumenApelaciones` sigue existiendo oculto para las pruebas; `estadoCuenta` (`badge` junto al título) toma el tono según el estado; el margen derecho de la lista sigue a `QScrollBar::rangeChanged`.
- `ActividadAdministrativa.cpp`: tarjetas de métricas con márgenes 16/10, espaciado 4 y alto fijo.
- `PantallaLogin.cpp`, `PantallaRegistro.cpp`: etiquetas sin dos puntos; espaciado 6.
- `PruebasApelaciones::mensajesLargos` comprueba que solicitud y respuesta largas miden como máximo 160 px y tienen desplazamiento.
- Resultados sobre la base aislada: compilación sin errores ni avisos; 10 suites, 79 aprobadas y 0 fallos, con los 6 avisos conocidos de teclado, en modo normal y con `FINANCIONANTI_ANIMACIONES=1`. Capturas en `build-revision-claude/fase3-final/`.

### Ajustes finales tras la revisión — 05/12/2026

- `PanelPrincipal.cpp`: etiquetas sin unidad; `setAccessibleName` en `montoSimulacion` y la tasa con la unidad.
- `GestionApelaciones.cpp`: `contadoresApelaciones` visible solo si `admin && datos.correcto()`.
- `ComparadorSimulaciones.cpp`: `limpiar` oculta `estadoComparador` cuando el mensaje está vacío y `mostrar` lo vuelve a mostrar; sin selección completa el mensaje es vacío; `seleccionCambiada` avisa «distintas» al instante si ambas opciones son la misma, aunque siga una consulta anterior (la prueba `interfazSeleccionEmpatesYBusqueda` lo exige).
- Resultados: compilación sin errores ni avisos; 10 suites, 79 aprobadas y 0 fallos (6 avisos conocidos), normal y con animaciones.

### Botones con contorno cobre y fila propia alineada — 06/12/2026

- `Tema.h`: `QPushButton#primary`, `QFrame#authCard QPushButton#primary`, `QPushButton[rol="principal"]` y `QPushButton:checked` usan fondo `#2a201d`, texto `#f4c3ad` y borde `#ed916f`; hover `#3a2a24`/`#ffd2c0`/`#ffab89`; deshabilitado `#221c1c`/`#8f7a72`/`#4a3a33`. `QLabel#badge[tono="acento"]` usa el mismo contorno. Regla nueva `QPushButton#agregarAdmin` (radio 12 px).
- `FotoPerfil.h` y `PanelPrincipal.cpp`: iconos de cámara y lápiz en `#f4c3ad`.
- `GestionApelaciones.cpp`: «Enviar apelación» deja la hoja de estilo propia y usa `usarRol(enviar,"principal")`.
- `GestionAdministradores.cpp`: «+ Agregar administrador» con `setFixedHeight(64)`; en `pintar`, «Revelar mi folio» (rol principal) y «Eliminar» reciben el mismo ancho mínimo (texto de «Revelar mi folio» + 40 px).
- `Presentacion.h`: `tonoParaEstado` devuelve `exito` (verde) para «TU SESIÓN». En `GestionAdministradores::pintar` la pastilla de rol se centra y toma el ancho fijo de una pastilla «ADMINISTRADOR» de referencia.
- `AvatarUsuario.h`: `AvatarCliente::dibujar` ya no traza el aro `#ed916f` alrededor de la foto; el recorte usa `adjusted(2,2,-2,-2)`, igual que las iniciales.
- No cambian objectName, textos ni tipos que usan las pruebas.
- Resultados: compilación sin errores; 10 suites, 79 aprobadas y 0 fallos (6 avisos conocidos), normal y con animaciones.

### Filtros de Clientes dentro de la tabla — 06/12/2026

- `FiltrosClientes.h` reescrito: widget oculto con los tres `QComboBox` de siempre (`filtroEstadoClientes`, `ordenClientes`, `filtroSimulacionesClientes`) más los botones de encabezado (`ordenarCliente`, `filtrarEstadoCliente`, `ordenarAccesoCliente`, `ordenarSimulacionesCliente`, `filtrarSimulacionesCliente`) y menús `QMenu#menuEncabezado`.
- `EstructuraPanel.h`: `ListaFilas::ponerEncabezado`, `angosta()` y `alCambiarAncho`.
- `GestionClientes.cpp/.h`: fila superior búsqueda + contador + Actualizar; fila `resumenFiltrosClientes` + `limpiarFiltrosClientes`; la lista se mantiene visible con filtros sin resultados; incluye `SelectorDesplegable.h` directamente (antes llegaba por `FiltrosClientes.h`).
- `Tema.h`: estilos `QPushButton[encabezado="true"]` (activo claro, filtro cobre, foco de teclado) y `QMenu#menuEncabezado`.
- Prueba nueva `PruebasClientes::interfazEncabezadosOrdenanYFiltran`.
- Resultados: compilación sin errores; 10 suites, 80 aprobadas y 0 fallos (6 avisos conocidos), normal y con animaciones.

## Verificación por correo, fase 1 — 09/12/2026

- `Correo.h/.cpp`: interfaz `ServicioCorreo` y `CorreoSmtp`, que la hereda y envía por SMTP cifrado con `QSslSocket` (Gmail, puerto 465). Se comprueba el certificado y se valida el destinatario. Las pruebas usan otra clase hija que no envía nada.
- `ServicioVerificacion.h/.cpp`: `enviar(correo, proceso)` y `comprobar(id, correo, proceso, codigo)`. Código de 6 dígitos del generador seguro del sistema, guardado con PBKDF2; vigencia de 10 minutos, un solo uso, 5 intentos, 60 s entre envíos y 5 por hora para cada correo y proceso. Un envío nuevo anula el anterior; si el correo falla, se borra el registro para reintentar. El envío ocurre sin transacción abierta.
- Ambos esperan la red o calculan PBKDF2: deben usarse fuera del hilo gráfico.
- `ConexionBD::rutaConfiguracion()` se separó de `abrir` para leer también el grupo `[correo]`.
- `CalculadorPrestamos.exe --comprobar-correo` envía un mensaje de prueba de la cuenta configurada a sí misma.
- `FINANCIONANTI_PROBAR_RED` habilita en `PruebasVerificacion` la conexión segura real con Gmail, sin iniciar sesión ni enviar.
- Resultados: compilación sin avisos del compilador; `PruebasVerificacion` 12 aprobadas, y las diez suites anteriores 80 aprobadas, 0 fallos (sin `esquemaYSemillas`, como siempre). El propietario configuró su cuenta y recibió el correo de prueba.
- Al compilar varias suites a la vez puede fallar la copia de `runtime` porque todas copian a la misma carpeta; con `-j 1` termina bien.

## Verificación por correo, fase 2 — 09/12/2026

El código es obligatorio en el servicio, no solo en la pantalla: ninguna función entrega una sesión ni crea una cuenta sin comprobarlo.

| Paso | Registro | Inicio de sesión |
|---|---|---|
| 1. Revisa los datos y envía el código | `iniciarRegistro(datos)` | `iniciarIngreso(correo, clave, folio)` |
| 2. Comprueba el código y termina | `registrar(datos, id, código)` | `ingresar(correo, clave, folio, id, código)` |

- El paso 1 devuelve `requiereCodigo` y `codigo` (id y espera), nunca una sesión. En administradores devuelve antes `requiereFolio`; el correo se envía hasta que el folio es correcto.
- El paso 2 vuelve a comprobar contraseña, folio y estado, porque pudieron cambiar mientras llegaba el correo. `ultimo_acceso` se actualiza aquí.
- `ServicioAcceso` recibe el `ServicioCorreo`. `ejecutarAcceso` lo obtiene de `crearServicioCorreo` (Correo.h), que las pruebas cambian por uno simulado. Sin servicio de correo no se envía ni se acepta ningún código.
- **Ajuste de los límites:** los códigos usados correctamente ya no cuentan para los 60 s ni para los 5 por hora, para que entrar y salir varias veces no bloquee a nadie. Si todavía no puede pedirse otro código pero el anterior sirve, se continúa con ese (`yaEnviado`). Anular un código ahora lo vence (`vence_en`); `usado_en` queda solo para los comprobados.
- Si falta la tabla, el mensaje dice cuál es y dónde está su definición.
- `pruebas/AccesoPruebas.h`: correo simulado y registro/ingreso completos para todas las suites.
- Resultados: compilación sin avisos; `PruebasVerificacion` 11 aprobadas y 1 omitida (la conexión real, opcional); las otras diez suites 83 aprobadas y 0 fallos, sin `esquemaYSemillas`. Ninguna prueba envía correos. El recorrido con correo real lo prueba el propietario.

## Diseño del correo, fase 2.5 — 09/12/2026

- `PlantillaCorreo.h/.cpp`: `correoCodigo(destino, proceso, código, colores)` arma el mensaje en HTML (tablas y estilos en cada etiqueta, como exigen los programas de correo), con título y aviso según el proceso, más la versión de texto simple.
- `MensajeCorreo` añade `html` y `logo`; si `html` está vacío se envía solo texto. `Correo.cpp` manda las dos versiones y el logo dentro del mensaje.
- `dibujarEmblema` (MarcaFinancionanti.h) se separó de `iconoFinancionanti` para dibujar el logo fuera del hilo gráfico y con otros colores.
- `--comprobar-correo` envía el diseño nuevo con el código de muestra 123456.
- `PruebasVerificacion::disenoDelCorreo` comprueba el mensaje y deja vistas previas en `build-codex/correo-1.html` a `correo-3.html`.

## Restablecer contraseña, fase 3 — 09/12/2026

| Paso | Función | Qué hace |
|---|---|---|
| 1 | `iniciarRestablecer(correo)` | Envía el código si hay una cuenta con ese correo |
| 2 | `comprobarRestablecer(correo, id, código)` | Revisa el código sin gastarlo |
| 3 | `restablecer(correo, id, código, clave, confirmación)` | Vuelve a revisarlo, lo gasta y guarda la contraseña |

- **No revela si el correo existe:** sin cuenta se responde igual, con los mismos límites, intentos y tiempo de espera, pero no se envía nada (`hayCuenta` falso en `ServicioVerificacion::enviar`). Límite conocido: si el correo no puede enviarse (sin internet), solo una cuenta real muestra ese error.
- El código se gasta hasta guardar: equivocarse en la contraseña no obliga a pedir otro. Aplican las reglas de siempre y debe ser diferente de la actual.
- No entrega sesión ni cambia `ultimo_acceso`: después se inicia sesión con código (y folio, si es administrador).
- Clientes deshabilitados pueden cambiarla, pero siguen restringidos. Administradores dados de baja se tratan como correo sin cuenta.
- El cambio no se registra en Actividad, porque ocurre sin una sesión administrativa.
- Resultados: compilación sin avisos; `PruebasVerificacion` 12 aprobadas y 1 omitida (opcional); las otras diez suites 85 aprobadas y 0 fallos, sin `esquemaYSemillas`. Ninguna prueba envía correos.

## Pruebas finales, fase 4 — 09/12/2026

- Once suites: 98 aprobadas, 0 fallos y 0 omitidas, sin `esquemaYSemillas` (necesita una base recién instalada). Incluye la conexión segura real con Gmail, sin enviar nada. Compilación sin avisos.
- `PruebasAcceso` (17) y `PruebasApelaciones` (9) también pasaron con animaciones; la primera, además, con mayor escala de pantalla.
- `--comprobar-bd` correcto en la base aislada. Ni la contraseña de MySQL ni la del correo aparecen en los archivos que se suben a GitHub.
- «Acerca de» ya explica el código y cómo recuperar la contraseña.
- Límites: el correo real, Gmail en el celular y la red del lugar de la exposición los comprueba el propietario.

## Código al cambiar el correo — 09/12/2026

- Proceso nuevo `CambioCorreo`: el código llega al correo **nuevo**. Se exige en `ServicioAcceso::actualizarPerfil`, `ServicioClientes::editarPerfil` y `ServicioAdministradores::editar`, así que no puede saltarse desde la pantalla.
- `iniciarCambioCorreo` rechaza, sin enviar nada, un correo inválido u ocupado, o un cliente que intente cambiar el de otra cuenta.
- El código se revisa antes de guardar y se gasta (`marcarUsado`) en la misma transacción que el cambio: un folio, una contraseña o una auditoría fallida no lo desperdician.
- No se pide en el alta de administradores ni cuando el correo no cambia.
- `ServicioVerificacion` recibe ahora un puntero al servicio de correo: sin él, solo comprueba códigos.
- Resultados: once suites, 103 aprobadas, 0 fallos y 0 omitidas, sin `esquemaYSemillas`; compilación sin avisos. `PruebasAcceso` y `PruebasApelaciones` también con animaciones.

## Preferencias de apariencia — 10/12/2026

- `Apariencia::cargar` y `guardar` usan `QSettings` con un archivo `.ini` de la persona: `AppData/Roaming/FinancionantiMex/apariencia.ini`. No toca MySQL ni `conexion.local.ini`.
- `main.cpp` lo lee antes de crear las ventanas. Si falta, tiene valores desconocidos o una letra no está instalada, se usa el diseño original.
- Cambiar el diseño tarda menos de un segundo: se vuelve a aplicar la hoja de estilo a todas las pantallas abiertas.
- Resultados: once suites, 106 aprobadas, 0 fallos y 1 omitida (la conexión opcional con Gmail), sin `esquemaYSemillas`; compilación sin avisos.

## Folio solo donde hace falta — 10/12/2026

La tabla de reglas está en 01. Se aplican en el servicio; la ventana solo las acompaña.

- `ServicioClientes::consultar(sesion, id)` y `ServicioAdministradores::consultar(sesion, id)` ya no reciben folio. Siguen exigiendo una sesión de administrador vigente.
- `ServicioAdministradores::editar` pide folio solo si el ID es de otra cuenta. En la propia, cambiar la contraseña exige la actual (parámetro `actual`); escribir el folio no la sustituye.
- `ServicioAcceso::guardarFoto` ya no recibe folio. Se quitaron `autorizarFolio` y `pedirFolio`, que quedaron sin uso.
- **Revelar el folio:** proceso nuevo `RevelarFolio` (`REVELAR_FOLIO` en la tabla, sin cambiar el esquema).

| Paso | Función | Qué hace |
|---|---|---|
| 1 | `ServicioAcceso::iniciarRevelarFolio(sesion)` | Envía el código al correo guardado en la base, no al de la sesión |
| 2 | `ServicioAcceso::comprobarRevelarFolio(sesion, id, código)` | Lo revisa sin gastarlo |
| 3 | `ServicioAdministradores::revelarPropio(sesion, código)` | Vuelve a revisarlo, lo gasta, registra la actividad y entrega el folio |

- El código de otra cuenta o de otro proceso no sirve. Si la actividad no puede registrarse, el código no se gasta.
- `autorizador_id` ya no se llena: los eventos anteriores lo conservan y se siguen mostrando.
- El evento dice «Revelación del folio propio confirmada con un código enviado a su correo» y nunca incluye el folio.
- **Sesión abierta sin vigilar:** cambiar el correo propio exige la contraseña actual, en clientes y administradores, al pedir el código (`iniciarCambioCorreo`) y al guardar. Así nadie puede quedarse con la cuenta ni ver el folio. Además se avisa al correo anterior (`avisoCambioCorreo`); si el aviso no puede enviarse, el cambio se conserva.
- Resultados: once suites, 107 aprobadas, 0 fallos y 1 omitida (la conexión opcional con Gmail), sin `esquemaYSemillas`; compilación sin avisos. Ninguna prueba envía correos.

## Personalizar, fase 5 — 10/12/2026

- `Preferencias` cambia `cinta` por `fondo` (0 a 7) y agrega `tarjetas` y `botones` (0 a 2). Un número fuera de rango se ajusta al más cercano.
- `cargar` todavía entiende la clave anterior: quien había quitado la cinta conserva el fondo liso.
- Los estilos de tarjetas y botones son colores que calcula `Apariencia`; `Tema.h` los pide por nombre, por ejemplo `{principalFondo}`.
- La base de datos no cambió.
- Resultados: once suites, 108 aprobadas, 0 fallos y 1 omitida (la conexión opcional con Gmail), sin `esquemaYSemillas`; compilación sin avisos.

## Logo y documentos, fase 6 — 11/12/2026

- `correoCodigo` ya no recibe colores: los pide al tema con `colorTema`. Se quitó `ColoresCorreo`.
- `Amortizacion.cpp`: `dibujarPdf` usa los colores `impreso`, `sobreImpreso`, `filaImpresa` y `tinta`, y la letra de `Apariencia::fuente`. La función interna `escribir` reduce un texto hasta que quepa en su zona. Siguen siendo 22 cuotas por página.
- El correo y el PDF se preparan en otro hilo, así que `Apariencia` protege sus colores con un `QMutex`.
- `IlustracionAcceso` une tres capas (círculo, ropa teñida y figura). Necesita `acceso-figura.png` y `acceso-acento.png`.
- El único archivo con colores propios, además de `Apariencia.cpp`, es `AvatarUsuario.h`.
- La base de datos no cambió.
- Resultados: once suites, 108 aprobadas, 0 fallos y 1 omitida (la conexión opcional con Gmail), sin `esquemaYSemillas`; compilación sin avisos.

## Revisión final, fase 7 — 11/12/2026

- Se revisó el código nuevo: permisos, códigos de verificación, folio y envío de correo. No hizo falta corregir ninguna regla.
- `CMakeLists.txt` crea la carpeta `runtime` si no existe. Antes, una copia recién descargada de GitHub no terminaba de compilar.
- Resultados: once suites, 108 aprobadas, 0 fallos y 1 omitida (la conexión opcional con Gmail), sin `esquemaYSemillas`; compilación sin avisos. Una copia con solo los archivos que irían a GitHub también compiló.
- Conocido y aceptado: el alta de administradores no pide código; sin internet nadie puede iniciar sesión.
