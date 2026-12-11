# 16 · Explicación de todas las pruebas

Fuentes: los once `.cpp` y `AccesoPruebas.h` de [pruebas](../../pruebas). Esta guía explica las pruebas existentes; **no se ejecutaron durante esta tarea de documentación**.

## Estructura que comparten

Cada suite es una clase derivada de QObject con Q_OBJECT. Las funciones en `private slots` son descubiertas por Qt Test. `QTEST_MAIN(Nombre)` genera su punto de entrada; el include del archivo `.moc` integra metainformación generada, no una implementación manual adicional.

| Construcción | Qué comprueba o permite |
|---|---|
| `QVERIFY` / `QVERIFY2` | Una condición debe ser verdadera; la segunda permite explicar el error. |
| `QCOMPARE` | Compara resultado y valor esperado. |
| `QTRY_VERIFY_WITH_TIMEOUT` / `QTRY_COMPARE_WITH_TIMEOUT` | Esperan una condición mientras se procesan eventos, con plazo máximo. Son necesarias para consultas asíncronas. |
| `QTest::keyClick`, `keyClicks` y clics | Simulan interacción de teclado/controles. |
| `findChild/findChildren` | Localizan controles por tipo y objectName o texto. |
| QTimer de respuesta | Atiende un diálogo modal desde la prueba, por ejemplo confirmar/cancelar sin intervención humana. |
| `grab().save(...)` | Guarda una captura como evidencia visual; no sustituye por sí sola una comparación/assert. Antes de capturar se espera un momento (`qWait(100)`): justo después de cambiar un texto, Qt aún no ha recalculado el layout y la imagen puede mostrar un distintivo cortado que en la app real no existe. |
| Trigger temporal que produce SIGNAL | Fuerza un fallo en un punto de la transacción para comprobar rollback. |
| Nueva ConexionBD | Comprueba que algo se persistió realmente, no solo quedó en un objeto de memoria. |

Las suites de integración esperan una **base aislada** llamada `financionantimex_pruebas_acceso_20261126`, y comprueban ese nombre antes de sus casos. Insertan cuentas y simulaciones, alteran estados e incluso crean triggers temporales; no son consultas de solo lectura. La suite de acceso espera la semilla inicial. Por ello no debe asumirse que ejecutar repetidamente todas sobre una base ya usada equivale a partir del mismo estado.

`FINANCIONANTI_CONFIG` permite dirigir conexiones al archivo de pruebas. `PruebasAcceso` lee además un JSON local de claves de semilla; sus valores no se incluyen en esta guía.

`initTestCase` prepara contexto, estilo y conexión; `cleanupTestCase` espera trabajadores y suelta manejadores. La limpieza final no borra universalmente todas las cuentas/filas creadas. Los guardianes de algunos casos restauran específicamente variables, triggers o bajas temporales.

## PruebasAcceso.cpp

Auxiliares: `datos` crea un registro válido; `escalar` obtiene la primera columna SQL; `boton` encuentra el botón por texto. Atributos conservan conexión, manejador, claves de prueba y correo nuevo.

El inicio activa directorios de prueba mediante QStandardPaths, aplica estilo, registra Sesion como metatipo, comprueba base y carga las doce claves locales. El correo con marca temporal evita colisiones accidentales entre cuentas auxiliares.

