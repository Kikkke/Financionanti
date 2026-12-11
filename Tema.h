#pragma once
#include "Apariencia.h"

// Hoja de estilo de toda la aplicación. Los nombres entre llaves son colores de Apariencia.cpp.
inline QString hojaEstilo(const Apariencia &apariencia = Apariencia::actual())
{
    return apariencia.aplicar(QStringLiteral(R"(
        QWidget { background: {fondo}; color: {titulo}; font-family: '{letra}'; font-size: 14px; font-weight: 400; }
        QLabel#title, QLabel#brand, QLabel#brandAccess, QLabel#brandSidebar, QLabel#brandSlogan, QLabel#section { font-family: '{letraTitulos}', '{letra}'; }
        QLabel#metric, QLabel#metricAccent { font-family: '{letraCantidades}', '{letra}'; }
        QFrame#sidebar { background: {barra}; border-right: 1px solid {linea}; }
        QFrame#card { background: {tarjeta}; border: 1px solid {tarjetaLados}; border-top-color: {tarjetaArriba}; border-bottom-color: {tarjetaAbajo}; border-radius: {r16}; }
        QFrame#card QLabel { background: transparent; }
        QLabel#title { font-size: 26px; font-weight: 600; }
        QLabel#brand { font-size: 18px; font-weight: 700; letter-spacing: 2px; }
        QLabel#brandAccess { font-size: 23px; font-weight: 600; }
        QLabel#brandSidebar { font-size: 17px; font-weight: 600; }
        QLabel#avatarAdmin { background: {acentoSuave}; color: {acento}; border: 1px solid {acentoBorde}; border-radius: 20px; font-size: 20px; font-weight: 600; }
        QLabel#brandSlogan { font-size: 30px; font-weight: 600; }
        QLabel#passwordHint { color: {acento}; font-size: 12px; }
        QLabel#sampleNotice { color: {acentoTenue}; font-size: 12px; background: {acentoFondo}; border-radius: {r8}; padding: 10px; }
        QWidget#dashboard QPushButton#quickTerm { padding: 7px 6px; font-size: 12px; }
        QWidget#dashboard QPushButton#helpLink { background: transparent; border: none; color: {acento}; text-align: left; padding: 8px 0; }
        QWidget#dashboard QPushButton#helpLink:focus { border: 1px solid {acento}; }
        QLabel#muted { color: {tenue}; }
        QLabel#metric { font-size: 25px; font-weight: 600; }
        QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox { background: {campo}; border: 1px solid {borde}; border-radius: {r8}; padding: 11px; selection-background-color: {titulo}; selection-color: {fondo}; }
        QLineEdit:focus, QComboBox:focus, QSpinBox:focus, QDoubleSpinBox:focus { border: 1px solid {acento}; }
        QPushButton { background: {boton}; border: 1px solid {botonBorde}; border-radius: {r8}; padding: 11px 16px; font-weight: 600; }
        QPushButton:hover { background: {acentoSuave}; border-color: {acento}; }
        QPushButton:focus { border: 1px solid {acento}; }
        QPushButton:checked { background: {acentoFondo}; color: {titulo}; border-color: {acento}; }
        QPushButton#primary { background: {principalFondo}; color: {principalTexto}; border-color: {principalBorde}; }
        QPushButton#primary:hover { background: {principalFondoActivo}; color: {principalTextoActivo}; border-color: {principalBordeActivo}; }
        QPushButton:disabled { background: {realceFuerte}; color: {apagado}; border-color: {lineaFuerte}; }
        QTableWidget { background: {tabla}; alternate-background-color: {realce}; border: 1px solid {linea}; border-radius: {r8}; gridline-color: {lineaFuerte}; selection-background-color: {acentoMedio}; selection-color: {titulo}; }
        QHeaderView::section { background: {realce}; color: {tenue}; padding: 10px 12px; border: none; border-bottom: 1px solid {lineaFuerte}; font-size: 12px; font-weight: 600; }
        QLabel { background: transparent; }
        QLabel#eyebrow { color: {acento}; font-size: 12px; font-weight: 600; letter-spacing: 2px; }
        QFrame#sidebar QPushButton { text-align: left; background: transparent; border: 1px solid transparent; padding: 12px; }
        QFrame#sidebar QPushButton:hover { background: {realceFuerte}; }
        QFrame#sidebar QPushButton:checked { background: {acentoSuave}; color: {acentoEnlace}; border-color: {acentoBorde}; }
        QWidget#page { background: transparent; }
        QWidget#activityFilterGroup { background: transparent; }
        QWidget#activityFilterGroup QComboBox, QWidget#activityFilterGroup QDateEdit { padding: 7px 40px 7px 10px; }
        QWidget#helpContent { background: transparent; }
        QWidget#comparisonContent { background: transparent; }
        QLabel#comparisonNotice, QLabel#estadoComparador { background: {acentoFondo}; color: {acentoTenue}; border: 1px solid {acentoMedio}; border-radius: {r8}; padding: 12px; }
        QWidget#comparisonContent QComboBox QLineEdit { background: transparent; border: none; padding: 0; }
        QPushButton#topicCard { background: {tarjeta}; border: 1px solid {tarjetaArriba}; border-radius: {r16}; text-align: left; }
        QPushButton#topicCard:hover { background: {realceFuerte}; border-color: {acento}; }
        QPushButton#topicCard:focus { border: 2px solid {acento}; }
        QPushButton#topicCard:pressed { background: {acentoSuave}; }
        QPushButton#topicCard QLabel { background: transparent; border: none; }
        QLabel#topicLink { color: {acento}; font-size: 13px; font-weight: 600; }
        QWidget#topicIcon { background: transparent; }
        QWidget#historyActionCell { background: transparent; }
        QPushButton#deleteRow { background: transparent; color: {tenue}; border: 1px solid transparent; border-radius: {r6}; padding: 0; font-size: 24px; }
        QPushButton#deleteRow:hover, QPushButton#deleteRow:focus { background: {acentoSuave}; color: {acento}; border-color: {acento}; }
        QFrame#topbar { background: {barra}; border-bottom: 1px solid {linea}; }
        QLabel#section, QLabel#resultadoComparador0, QLabel#resultadoComparador1, QLabel#resultadoComparador2, QLabel#resultadoComparador3 { font-size: 17px; font-weight: 600; }
        QLabel#caption { font-size: 12px; color: {apagado}; }
        QLabel#badge { font-size: 11px; font-weight: 600; color: {acentoTenue}; background: {acentoFondo}; border: 1px solid {acentoMedio}; border-radius: {p11}; padding: 4px 10px; }
        QLabel#metricAccent { font-size: 29px; font-weight: 600; color: {acento}; }
        QPushButton#primary:disabled, QFrame#card QPushButton#primary:disabled, QFrame#authCard QPushButton#primary:disabled { background: {acentoFondo}; color: {apagado}; border-color: {acentoMedio}; }
        QWidget#dashboard QLineEdit, QWidget#dashboard QComboBox,
        QWidget#dashboard QSpinBox, QWidget#dashboard QDoubleSpinBox { padding: 7px 10px; }
        QWidget#dashboard QPushButton { padding: 9px 12px; }
        QWidget#assetIllustration { background: transparent; }
        QComboBox QAbstractItemView { background: {campo}; color: {titulo}; selection-background-color: {acentoMedio}; selection-color: {titulo}; border: 1px solid {acentoBorde}; }
        QScrollBar:vertical { background: {tabla}; width: 10px; margin: 0; }
        QScrollBar::handle:vertical { background: {acentoBorde}; border-radius: {p5}; min-height: 30px; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: transparent; }
        QScrollArea { border: none; }
        QScrollArea#areaTransparente, QScrollArea#areaTransparente > QWidget#qt_scrollarea_viewport { background: transparent; }
        QToolTip { background: {titulo}; color: {fondo}; }
        QWidget#access, QFrame#illustration, QStackedWidget#authStack,
        QStackedWidget#authStack QWidget { background: transparent; }
        QFrame#illustration QLabel { background: transparent; }
        QFrame#authCard { background: {tarjeta}; border: 1px solid {tarjetaBorde}; border-radius: {r20}; }
        QLabel#hero { font-size: 37px; font-weight: 600; }
        QFrame#authCard QLabel#title { font-size: 28px; }
        QFrame#authCard QLabel#muted { color: {tenue}; font-size: 12px; }
        QFrame#authCard QLineEdit { background: {campo}; border: 1px solid {borde}; border-radius: {r8}; padding: 11px; }
        QFrame#authCard QLineEdit:focus { border-color: {acento}; }
        QFrame#authCard QPushButton { background: {boton}; border: 1px solid {botonBorde}; border-radius: {r8}; }
        QFrame#authCard QPushButton:hover { background: {acentoSuave}; border-color: {acento}; }
        QFrame#authCard QPushButton#primary { background: {principalFondo}; border-color: {principalBorde}; color: {principalTexto}; }
        QFrame#authCard QPushButton#primary:hover { background: {principalFondoActivo}; color: {principalTextoActivo}; border-color: {principalBordeActivo}; }
        QFrame#authCard QPushButton:disabled { background: {realceFuerte}; color: {apagado}; border-color: {lineaFuerte}; }
        QFrame#authCard QPushButton#link { background: transparent; border: none; color: {acentoEnlace}; padding: 8px; }
        QFrame#authCard QPushButton#reenviarCodigo { background: transparent; border: 1px solid transparent; color: {acentoEnlace}; padding: 8px; }
        QFrame#authCard QPushButton#reenviarCodigo:disabled { color: {apagado}; }
        QFrame#authCard QPushButton#reenviarCodigo[focoTeclado="true"] { border: 1px solid {acento}; border-radius: {r6}; }
        QFrame#authCard QLineEdit#codigoVerificacion { font-size: 24px; font-weight: 600; letter-spacing: 8px; padding: 10px; }
        QFrame#authCard QLabel#correoCodigo { font-size: 15px; font-weight: 600; }

        /* Controles con indicadores propios, independientes del tema de Windows. */
        QDateEdit { background: {campo}; border: 1px solid {borde}; border-radius: {r8}; padding: 11px; padding-right: 40px; }
        QDateEdit:focus { border-color: {acento}; }
        /* Registro compacto: los siete campos, la casilla y «Crear cuenta» caben a 1180 × 820. */
        QWidget#registroContenido QLineEdit { padding: 8px 11px; }
        QWidget#registroContenido QDateEdit { padding: 8px 40px 8px 11px; }
        QWidget#registroContenido QPushButton#link { padding: 4px; }
        QComboBox, QSpinBox, QDoubleSpinBox { padding-right: 40px; }
        QWidget#dashboard QComboBox, QWidget#dashboard QSpinBox, QWidget#dashboard QDoubleSpinBox { padding-right: 40px; }
        QComboBox:hover, QDateEdit:hover { border-color: {acentoApagado}; }
        QComboBox::drop-down, QDateEdit::drop-down { subcontrol-origin: border; subcontrol-position: top right; width: 32px; border-left: 1px solid {borde}; border-top-right-radius: {r8}; border-bottom-right-radius: {r8}; background: {realceFuerte}; }
        QComboBox::drop-down:hover, QDateEdit::drop-down:hover { background: {acentoMedio}; }
        QComboBox::down-arrow, QDateEdit::down-arrow { image: url(:/controles/abajo{flecha}.xpm); width: 12px; height: 12px; }
        QComboBox QAbstractItemView { padding: 6px; outline: 0; border: 1px solid {acentoBorde}; border-radius: {r8}; background: {campo}; selection-background-color: {acentoMedio}; selection-color: {titulo}; }
        QComboBox QAbstractItemView::item { min-height: 32px; padding: 4px 10px; }
        QSpinBox::up-button, QDoubleSpinBox::up-button { subcontrol-origin: border; subcontrol-position: top right; width: 30px; background: {realceFuerte}; border-left: 1px solid {borde}; border-top-right-radius: {r8}; }
        QSpinBox::down-button, QDoubleSpinBox::down-button { subcontrol-origin: border; subcontrol-position: bottom right; width: 30px; background: {realceFuerte}; border-left: 1px solid {borde}; border-top: 1px solid {borde}; border-bottom-right-radius: {r8}; }
        QSpinBox::up-button:hover, QDoubleSpinBox::up-button:hover, QSpinBox::down-button:hover, QDoubleSpinBox::down-button:hover { background: {acentoMedio}; }
        QSpinBox::up-arrow, QDoubleSpinBox::up-arrow { image: url(:/controles/arriba{flecha}.xpm); width: 12px; height: 12px; }
        QSpinBox::down-arrow, QDoubleSpinBox::down-arrow { image: url(:/controles/abajo{flecha}.xpm); width: 12px; height: 12px; }
        QCalendarWidget { background: {tarjeta}; color: {titulo}; }
        QCalendarWidget QWidget#qt_calendar_navigationbar { background: {acentoFondo}; padding: 6px; }
        QCalendarWidget QToolButton { color: {titulo}; background: transparent; border: 1px solid transparent; border-radius: {r6}; padding: 7px; font-weight: 600; }
        QCalendarWidget QToolButton:hover { background: {acentoMedio}; border-color: {acento}; }
        QCalendarWidget QToolButton#qt_calendar_prevmonth { qproperty-icon: url(:/controles/izquierda{flecha}.xpm); }
        QCalendarWidget QToolButton#qt_calendar_nextmonth { qproperty-icon: url(:/controles/derecha{flecha}.xpm); }
        QCalendarWidget QMenu { background: {boton}; color: {titulo}; border: 1px solid {acentoBorde}; }
        QCalendarWidget QMenu::item { padding: 8px 20px; }
        QCalendarWidget QMenu::item:selected { background: {acentoMedio}; }
        QCalendarWidget QAbstractItemView { background: {tarjeta}; alternate-background-color: {realceFuerte}; color: {titulo}; selection-background-color: {acento}; selection-color: {sobreAcento}; outline: 0; border: 1px solid {borde}; font-size: 14px; }
        QCalendarWidget QAbstractItemView:disabled { color: {desactivado}; }

        QListView#selectorOpciones { background: {campo}; color: {titulo}; border: 1px solid {acentoBorde}; border-radius: {r8}; padding: 4px; outline: 0; }
        QListView#selectorOpciones::item { padding: 4px 10px; min-height: 28px; border-radius: {r4}; }
        QListView#selectorOpciones::item:hover { background: {acentoSuave}; color: {titulo}; }
        QListView#selectorOpciones::item:selected { background: {acentoMedio}; color: {titulo}; }
        QListView#selectorOpciones QScrollBar:vertical { background: {realceFuerte}; width: 12px; margin: 4px 1px; }
        QListView#selectorOpciones QScrollBar::handle:vertical { background: {acento}; min-height: 28px; border-radius: {p5}; }
        QListView#selectorOpciones QScrollBar::handle:vertical:hover { background: {acentoEnlace}; }

        /* Jerarquía de botones: el principal según el estilo elegido en «Apariencia» y peligro con contorno rojo. */
        QPushButton[rol="principal"] { background: {principalFondo}; color: {principalTexto}; border-color: {principalBorde}; }
        QPushButton[rol="principal"]:hover { background: {principalFondoActivo}; color: {principalTextoActivo}; border-color: {principalBordeActivo}; }
        QPushButton[rol="principal"]:focus { border: 2px solid {acentoBrillo}; }
        QPushButton#agregarAdmin { border-radius: {r12}; padding: 0 20px; }
        QPushButton[rol="principal"]:disabled { background: {acentoFondo}; color: {apagado}; border-color: {acentoMedio}; }
        QPushButton[rol="peligro"] { background: transparent; color: {peligro}; border: 1px solid {peligroBorde}; }
        QPushButton[rol="peligro"]:hover { background: {peligroFondo}; color: {peligro}; border-color: {peligroRealce}; }
        QPushButton[rol="peligro"]:focus { border: 1px solid {acento}; }
        QPushButton[rol="peligro"]:disabled { background: {realceFuerte}; color: {apagado}; border-color: {lineaFuerte}; }

        /* Mi cuenta y Acerca de: nombres exclusivos para no alterar acceso ni otros módulos. */
        QWidget#rejillaAdaptable, QWidget#cuerpoTema { background: transparent; }
        QFrame#barraDialogo { background: {barra}; border: none; border-top: 1px solid {linea}; }
        QFrame#barraDialogo QLabel { background: transparent; color: {peligro}; }
        QLabel#nombreFicha { font-size: 21px; font-weight: 600; }
        QFrame#iconTile { background: {acentoFondo}; border: 1px solid {acentoMedio}; border-radius: {r12}; }
        QFrame#infoTile, QFrame#panelCuenta { background: {realce}; border: 1px solid {lineaFuerte}; border-radius: {r12}; }
        QFrame#infoTile QLabel, QFrame#panelCuenta QLabel { background: transparent; border: none; }
        QLabel#infoValue { font-size: 15px; font-weight: 600; color: {titulo}; }
        QPushButton[rol="peligroLleno"] { background: {peligroLleno}; color: {sobreLleno}; border-color: {peligroLleno}; }
        QPushButton[rol="peligroLleno"]:hover { background: {peligroRealce}; border-color: {peligroRealce}; }
        QPushButton[rol="peligroLleno"]:focus { border: 2px solid {peligro}; }
        QPushButton[rol="peligroLleno"]:disabled { background: {peligroFondo}; color: {acentoTenue}; border-color: {peligroBorde}; }
        QLabel#valorResumen { font-size: 14px; font-weight: 600; color: {titulo}; }
        QLabel#valorCambiado { font-size: 14px; font-weight: 600; color: {acento}; }
        QLabel#encabezadoResumen { font-size: 11px; font-weight: 600; color: {apagado}; letter-spacing: 1px; }
        QFrame#lineaResumen { background: {linea}; border: none; max-height: 1px; min-height: 1px; }
        QLabel#unidadCampo { background: transparent; color: {apagado}; font-size: 13px; }
        QPushButton#plazoRapido { padding: 7px 14px; font-size: 12px; border-radius: {p15}; }
        QLineEdit#folioEntregado { font-size: 20px; font-weight: 600; letter-spacing: 3px; color: {acento}; padding: 14px; }
        QFrame#acentoGuia { background: {acento}; border: none; border-radius: 2px; }
        QFrame#bloqueGuia { background: {tarjeta}; border: 1px solid {tarjetaBorde}; border-radius: {r14}; }
        QFrame#bloqueAviso { background: {acentoFondo}; border: 1px solid {acentoBorde}; border-radius: {r14}; }
        QFrame#bloqueEjemplo { background: {realce}; border: 1px dashed {borde}; border-radius: {r14}; }
        QFrame#bloqueGuia QLabel, QFrame#bloqueAviso QLabel, QFrame#bloqueEjemplo QLabel { background: transparent; border: none; }
        QLabel#numeroSeccion { background: {acento}; color: {sobreAcento}; border-radius: 17px; font-size: 13px; font-weight: 700; }
        QFrame#bloqueGuia QLabel#numeroSeccion, QFrame#bloqueAviso QLabel#numeroSeccion, QFrame#bloqueEjemplo QLabel#numeroSeccion { background: {acento}; border-radius: 17px; }
        QLabel#etiquetaBloque { font-size: 11px; font-weight: 700; letter-spacing: 1px; color: {acentoClaro}; background: {acentoSuave}; border-radius: {p6}; padding: 3px 8px; }
        QFrame#bloqueGuia QLabel#etiquetaBloque, QFrame#bloqueAviso QLabel#etiquetaBloque, QFrame#bloqueEjemplo QLabel#etiquetaBloque { background: {acentoSuave}; border-radius: {p6}; }
        QLabel#terminoGlosario { color: {acento}; font-size: 15px; font-weight: 600; }
        QPushButton#navTema, QPushButton#fuenteCard { background: {tarjeta}; border: 1px solid {tarjetaArriba}; border-radius: {r14}; text-align: left; padding: 0; }
        QPushButton#navTema:hover, QPushButton#fuenteCard:hover { background: {realceFuerte}; border-color: {acento}; }
        QPushButton#navTema:focus, QPushButton#fuenteCard:focus { border: 2px solid {acento}; }
        QPushButton#navTema QLabel, QPushButton#fuenteCard QLabel { background: transparent; border: none; }
        QPushButton#indiceTema { background: transparent; border: none; border-left: 2px solid {lineaFuerte}; border-radius: 0; text-align: left; padding: 7px 12px; color: {textoSuave}; font-weight: 500; }
        QPushButton#indiceTema:hover, QPushButton#indiceTema:focus { color: {acentoEnlace}; border-left: 2px solid {acento}; background: {realceFuerte}; }

        /* Fase 1 — piezas comunes. Estados semánticos en tonos apagados que conviven con el cobre. */
        QLabel#badge[tono="exito"] { color: {exito}; background: {exitoFondo}; border-color: {exitoBorde}; }
        QLabel#badge[tono="aviso"] { color: {aviso}; background: {avisoFondo}; border-color: {avisoBorde}; }
        QLabel#badge[tono="peligro"] { color: {peligro}; background: {peligroFondo}; border-color: {peligroBorde}; }
        QLabel#badge[tono="acento"] { color: {acentoClaro}; background: {acentoFondo}; border-color: {acento}; }
        QFrame#avisoBreve { background: {realce}; border: 1px solid {acentoMedio}; border-radius: {r12}; }
        QFrame#avisoBreve[tono="exito"] { border-color: {exitoBorde}; }
        QFrame#avisoBreve[tono="peligro"] { border-color: {peligroBorde}; }
        QFrame#avisoBreve QLabel { background: transparent; border: none; }
        QLabel#textoAviso { font-size: 14px; font-weight: 600; color: {titulo}; }
        QFrame#avisoBreve QLabel#marcaAviso { background: {exitoLleno}; color: {sobreLleno}; border-radius: 13px; font-size: 14px; font-weight: 700; }
        QFrame#avisoBreve[tono="peligro"] QLabel#marcaAviso { background: {peligroLleno}; color: {sobreLleno}; }
        QLabel[vacio="true"] { background: {barra}; border: 1px dashed {acentoMedio}; border-radius: {r16}; color: {textoSuave}; font-size: 14px; }
        /* Tablas: mismo relleno en celdas y encabezados; la selección conserva el cobre. */
        QTableWidget { outline: 0; }
        QTableWidget:focus { border-color: {acentoBorde}; }
        QTableWidget::item { padding: 0 12px; border: none; }
        QTableWidget::item:selected { background: {acentoMedio}; color: {titulo}; }
        /* Foco visible solo al navegar con teclado (FocoTeclado en ComponentesVisuales.h), también donde el estilo base quita el borde. */
        QPushButton[focoTeclado="true"] { border: 1px solid {acentoBrillo}; outline: none; }
        QFrame#sidebar QPushButton[focoTeclado="true"] { border: 1px solid {acentoBrillo}; }
        QFrame#authCard QPushButton[focoTeclado="true"] { border: 1px solid {acentoBrillo}; }
        QFrame#authCard QPushButton#link[focoTeclado="true"] { border: 1px solid {acento}; border-radius: {r6}; }
        QCheckBox[focoTeclado="true"] { color: {acentoBrillo}; outline: none; }

        /* Fase 2 — estructura de los paneles (EstructuraPanel.h). */
        /* Barra lateral: la franja cobre del apartado activo la dibuja IndicadorNavegacion (EstructuraPanel.h), que se desliza entre botones. */
        QFrame#sidebar QPushButton { padding: 10px 12px; }
        QLabel#esloganLateral { font-size: 11px; color: {apagado}; }
        QFrame#bloqueUsuario { background: transparent; border: none; border-top: 1px solid {linea}; }
        QLabel#usuarioLateral { font-size: 14px; font-weight: 600; color: {titulo}; }
        QLabel#rolLateral { font-size: 12px; color: {apagado}; }
        /* Listas en filas: el mismo aspecto que las tablas, con widgets dentro de cada celda. */
        QFrame#listaFilas { background: {tabla}; border: 1px solid {linea}; border-radius: {r8}; }
        QFrame#cabeceraLista { background: {realce}; border: none; border-bottom: 1px solid {lineaFuerte}; border-top-left-radius: {r8}; border-top-right-radius: {r8}; }
        QLabel#encabezadoLista { background: transparent; color: {tenue}; font-size: 12px; font-weight: 600; }
        /* Encabezados que ordenan o filtran (Clientes): mismo texto que el título; claro si ordena, cobre si filtra. */
        QFrame#cabeceraLista QWidget#celdaEncabezado { background: transparent; }
        QFrame#cabeceraLista QPushButton[encabezado="true"] { background: transparent; border: 1px solid transparent; border-radius: {r6}; padding: 2px 0; margin: 0; color: {tenue}; font-size: 12px; font-weight: 600; text-align: left; min-height: 0; }
        QFrame#cabeceraLista QPushButton[encabezado="true"]:hover { color: {acentoBrillo}; }
        QFrame#cabeceraLista QPushButton[encabezado="true"]:focus { border: 1px solid transparent; }
        QFrame#cabeceraLista QPushButton[encabezado="true"][activo="true"] { color: {titulo}; }
        QFrame#cabeceraLista QPushButton[encabezado="true"][filtro="true"] { color: {acento}; }
        QFrame#cabeceraLista QPushButton[encabezado="true"][focoTeclado="true"] { border: 1px solid {acentoBrillo}; }
        QFrame#cabeceraLista QPushButton[embudo="true"] { padding: 0; border-radius: {r4}; }
        QFrame#cabeceraLista QPushButton[embudo="true"]:hover { background: {realceFuerte}; }
        QMenu#menuEncabezado { background: {realce}; color: {titulo}; border: 1px solid {borde}; border-radius: {r8}; padding: 6px; }
        QMenu#menuEncabezado::item { padding: 8px 28px 8px 28px; border-radius: {r6}; }
        QMenu#menuEncabezado::item:selected { background: {acentoSuave}; color: {acentoBrillo}; }
        QMenu#menuEncabezado::item:checked { color: {acentoClaro}; }
        QMenu#menuEncabezado::item:disabled { color: {apagado}; font-size: 11px; padding: 6px 12px 4px 12px; }
        QMenu#menuEncabezado::separator { height: 1px; background: {lineaFuerte}; margin: 6px 8px; }
        QFrame#filaLista { background: transparent; border: none; border-bottom: 1px solid {linea}; }
        QFrame#filaLista:hover { background: {realce}; }
        QWidget#celdaLista, QWidget#paginacionLista, QWidget#personaFila, QWidget#accionesFila { background: transparent; }
        QFrame#filaLista QPushButton { padding: 7px 12px; }
        QWidget#textosFila, QWidget#parDato, QFrame#panelCuenta QWidget#rejillaAdaptable { background: transparent; }

        /* Entrega A — pulido global y animaciones (Animaciones.h). */
        /* Texto secundario un poco más grande y claro: se lee mejor al 100 %. */
        QLabel#caption { font-size: 13px; color: {tenue}; }
        /* Botón ocupado: espacio a la izquierda para el círculo que gira. */
        QPushButton[ocupado="true"] { padding-left: 38px; }
        /* Widgets dibujados a mano: sin el fondo general de QWidget detrás. */
        QWidget#barraFantasma, QWidget#indicadorNavegacion, QWidget#giroOcupado, QWidget#veloResalte { background: transparent; }
        QLabel#nombreFila { font-size: 14px; font-weight: 600; color: {titulo}; background: transparent; }
        QLabel#detalleFila { font-size: 13px; color: {tenue}; background: transparent; }

        /* Estilos de un solo apartado. */
        QPushButton#muestraLetra { padding: 10px 6px; }
        QPushButton#pestanaApariencia { padding: 9px 6px; }
        QPushButton#pestanaApariencia:checked { background: {acentoSuave}; color: {acentoEnlace}; }
        QWidget[selectorIconos="true"] { background: transparent; }
        QPushButton[opcionIcono="true"] { padding: 0; font-size: 12px; font-weight: 500; }
        QFrame#authCard QPushButton#aparienciaAcceso { padding: 0; }
        QPushButton#verAnimaciones { padding: 6px 10px; }
        QFrame#vistaPrevia { border: 1px solid {borde}; }
        QFrame#panelResultadosSimulador { background: {tarjeta}; border: 1px solid {tarjetaArriba}; border-radius: {r14}; }
        QFrame#panelResultadosSimulador QLabel#metric { font-size: 24px; font-weight: 600; }
        QTableWidget#detalleAmortizacion::item:hover { background: {acentoSuave}; }
        QLabel#totalActividad, QLabel#participantesActividad, QLabel#resueltasActividad { font-size: 29px; font-weight: 600; color: {acento}; }
        QTextBrowser#textoTerminos { background: {campo}; color: {titulo}; border: 1px solid {borde}; border-radius: {r8}; padding: 14px; }
        QCheckBox#aceptarTerminos { spacing: 10px; background: transparent; }
        QCheckBox#aceptarTerminos::indicator { width: 20px; height: 20px; border: 2px solid {acento}; border-radius: {r4}; background: {campo}; }
        QCheckBox#aceptarTerminos::indicator:disabled { border-color: {apagado}; background: {realceFuerte}; }
        QCheckBox#aceptarTerminos::indicator:checked { image: url(:/controles/aceptado{palomita}.xpm); background: {acento}; }
        QCheckBox#aceptarTerminos:disabled { color: {apagado}; }
        QTextEdit[mensaje="true"] { background: {campo}; border: 1px solid {borde}; border-radius: {r8}; padding: 12px; }
        QTextEdit[mensaje="true"]:focus { border-color: {acento}; }
        QTextEdit[mensaje="true"]:disabled { color: {apagado}; background: {realce}; }
        QLabel#suspensionApelaciones { background: {acentoFondo}; border: 1px solid {acentoMedio}; border-radius: {r10}; padding: 16px; color: {acentoClaro}; }
        QLabel#estadoApelaciones { color: {textoSuave}; background: {realce}; border: 1px dashed {borde}; border-radius: {r10}; padding: 18px; }
        QFrame#respuestaApelacion { background: {acentoFondo}; border-radius: {r8}; }
        QFrame#respuestaApelacion QLabel { background: transparent; border: none; }
        QSlider { background: transparent; min-height: 28px; }
        QSlider::groove:horizontal { height: 6px; background: {borde}; border-radius: {p3}; }
        QSlider::sub-page:horizontal { background: {acento}; border-radius: {p3}; }
        QSlider::handle:horizontal { background: {sobreLleno}; border: 2px solid {acento}; width: 18px; margin: -8px 0; border-radius: 10px; }
        QSlider::handle:horizontal:hover { background: {acento}; }
        QSlider::handle:horizontal:disabled { background: {desactivado}; border-color: {desactivado}; }
        QSlider::sub-page:horizontal:disabled { background: {borde}; }
    )"));
}
