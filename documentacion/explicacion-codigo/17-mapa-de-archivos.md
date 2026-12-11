# 17 · Mapa de cobertura de archivos

Este inventario enlaza **85 archivos propios de código, pruebas, SQL, construcción y recursos de controles** de la aplicación con su explicación. No incluye binarios, archivos generados por Qt, configuraciones privadas ni imágenes PNG como si fueran código.

Cada módulo desarrolla sus tipos, funciones, métodos, estados, validaciones y bloques de trabajo. Las instrucciones repetidas de maquetación y los valores de semilla se explican por su patrón; no se duplica todo el código fuente dentro de los Markdown.

| Archivo de la aplicación | Guía principal | Contenido cubierto |
|---|---|---|
| [Acceso.cpp](../../Acceso.cpp) | [02-acceso-registro](02-acceso-registro.md) | Tipos, validaciones, autenticación y formulario |
| [Acceso.h](../../Acceso.h) | [02-acceso-registro](02-acceso-registro.md) | Tipos, validaciones, autenticación y formulario |
| [ActividadAdministrativa.cpp](../../ActividadAdministrativa.cpp) | [12-actividad-administrativa](12-actividad-administrativa.md) | Consulta, paginación, filtrado de JSON y presentación |
| [ActividadAdministrativa.h](../../ActividadAdministrativa.h) | [12-actividad-administrativa](12-actividad-administrativa.md) | Consulta, paginación, filtrado de JSON y presentación |
| [Amortizacion.cpp](../../Amortizacion.cpp) | [07-amortizacion-pdf](07-amortizacion-pdf.md) | Integridad de lectura, detalle y documento PDF |
| [Amortizacion.h](../../Amortizacion.h) | [07-amortizacion-pdf](07-amortizacion-pdf.md) | Integridad de lectura, detalle y documento PDF |
| [assets/controles/abajo.xpm](../../assets/controles/abajo.xpm) | [14-componentes-visuales](14-componentes-visuales.md) | Recurso gráfico, formato XPM y uso en Qt |
| [assets/controles/aceptado.xpm](../../assets/controles/aceptado.xpm) | [14-componentes-visuales](14-componentes-visuales.md) | Recurso gráfico, formato XPM y uso en Qt |
| [assets/controles/arriba.xpm](../../assets/controles/arriba.xpm) | [14-componentes-visuales](14-componentes-visuales.md) | Recurso gráfico, formato XPM y uso en Qt |
| [assets/controles/derecha.xpm](../../assets/controles/derecha.xpm) | [14-componentes-visuales](14-componentes-visuales.md) | Recurso gráfico, formato XPM y uso en Qt |
| [assets/controles/izquierda.xpm](../../assets/controles/izquierda.xpm) | [14-componentes-visuales](14-componentes-visuales.md) | Recurso gráfico, formato XPM y uso en Qt |
| [assets/controles/abajo-oscuro.xpm](../../assets/controles/abajo-oscuro.xpm) | [14-componentes-visuales](14-componentes-visuales.md) | Recurso gráfico, formato XPM y uso en Qt |
| [assets/controles/aceptado-claro.xpm](../../assets/controles/aceptado-claro.xpm) | [14-componentes-visuales](14-componentes-visuales.md) | Recurso gráfico, formato XPM y uso en Qt |
| [assets/controles/arriba-oscuro.xpm](../../assets/controles/arriba-oscuro.xpm) | [14-componentes-visuales](14-componentes-visuales.md) | Recurso gráfico, formato XPM y uso en Qt |
| [assets/controles/derecha-oscuro.xpm](../../assets/controles/derecha-oscuro.xpm) | [14-componentes-visuales](14-componentes-visuales.md) | Recurso gráfico, formato XPM y uso en Qt |
| [assets/controles/izquierda-oscuro.xpm](../../assets/controles/izquierda-oscuro.xpm) | [14-componentes-visuales](14-componentes-visuales.md) | Recurso gráfico, formato XPM y uso en Qt |
| [assets/acceso-figura.png](../../assets/acceso-figura.png) y [acceso-acento.png](../../assets/acceso-acento.png) | [14-componentes-visuales](14-componentes-visuales.md) | Capas de la imagen del inicio de sesión |
| [Animaciones.cpp](../../Animaciones.cpp) | [14-componentes-visuales](14-componentes-visuales.md) | Animaciones de las Entregas A y B y opcionales 16–18 (cifras de Actividad, fundido al cerrar sesión): diálogos, páginas, sacudida, botón ocupado, cifras, salidas, resaltado, icono que gira y desplazamiento suave |
| [Animaciones.h](../../Animaciones.h) | [14-componentes-visuales](14-componentes-visuales.md) | Interfaz de las animaciones y la clase `CifraAnimada` |
| [AvatarUsuario.h](../../AvatarUsuario.h) | [04-perfil-fotografia](04-perfil-fotografia.md) | Edición, persistencia, recorte y avatar (foto, iniciales o silueta; fundido cruzado al cambiar foto) |
| [bd/Financionanti.sql](../../bd/Financionanti.sql) | [15-base-de-datos](15-base-de-datos.md) | Cada tabla, columna, relación y grupo de INSERT |
| [CampoContrasena.h](../../CampoContrasena.h) | [14-componentes-visuales](14-componentes-visuales.md) | Control reutilizable: constructor, métodos y eventos |
| [CampoMonto.h](../../CampoMonto.h) | [14-componentes-visuales](14-componentes-visuales.md) | Monto con comas automáticas (validador que reescribe el texto) |
| [CampoNacimiento.h](../../CampoNacimiento.h) | [14-componentes-visuales](14-componentes-visuales.md) | Control reutilizable: constructor, métodos y eventos |
| [CamposNombre.h](../../CamposNombre.h) | [14-componentes-visuales](14-componentes-visuales.md) | Control reutilizable: constructor, métodos y eventos |
| [CMakeLists.txt](../../CMakeLists.txt) | [01-arranque-conexion-compilacion](01-arranque-conexion-compilacion.md) | Arranque, configuración, tareas o construcción |
| [ComparadorSimulaciones.cpp](../../ComparadorSimulaciones.cpp) | [08-comparador](08-comparador.md) | Lectura conjunta, selección, estados y criterios |
| [ComparadorSimulaciones.h](../../ComparadorSimulaciones.h) | [08-comparador](08-comparador.md) | Lectura conjunta, selección, estados y criterios |
| [ComponentesVisuales.h](../../ComponentesVisuales.h) | [14-componentes-visuales](14-componentes-visuales.md) | Avisos breves, estados vacíos y tablas uniformes |
| [EstructuraPanel.h](../../EstructuraPanel.h) | [14-componentes-visuales](14-componentes-visuales.md) | Barra lateral con iconos y bloque del usuario, encabezado único de página, listas en filas y paginación; franja de navegación animada y filas «fantasma» de carga |
| [ConexionBD.cpp](../../ConexionBD.cpp) | [01-arranque-conexion-compilacion](01-arranque-conexion-compilacion.md) | Arranque, configuración, tareas o construcción |
| [ConexionBD.h](../../ConexionBD.h) | [01-arranque-conexion-compilacion](01-arranque-conexion-compilacion.md) | Arranque, configuración, tareas o construcción |
| [ContenidoAyuda.h](../../ContenidoAyuda.h) | [13-ayuda](13-ayuda.md) | Textos, temas, glosario, iconos y navegación interna |
| [controles.qrc](../../controles.qrc) | [14-componentes-visuales](14-componentes-visuales.md) | Recurso gráfico, formato XPM y uso en Qt |
| [Correo.cpp](../../Correo.cpp) | [01-arranque-conexion-compilacion](01-arranque-conexion-compilacion.md) | Envío de correo por SMTP cifrado |
| [Correo.h](../../Correo.h) | [01-arranque-conexion-compilacion](01-arranque-conexion-compilacion.md) | Envío de correo por SMTP cifrado |
| [PlantillaCorreo.cpp](../../PlantillaCorreo.cpp) | [01-arranque-conexion-compilacion](01-arranque-conexion-compilacion.md) | Diseño del correo |
| [PlantillaCorreo.h](../../PlantillaCorreo.h) | [01-arranque-conexion-compilacion](01-arranque-conexion-compilacion.md) | Diseño del correo |
| [ServicioVerificacion.cpp](../../ServicioVerificacion.cpp) | [01-arranque-conexion-compilacion](01-arranque-conexion-compilacion.md) | Códigos de verificación |
| [ServicioVerificacion.h](../../ServicioVerificacion.h) | [01-arranque-conexion-compilacion](01-arranque-conexion-compilacion.md) | Códigos de verificación |
| [pruebas/PruebasVerificacion.cpp](../../pruebas/PruebasVerificacion.cpp) | [16-pruebas](16-pruebas.md) | Códigos y envío de correo |
| [DetalleActividad.h](../../DetalleActividad.h) | [12-actividad-administrativa](12-actividad-administrativa.md) | Consulta, paginación, filtrado de JSON y presentación |
| [ConfirmarCorreo.h](../../ConfirmarCorreo.h) | [04-perfil-fotografia](04-perfil-fotografia.md) | Pide en una ventana el código del correo (cambiar el correo o revelar el folio) |
| [DialogoConfirmacion.h](../../DialogoConfirmacion.h) | [14-componentes-visuales](14-componentes-visuales.md) | Confirmaciones con folio: resumen, folio con ojito y barra fija |
| [EditarPerfil.h](../../EditarPerfil.h) | [04-perfil-fotografia](04-perfil-fotografia.md) | Edición, persistencia, recorte y avatar |
| [FichaPersona.h](../../FichaPersona.h) | [14-componentes-visuales](14-componentes-visuales.md) | Fichas, editores, barra de diálogo y unidades en campos |
| [FiltrosClientes.h](../../FiltrosClientes.h) | [09-gestion-clientes](09-gestion-clientes.md) | Fichas, autorización, edición, suspensión y filtros en los encabezados de la tabla |
| [FondoAcceso.h](../../FondoAcceso.h) | [14-componentes-visuales](14-componentes-visuales.md) | Control reutilizable: constructor, métodos y eventos |
| [FotoPerfil.h](../../FotoPerfil.h) | [04-perfil-fotografia](04-perfil-fotografia.md) | Edición, persistencia, recorte y avatar |
| [GestionAdministradores.cpp](../../GestionAdministradores.cpp) | [10-gestion-administradores](10-gestion-administradores.md) | Altas, bajas, revisiones, folios y diálogos |
| [GestionAdministradores.h](../../GestionAdministradores.h) | [10-gestion-administradores](10-gestion-administradores.md) | Altas, bajas, revisiones, folios y diálogos |
| [GestionApelaciones.cpp](../../GestionApelaciones.cpp) | [11-apelaciones](11-apelaciones.md) | Episodios, solicitud, resolución e interfaz |
| [GestionApelaciones.h](../../GestionApelaciones.h) | [11-apelaciones](11-apelaciones.md) | Episodios, solicitud, resolución e interfaz |
| [GestionClientes.cpp](../../GestionClientes.cpp) | [09-gestion-clientes](09-gestion-clientes.md) | Fichas, autorización, edición, suspensión y filtros |
| [GestionClientes.h](../../GestionClientes.h) | [09-gestion-clientes](09-gestion-clientes.md) | Fichas, autorización, edición, suspensión y filtros |
| [HistorialSimulaciones.cpp](../../HistorialSimulaciones.cpp) | [06-historial](06-historial.md) | Listado, propiedad, ordenación y baja lógica |
| [HistorialSimulaciones.h](../../HistorialSimulaciones.h) | [06-historial](06-historial.md) | Listado, propiedad, ordenación y baja lógica |
| [IconosVisuales.h](../../IconosVisuales.h) | [13-ayuda](13-ayuda.md) | Iconos vectoriales (`dibujarIcono`), recuadro de icono e iconos de la barra lateral |
| [main.cpp](../../main.cpp) | [01-arranque-conexion-compilacion](01-arranque-conexion-compilacion.md) | Arranque, configuración, tareas o construcción |
| [MarcaFinancionanti.h](../../MarcaFinancionanti.h) | [14-componentes-visuales](14-componentes-visuales.md) | Control reutilizable: constructor, métodos y eventos |
| [PanelAdministrador.h](../../PanelAdministrador.h) | [03-navegacion-paneles](03-navegacion-paneles.md) | Navegación y composición; Inicio también en 05 y perfil en 04 |
| [PanelPrincipal.cpp](../../PanelPrincipal.cpp) | [03-navegacion-paneles](03-navegacion-paneles.md) | Navegación y composición; Inicio también en 05 y perfil en 04 |
| [PanelPrincipal.h](../../PanelPrincipal.h) | [03-navegacion-paneles](03-navegacion-paneles.md) | Navegación y composición; Inicio también en 05 y perfil en 04 |
| [PantallaAyuda.h](../../PantallaAyuda.h) | [13-ayuda](13-ayuda.md) | Textos, temas, glosario, iconos y navegación interna |
| [PantallaCodigo.cpp](../../PantallaCodigo.cpp) | [02-acceso-registro](02-acceso-registro.md) | Código del correo: campo, cuenta regresiva y reenvío |
| [PantallaCodigo.h](../../PantallaCodigo.h) | [02-acceso-registro](02-acceso-registro.md) | Código del correo: campo, cuenta regresiva y reenvío |
| [PantallaLogin.cpp](../../PantallaLogin.cpp) | [02-acceso-registro](02-acceso-registro.md) | Tipos, validaciones, autenticación y formulario |
| [PantallaLogin.h](../../PantallaLogin.h) | [02-acceso-registro](02-acceso-registro.md) | Tipos, validaciones, autenticación y formulario |
| [PantallaRegistro.cpp](../../PantallaRegistro.cpp) | [02-acceso-registro](02-acceso-registro.md) | Tipos, validaciones, autenticación y formulario |
| [PantallaRegistro.h](../../PantallaRegistro.h) | [02-acceso-registro](02-acceso-registro.md) | Tipos, validaciones, autenticación y formulario |
| [PantallaRestablecer.cpp](../../PantallaRestablecer.cpp) | [02-acceso-registro](02-acceso-registro.md) | «¿Olvidaste tu contraseña?» |
| [PantallaRestablecer.h](../../PantallaRestablecer.h) | [02-acceso-registro](02-acceso-registro.md) | «¿Olvidaste tu contraseña?» |
| [Perfil.cpp](../../Perfil.cpp) | [04-perfil-fotografia](04-perfil-fotografia.md) | Edición, persistencia, recorte y avatar |
| [Presentacion.h](../../Presentacion.h) | [14-componentes-visuales](14-componentes-visuales.md) | Control reutilizable: constructor, métodos y eventos |
| [pruebas/AccesoPruebas.h](../../pruebas/AccesoPruebas.h) | [16-pruebas](16-pruebas.md) | Correo simulado y acceso completo para las pruebas |
| [pruebas/PruebasAcceso.cpp](../../pruebas/PruebasAcceso.cpp) | [16-pruebas](16-pruebas.md) | Casos, auxiliares, preparación y limpieza de esta suite |
| [pruebas/PruebasActividad.cpp](../../pruebas/PruebasActividad.cpp) | [16-pruebas](16-pruebas.md) | Casos, auxiliares, preparación y limpieza de esta suite |
| [pruebas/PruebasAdministradores.cpp](../../pruebas/PruebasAdministradores.cpp) | [16-pruebas](16-pruebas.md) | Casos, auxiliares, preparación y limpieza de esta suite |
| [pruebas/PruebasAmortizacion.cpp](../../pruebas/PruebasAmortizacion.cpp) | [16-pruebas](16-pruebas.md) | Casos, auxiliares, preparación y limpieza de esta suite |
| [pruebas/PruebasApelaciones.cpp](../../pruebas/PruebasApelaciones.cpp) | [16-pruebas](16-pruebas.md) | Casos, auxiliares, preparación y limpieza de esta suite |
| [pruebas/PruebasClientes.cpp](../../pruebas/PruebasClientes.cpp) | [16-pruebas](16-pruebas.md) | Casos, auxiliares, preparación y limpieza de esta suite |
| [pruebas/PruebasComparador.cpp](../../pruebas/PruebasComparador.cpp) | [16-pruebas](16-pruebas.md) | Casos, auxiliares, preparación y limpieza de esta suite |
| [pruebas/PruebasHistorial.cpp](../../pruebas/PruebasHistorial.cpp) | [16-pruebas](16-pruebas.md) | Casos, auxiliares, preparación y limpieza de esta suite |
| [pruebas/PruebasPresentacion.cpp](../../pruebas/PruebasPresentacion.cpp) | [16-pruebas](16-pruebas.md) | Casos, auxiliares, preparación y limpieza de esta suite |
| [pruebas/PruebasSimulador.cpp](../../pruebas/PruebasSimulador.cpp) | [16-pruebas](16-pruebas.md) | Casos, auxiliares, preparación y limpieza de esta suite |
| [SelectorDesplegable.h](../../SelectorDesplegable.h) | [14-componentes-visuales](14-componentes-visuales.md) | Control reutilizable: constructor, métodos y eventos |
| [ServicioActividad.cpp](../../ServicioActividad.cpp) | [12-actividad-administrativa](12-actividad-administrativa.md) | Consulta, paginación, filtrado de JSON y presentación |
| [ServicioActividad.h](../../ServicioActividad.h) | [12-actividad-administrativa](12-actividad-administrativa.md) | Consulta, paginación, filtrado de JSON y presentación |
| [ServicioAdministradores.cpp](../../ServicioAdministradores.cpp) | [10-gestion-administradores](10-gestion-administradores.md) | Altas, bajas, revisiones, folios y diálogos |
| [ServicioAdministradores.h](../../ServicioAdministradores.h) | [10-gestion-administradores](10-gestion-administradores.md) | Altas, bajas, revisiones, folios y diálogos |
| [ServicioApelaciones.cpp](../../ServicioApelaciones.cpp) | [11-apelaciones](11-apelaciones.md) | Episodios, solicitud, resolución e interfaz |
| [ServicioApelaciones.h](../../ServicioApelaciones.h) | [11-apelaciones](11-apelaciones.md) | Episodios, solicitud, resolución e interfaz |
| [ServicioClientes.cpp](../../ServicioClientes.cpp) | [09-gestion-clientes](09-gestion-clientes.md) | Fichas, autorización, edición, suspensión y filtros |
| [ServicioClientes.h](../../ServicioClientes.h) | [09-gestion-clientes](09-gestion-clientes.md) | Fichas, autorización, edición, suspensión y filtros |
| [ServicioComparador.cpp](../../ServicioComparador.cpp) | [08-comparador](08-comparador.md) | Lectura conjunta, selección, estados y criterios |
| [ServicioComparador.h](../../ServicioComparador.h) | [08-comparador](08-comparador.md) | Lectura conjunta, selección, estados y criterios |
| [ServicioHistorial.cpp](../../ServicioHistorial.cpp) | [06-historial](06-historial.md) | Listado, propiedad, ordenación y baja lógica |
| [ServicioHistorial.h](../../ServicioHistorial.h) | [06-historial](06-historial.md) | Listado, propiedad, ordenación y baja lógica |
| [Simulador.cpp](../../Simulador.cpp) | [05-simulador](05-simulador.md) | Tipos, validación, fórmula y persistencia de cuotas |
| [Simulador.h](../../Simulador.h) | [05-simulador](05-simulador.md) | Tipos, validación, fórmula y persistencia de cuotas |
| [TareaAcceso.h](../../TareaAcceso.h) | [01-arranque-conexion-compilacion](01-arranque-conexion-compilacion.md) | Arranque, configuración, tareas o construcción |
| [Apariencia.h](../../Apariencia.h) y [Apariencia.cpp](../../Apariencia.cpp) | [19-apariencia](19-apariencia.md) | Temas, letras y preferencias de diseño |
| [PantallaApariencia.h](../../PantallaApariencia.h) y [PantallaApariencia.cpp](../../PantallaApariencia.cpp) | [19-apariencia](19-apariencia.md) | Apartado «Apariencia» |
| [VistaPrevia.h](../../VistaPrevia.h) | [19-apariencia](19-apariencia.md) | Pantalla en miniatura con el diseño elegido |
| [SelectorIconos.h](../../SelectorIconos.h) y [SelectorIconos.cpp](../../SelectorIconos.cpp) | [19-apariencia](19-apariencia.md) | Grupo de botones con icono |
| [IconosApariencia.h](../../IconosApariencia.h) | [19-apariencia](19-apariencia.md) | Dibujo de cada icono de «Apariencia» |
| [DibujoFondo.h](../../DibujoFondo.h) y [DibujoFondo.cpp](../../DibujoFondo.cpp) | [19-apariencia](19-apariencia.md) | Fondos y sombras |
| [Tema.h](../../Tema.h) | [14-componentes-visuales](14-componentes-visuales.md) | Control reutilizable: constructor, métodos y eventos |
| [TerminosRegistro.h](../../TerminosRegistro.h) | [02-acceso-registro](02-acceso-registro.md) | Tipos, validaciones, autenticación y formulario |
| [VentanaAcceso.cpp](../../VentanaAcceso.cpp) | [03-navegacion-paneles](03-navegacion-paneles.md) | Navegación y composición; Inicio también en 05 y perfil en 04 |
| [VentanaAcceso.h](../../VentanaAcceso.h) | [03-navegacion-paneles](03-navegacion-paneles.md) | Navegación y composición; Inicio también en 05 y perfil en 04 |
| [VentanaAmortizacion.cpp](../../VentanaAmortizacion.cpp) | [07-amortizacion-pdf](07-amortizacion-pdf.md) | Integridad de lectura, detalle y documento PDF |
| [VentanaAmortizacion.h](../../VentanaAmortizacion.h) | [07-amortizacion-pdf](07-amortizacion-pdf.md) | Integridad de lectura, detalle y documento PDF |