| Caso | Qué demuestra |
|---|---|
| `esquemaYSemillas` | Cantidad esperada de cuentas/cuotas/simulaciones, nueve tablas InnoDB y aceptación inicial; hashes verificables y distintos. |
| `validaciones` | Apellidos obligatorios, nombres sin dígitos, correo inválido, frontera de 18 años, fechas futuras, términos, confirmación y composición/longitud de contraseña. |
| `hashing` | Sales producen hashes distintos; contraseña correcta verifica; incorrecta y representaciones alteradas no. |
| `accesoSemillas` | Ingreso de cuentas iniciales, folio obligatorio de administrador, identificación por rol y restricción de cliente suspendido; el intento incompleto/restringido no simula acceso operativo. |
| `registroYPersistencia` | Usuario/cliente/términos quedan guardados, se rechaza correo duplicado incluso con otra capitalización y se puede ingresar desde otra conexión. |
| `rollbackYRolesInvalidos` | Un fallo al insertar cliente no deja usuario parcial; rechaza hash ausente, doble rol y administrador dado de baja. Restaura las alteraciones preparadas por el caso. |
| `formularioRegistro` | La cuenta no existe hasta escribir el código y «Volver» conserva los datos; interacción con campos, correo, coincidencia, lectura y aceptación de términos, creación y limpieza del formulario. |
| `navegacionYSesion` | Entrada y salida mediante pantallas, carga de identidad y limpieza al cambiar contexto. |
| `registroExigeCodigo` | Sin el código correcto, o con el de otro correo, no se crea la cuenta; con él sí. |
| `ingresoExigeCodigo` | Sin credenciales no se envía nada; sin código no hay sesión ni cambia el último acceso; se repite la revisión de la contraseña. |
| `pantallaCodigo` | Fallo de envío, pegado con espacios, código incorrecto, volver, reenviar y entrar. |
| `restablecerClave` | Un correo sin cuenta recibe la misma respuesta; sin el código correcto no cambia la contraseña; después solo sirve la nueva. |
| `cambioCorreoExigeCodigo` | Sin el código correcto no cambia el correo; un guardado fallido no lo gasta y solo sirve una vez. |
| `editorPideCodigoAlCambiarCorreo` | Desde la ventana: cancelar no cambia nada; con el código, sí. |
| `pantallaRestablecer` | Recorrido completo: correo, código, errores, contraseña nueva e inicio de sesión con ella. |
| `folioCancelacionYAccesoAdmin` | Cancelación o folio incorrecto no abren el panel; el correcto permite entrar. |
| `perfilPersistente` | Cambios de perfil/contraseña, rechazo de datos iguales o inválidos, foto y persistencia por servicio. |
| `editorPerfilYFotoAdmin` | Diálogo de edición del perfil y foto administrativa, que se guarda sin folio y queda registrada. |

Los temporizadores y lambdas de los casos gráficos rellenan/cancelan modales y recogen si ocurrió el resultado esperado; no son funcionalidad de producción.

## PruebasSimulador.cpp

`dato` lee un escalar y `boton` localiza acciones. El inicio registra un cliente de prueba.

| Caso | Qué demuestra |
|---|---|
| `entradas` | Límites del nombre, caracteres, monto/tasa/plazo; rechazo de negativos, comas, exponentes, infinitos, exceso de decimales y desbordamientos. Incluye llamada directa con condiciones tipadas. |
| `calculosYExtremos` | Casos conocidos a 0 % y tasa positiva; ajustes de centavos; combinación de montos/tasas/plazos extremos, cuotas no negativas, saldo cero y sumas consistentes. |
| `guardarYRollback` | Cabecera y cuotas iguales al cálculo, persistencia desde otra conexión, último acceso intacto, permisos y reversión si la segunda cuota falla. Acepta nombres repetidos. |
| `formulario` | Estado inicial, error de plazo, invalidación al editar, guardado único ante doble clic, nueva simulación válida y tabla de hasta 480 filas; guarda capturas. |

El bucle de extremos usa varias combinaciones, no una sola comparación con la fórmula escrita otra vez. Un resultado válido debe cumplir invariantes contables independientes.

## PruebasHistorial.cpp

`TriggerPrueba` retira el trigger si fue activado. `ConfiguracionPrueba` conserva/restaura la variable de configuración. `dato`, `crearCuenta` y `guardar` preparan datos; `boton` busca acción general; `eliminar` localiza acción por ID; `ids` extrae IDs de filas, opcionalmente visibles; `responder` atiende el mensaje modal.

| Caso | Qué demuestra |
|---|---|
| `propiedadYEstado` | Lista solo lo propio; no elimina ajenos/inexistentes; cuenta vacía; rechazo por rol/suspensión y error con conexión cerrada. |
| `eliminacionPersistente` | Marca fechas de baja/actualización, conserva creación y cuotas y desaparece al consultar desde otra conexión. Repetir eliminación no altera la marca. |
| `interfazBusquedaYEliminacion` | Búsqueda normalizada, orden numérico y acciones por ID, cancelar/confirmar, rollback y respuesta visual ante error de configuración. |
| `actualizarTrasGuardarYVolver` | Integración del guardado y regreso al historial; recargas muestran cambios reales. |
| `guardarDeNuevoTrasEliminar` | Recalcular lo ya guardado no duplica; eliminar otra simulación no habilita Guardar; eliminar la guardada sí, y el nuevo guardado deja un solo registro vigente. |

## PruebasAmortizacion.cpp

`cuenta` crea identidades, `guardar` genera préstamos parametrizados, `boton` busca una acción y `leer` obtiene bytes del archivo. El inicio desactiva diálogos nativos para automatizarlos y prepara carpeta de PDFs de prueba.

| Caso | Qué demuestra |
|---|---|
| `lecturaSinRecalcularEIntegridad` | Un interés guardado alterado un centavo se lee como tal; secuencia/plazo incoherentes impiden mostrar o exportar; registros históricos se pueden leer sin imponer reglas nuevas a su nombre. |
| `permisosYEscrituraAtomica` | Ajeno, suspendido o registro eliminado no exportan; archivo previo queda intacto ante error; cancelación y destinos imposibles se detectan. |
| `pdfsCompletos` | Exporta 1/22/23/44/60/480 meses, comprueba páginas esperadas y marcas de comienzo/fin PDF; incluye nombres largos y pagos cero. Con las 21 letras, el documento conserva sus páginas. |
| `ventanaCancelacionYRegistroEliminado` | Tabla con totales, cancelación del selector, exportación desde UI, rechazo de sobrescritura y limpieza cuando se elimina el registro mientras el detalle está abierto. |
| `abrirDesdeHistorialOrdenado` | Dos nombres iguales y orden cambiado siguen abriendo el ID correcto. |

Las marcas `%PDF` y `%%EOF` y el número de páginas comprueban estructura básica; no deben describirse como una revisión visual exhaustiva de cada página.

## PruebasComparador.cpp

`cuenta`, `guardar` y `boton` preparan escenario. `elegir` selecciona por ID, `valida` consulta la propiedad de estado y `resultado` obtiene el texto de un criterio.

| Caso | Qué demuestra |
|---|---|
| `servicioPermisosYDatosGuardados` | Respeta orden A/B, prohíbe misma opción/ajenos/roles inválidos/suspendidos y lee cuotas persistidas sin recalcular; rechaza cuotas inconsistentes o eliminadas. |
| `extremosYReconexion` | Compara extremos de 480 meses, pagos cero y persistencia; falla correctamente con conexión cerrada. |
| `interfazSeleccionEmpatesYBusqueda` | Nombres visibles sin ID, selección y empates, aviso de distintos montos, autocompletado, escritura sin selección, cambio rápido y conservación por ID al actualizar. |
| `vaciosErroresCambioDeCuentaYEliminacion` | Cero/una simulación, cambio de cuenta con tarea en curso, recuperación tras error y eliminación externa. Espera más de cinco segundos para demostrar que el catálogo no se refresca periódicamente. |
| `integracionGuardarYVolver` | Guardar o regresar a la pestaña no recarga un catálogo ya iniciado; el icono de actualización sí incorpora registros nuevos. |

El guardián local `Restaurar` restablece FINANCIONANTI_CONFIG tras simular archivo inexistente.

## PruebasClientes.cpp

La estructura `Trigger` retira triggers de fallo. Los helpers `cuenta`, `guardar`, `dato` y `eventos` preparan/consultan escenario; `datos` convierte una ficha a entrada editable; `ficha` consulta con autorización; `sim` localiza una simulación en el resultado y `boton` encuentra acciones.

| Caso | Qué demuestra |
|---|---|
| `permisosListadoYEstados` | Exclusión de admins del directorio, estados por último acceso/suspensión, frontera exacta de seis meses, identidad vigente, consulta sin folio y sin evento, y cambios rechazados sin folio. |
| `perfilValidacionesPersistenciaYAuditoria` | Límites compartidos, correo duplicado, misma contraseña/sin cambios, revisión obsoleta, persistencia y auditoría sin claves/folios/hashes visibles. |
| `cambioCorreoExigeCodigo`, `editorPideCodigoAlCambiarCorreo` | El correo del cliente solo cambia con su código y el folio; si falla la auditoría, el código no se gasta. |
| `simulacionesAtomicasYLectores` | Edición recalcula cuotas, comparador/detalle observan cambios, revisiones rechazan operaciones antiguas y fallos de cuotas/auditoría revierten. Baja conserva cuotas. |
| `suspensionSinCambiarAcceso` | Motivos válidos, una suspensión vigente, último acceso intacto, bloqueo de funciones del cliente y consulta/gestión administrativa autorizada. |
| `interfazFiltrosFichaYEdicion` | Búsqueda, estados, orden, ficha sin folio y edición que sí lo pide. |
| `interfazEncabezadosOrdenanYFiltran` | Los encabezados ordenan con un clic (↑/↓) y filtran con su menú; la fila «Filtros: …» y «Limpiar filtros»; sin coincidencias el encabezado sigue visible; en ventana angosta «Cliente ▾» reúne órdenes y filtro. Guarda capturas de los menús. |
| `interfazSimulacionSuspensionYEliminacion` | Interacción completa para editar condiciones, suspender y eliminar una simulación del cliente correcto. |