## Bloques compartidos entre guías

- **PanelPrincipal.cpp:** navegación/auxiliares en 03; formulario, lambdas y EstadoCalculo en 05; PerfilCuenta y actualización de identidad en 03/04.
- **Acceso.h:** tipos comunes y servicio en 02; implementación de actualizarPerfil/guardarFoto en 04.
- **Amortizacion.h:** contrato y lectores en 07; razones y usos de friend en 18.
- **PantallaAyuda.h:** IconoTema, RejillaTemas y PantallaAyuda completos en 13.
- **Presentacion.h:** icono, teclado, escape, HTML y lectura en 14; uso del formato de auditoría en 12.
- **CMakeLists.txt:** todos los objetivos y configuración repetida de pruebas en 01; significado de cada suite en 16.
- **Assets PNG y referencias:** función de cada grupo en 14. No contienen métodos C++.
- **Documentos generales anteriores:** sistema/requisitos, frontend, backend, base de datos y acuerdos siguen siendo la documentación de proyecto; no son ejecutables.

## Material nuevo de exposición, fuera de la aplicación

| Archivo | Explicación |
|---|---|
| [ejemplo-poo/FinancionantiPOO.h](ejemplo-poo/FinancionantiPOO.h) | Cabecera de entrada que incluye el modelo del diagrama. |
| [ejemplo-poo/Usuario.h](ejemplo-poo/Usuario.h) | Base abstracta, identidad, perfil y contrato de rol/permisos. |
| [ejemplo-poo/Cliente.h](ejemplo-poo/Cliente.h) | Especialización de usuario, historial y creación de simulaciones. |
| [ejemplo-poo/Administrador.h](ejemplo-poo/Administrador.h) | Especialización de usuario, folio ficticio y gestión de objetos. |
| [ejemplo-poo/Prestamo.h](ejemplo-poo/Prestamo.h) | Condiciones financieras privadas y validación. |
| [ejemplo-poo/Cuota.h](ejemplo-poo/Cuota.h) | Datos privados de cada pago y consultas públicas. |
| [ejemplo-poo/CalculadoraPrestamos.h](ejemplo-poo/CalculadoraPrestamos.h) | Amistad con Prestamo y Cuota, mensualidad, amortización y sumas. |
| [ejemplo-poo/Simulacion.h](ejemplo-poo/Simulacion.h) | Composición de condiciones/cuotas y estado de los resultados. |
| [ejemplo-poo/Historial.h](ejemplo-poo/Historial.h) | Arreglo de referencias, consultas, búsqueda y eliminación lógica. |
| [ejemplo-poo/Comparador.h](ejemplo-poo/Comparador.h) | Selección de simulaciones y comparación por criterios. |
| [ejemplo-poo/README.md](ejemplo-poo/README.md) | Explicación de cada atributo y método de las diez cabeceras. |
| [expo-poo.md](expo-poo.md) | Exposición principal independiente de Qt, diagrama, guion y preguntas. |
| [18-poo-en-la-aplicacion.md](18-poo-en-la-aplicacion.md) | Evidencias de POO en las fuentes originales; distingue lo implementado del ejemplo didáctico. |

Estas diez cabeceras no se añaden a CMake, no incluyen archivos funcionales del programa y no acceden a MySQL. El ejemplo anterior se sustituyó; no hay archivo `.cpp` ni `main` en el material actual de exposición.