## PruebasAdministradores.cpp

`Trigger` elimina el disparador de fallo de eventos; `RestaurarAdmins` revierte bajas preparadas para comprobar el último administrador.

`datos` genera entradas, `cuenta` registra una identidad auxiliar, `dato` lee SQL, `eventos` cuenta auditoría, `alta` crea un admin, `editarDatos` prepara edición, `identidad` convierte ficha a sesión y `boton` encuentra controles.

| Caso | Qué demuestra |
|---|---|
| `permisosYAltaValidada` | No hay acceso administrativo cambiando solo un enum; folio propio, reglas de campos, generación única, ausencia de rol cliente y auditoría sin credenciales. |
| `edicionPropiaAjenaYSinCambios` | Editar a otro exige folio; la cuenta propia no, pero su contraseña pide la actual. También rechazo de igualdad y revisión antigua, cambio de contraseña, persistencia y folio sin regenerarse. |
| `cambioCorreoExigeCodigo` | El correo de un administrador solo cambia con su código; un folio equivocado no lo gasta. |
| `revelacionConCodigoYFotoPropia` | El folio solo se revela con el código del correo guardado: no sirve uno incorrecto, usado, de otra cuenta o de otro proceso. La foto propia no pide folio y rechaza una idéntica. |
| `fallosAtomicos` | Si falla auditoría, alta/edición/baja/revelación/foto no quedan parcialmente realizadas y no se entrega folio. |
| `eliminacionLogicaYUltimo` | No autoeliminarse, baja conserva usuario e invalida ingreso/autorizaciones, preservación del último administrador, que todavía puede revelar su folio. |
| `interfazAltaEdicionRevelacionYBaja` | Recorre directorio y diálogos, entrega de folio y acciones posteriores desde la UI. |

## PruebasApelaciones.cpp

`cuenta` crea cliente; `suspendida` lo suspende mediante servicio; `dato` lee SQL; `pendiente` encuentra la solicitud activa; `enviar` usa el episodio consultado. El `eventFilter` de la suite detecta si una tarjeta se mostró accidentalmente como ventana independiente.

| Caso | Qué demuestra |
|---|---|
| `envioValidacionesPermisos` | Roles, episodio correcto, máximo 2000, espacios/control inválidos, una pendiente por cliente, folio/respuesta al resolver y administrador de baja. |
| `rechazoReenvioAprobacion` | Rechazo conserva suspensión y permite nueva solicitud; aprobación cierra episodio; no cambia último acceso hasta reingreso operativo. |
| `obsoletasYEpisodios` | No resolver con revisión antigua ni usar una apelación de suspensión previa para otro episodio. |
| `rollbackYConcurrencia` | Fallo de auditoría revierte resolución/reactivación; dos envíos simultáneos y dos resoluciones simultáneas producen un solo éxito en cada escenario. |
| `interfazClienteYAdministrador` | Formulario restringido, límites, tarjetas, respuesta administrativa, filtros y estados visibles. |
| `loginRestringidoYReingreso` | La cuenta suspendida entra a apelaciones y, tras aprobación y nuevo login, accede a su panel habitual. |
| `mensajesLargos` | Solicitud/respuesta de longitud máxima ajustan líneas sin desplazamiento horizontal y muestran etiquetas HTML como texto literal. |

Los trabajadores de concurrencia abren conexiones distintas. El trigger local de rollback se retira al terminar su ámbito.

## PruebasActividad.cpp

`cuenta` prepara actores/clientes, `evento` inserta un evento de escenario, `filtro` crea fechas/búsqueda controladas y `dato` consulta métricas. El inicio prepara registros con fechas y responsables que permiten comprobar paginación.

| Caso | Qué demuestra |
|---|---|
| `permisosSoloLectura` | Solo administradores vigentes y no restringidos consultan; enum fingido no basta; leer no agrega eventos. |
| `fechasMetricasYPaginacion` | Intervalos, total/participantes/resueltas, ocho por página, recorrido sin duplicados y ajuste de página excesiva; rechazo de filtros inválidos. |
| `busquedaLiteralYObjetivos` | Símbolos y texto parecido a SQL se buscan como datos; filtros por responsable y objetivo/correo. |
| `instantaneasSeguras` | Filtrado recursivo de credenciales y campos no permitidos, conservación de valores admitidos, JSON inválido/vacío y acciones desconocidas. |
| `interfazFiltrosDetalleYError` | Paginación, búsqueda rápida, vacíos, detalle y manejo de errores desde el panel, con capturas de tamaño normal/reducido. |

## PruebasPresentacion.cpp

`boton` localiza acciones. El inicio obtiene una cuenta administrativa vigente de la base aislada.

| Caso | Qué demuestra |
|---|---|
| `iconoYTeclado` | Actualizar tiene icono y accesibilidad sin texto; Return/Enter confirman una sola vez con botón habilitado y no convierten Enter de un QTextEdit en confirmación. |
| `actividadComprensible` | Tabla antes/después, nombres de campos legibles, dinero/tasa/fecha y HTML escapado. |
| `ayudaYPerfil` | Ocho temas y sus documentos, ausencia de textos antiguos de integración y carga de perfil real en Mi cuenta. |
| `folioEnModulos` | Editar a un cliente o eliminar a un administrador pide folio; con uno equivocado, Return y Enter muestran el error y no cambia nada. |
| `aparienciaEnUnSoloLugar` | Todas las marcas de la hoja de estilo existen, ningún archivo define colores por su cuenta (salvo los avatares), y los iconos y la imagen del inicio de sesión cambian con el tema. |
| `temasLegibles` | Los 35 temas, con los tres estilos de botón, tienen todos sus colores y los textos se distinguen del fondo (contraste de 4.5 o más). |
| `preferenciasDeApariencia` | Tamaño, grosor y esquinas se calculan bien; lo desconocido vuelve al original; lo guardado se recupera, aunque sea de una versión anterior. Usa una carpeta temporal, no la de la persona. |
| `pantallaApariencia` | En cliente y administrador: elegir solo cambia la vista previa, «Aplicar» cambia la aplicación y «Restaurar» vuelve al original. |
| `aparienciaEnElAcceso` | El botón de la paleta se puede pulsar en los cuatro formularios y aplicar un tema antes de iniciar sesión. |
| `todoCabe` | En una ventana de 760 × 520 con la letra más grande, ningún apartado se sale ni corta sus botones; el menú pasa a iconos y regresa. En el acceso, el cursor empieza en el correo. |
| `importesYCuotasCompletas` | Importes JSON numéricos mantienen centavos; tasa se interpreta; las 480 cuotas aparecen completas y hay desplazamiento; instantánea inválida produce explicación. |

## Qué no debes concluir solo al ver estos archivos

Que existe una prueba no significa que haya pasado en el equipo actual. Tampoco un caso correcto demuestra todos los posibles escenarios. Las pruebas de integración necesitan datos/configuración y algunas escriben archivos. En esta tarea se revisó y documentó su propósito, sin ejecutarlas. Sí se verificaron los documentos, referencias y conservación de fuentes, y se compiló/probó por separado el nuevo ejemplo de consola descrito en [expo-poo.md](expo-poo.md).

**Fase 3 (05/12/2026):** `PruebasApelaciones::mensajesLargos` verifica además que la solicitud y la respuesta de 2000 caracteres miden como máximo 160 px y tienen barra de desplazamiento propia.

## AccesoPruebas.h (09/12/2026)

Cabecera compartida por las suites. `CorreoSimulado` hereda de `ServicioCorreo` y guarda el último código de cada correo en lugar de enviarlo. `AccesoPruebas` hereda de `ServicioAcceso` y completa los dos pasos de `registrar` e `ingresar`. `completarCodigo` escribe el código en la pantalla, como lo haría el usuario.

## PruebasVerificacion (09/12/2026)

Usa un correo simulado y un servidor SMTP local; no escribe a nadie.

| Caso | Qué demuestra |
|---|---|
| `envioYUsoUnico` | El código llega, se guarda protegido y solo sirve una vez. |
| `codigoLigadoACorreoYProceso` | No sirve para otro correo, proceso o identificador. |
| `intentosLimitados` | Cinco errores lo bloquean; un código mal escrito no gasta intento. |
| `vencimiento` | Pasados 10 minutos se rechaza. |
| `reenvioAnulaAnteriorYRespetaLimites` | Espera de 60 s, máximo por hora y anulación del anterior; mientras tanto se reutiliza el vigente y los ya usados no cuentan. |
| `falloDeEnvio` | Si el correo falla se puede reintentar de inmediato. |
| `disenoDelCorreo` | El diseño lleva el código y el título correctos, usa los colores y el logo del tema elegido y llega completo. |
| `protocoloSmtp`, `erroresSmtp` | Conversación SMTP, acentos, rechazos e intento de inyección. |
| `configuracionIncompleta` | Avisa si falta la cuenta en la configuración. |
| `conexionSeguraReal` | Opcional: abre la conexión cifrada con Gmail. |
