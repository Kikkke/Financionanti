#pragma once
#include <QString>

inline QString temaOscuro()
{
    return QStringLiteral(R"(
        QWidget { background: #08090c; color: #f4f4f5; font-family: 'Segoe UI'; font-size: 14px; }
        QFrame#sidebar { background: #141416; border-right: 1px solid #2b292a; }
        QFrame#card { background: rgba(23, 23, 25, 245); border: 1px solid #2e2b2b; border-top-color: #484248; border-bottom-color: #141416; border-radius: 16px; }
        QFrame#card QLabel { background: transparent; }
        QLabel#title { font-size: 26px; font-weight: 600; }
        QLabel#brand { font-size: 18px; font-weight: 700; letter-spacing: 2px; }
        QLabel#brandAccess { font-size: 23px; font-weight: 600; }
        QLabel#brandSidebar { font-size: 17px; font-weight: 600; }
        QLabel#avatarAdmin { background: #33241f; color: #ed916f; border: 1px solid #624235; border-radius: 20px; font-size: 20px; font-weight: 600; }
        QLabel#brandSlogan { font-size: 30px; font-weight: 600; }
        QLabel#passwordHint { color: #ed916f; font-size: 12px; }
        QLabel#sampleNotice { color: #d4afa0; font-size: 12px; background: #27201e; border-radius: 8px; padding: 10px; }
        QWidget#dashboard QPushButton#quickTerm { padding: 7px 6px; font-size: 12px; }
        QWidget#dashboard QPushButton#helpLink { background: transparent; border: none; color: #ed916f; text-align: left; padding: 8px 0; }
        QWidget#dashboard QPushButton#helpLink:focus { border: 1px solid #ed916f; }
        QLabel#muted { color: #b9ada9; }
        QLabel#metric { font-size: 25px; font-weight: 600; }
        QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox { background: #1b1b20; border: 1px solid #484248; border-radius: 8px; padding: 11px; selection-background-color: #eeeeee; selection-color: #111111; }
        QLineEdit:focus, QComboBox:focus, QSpinBox:focus, QDoubleSpinBox:focus { border: 1px solid #ed916f; }
        QPushButton { background: #202025; border: 1px solid #494047; border-radius: 8px; padding: 11px 16px; font-weight: 600; }
        QPushButton:hover { background: #30272a; border-color: #ed916f; }
        QPushButton:focus { border: 1px solid #ed916f; }
        QPushButton:checked { background: #2e211e; color: #f4f0ee; border-color: #ed916f; }
        QPushButton#primary { background: #2a201d; color: #f4c3ad; border-color: #ed916f; }
        QPushButton#primary:hover { background: #3a2a24; color: #ffd2c0; border-color: #ffab89; }
        QPushButton:disabled { background: #242124; color: #aaa0a0; border-color: #3c3432; }
        QTableWidget { background: #111116; alternate-background-color: #1b181c; border: 1px solid #302e31; border-radius: 8px; gridline-color: #352d31; selection-background-color: #633e31; selection-color: #ffffff; }
        QHeaderView::section { background: #1d1b1e; color: #b3a7a3; padding: 10px 12px; border: none; border-bottom: 1px solid #353033; font-size: 12px; font-weight: 600; }
        QLabel { background: transparent; }
        QLabel#eyebrow { color: #ed916f; font-size: 12px; font-weight: 600; letter-spacing: 2px; }
        QFrame#sidebar QPushButton { text-align: left; background: transparent; border: 1px solid transparent; padding: 12px; }
        QFrame#sidebar QPushButton:hover { background: #242022; }
        QFrame#sidebar QPushButton:checked { background: #33241f; color: #f1a281; border-color: #624235; }
        QWidget#page { background: transparent; }
        QWidget#activityFilterGroup { background: transparent; }
        QWidget#activityFilterGroup QComboBox, QWidget#activityFilterGroup QDateEdit { padding: 7px 40px 7px 10px; }
        QWidget#helpContent { background: transparent; }
        QWidget#comparisonContent { background: transparent; }
        QLabel#comparisonNotice, QLabel#estadoComparador { background: #27201e; color: #d4afa0; border: 1px solid #49362e; border-radius: 8px; padding: 12px; }
        QWidget#comparisonContent QComboBox QLineEdit { background: transparent; border: none; padding: 0; }
        QPushButton#topicCard { background: rgba(23,23,25,245); border: 1px solid #484248; border-radius: 16px; text-align: left; }
        QPushButton#topicCard:hover { background: #242022; border-color: #ed916f; }
        QPushButton#topicCard:focus { border: 2px solid #ed916f; }
        QPushButton#topicCard:pressed { background: #33241f; }
        QPushButton#topicCard QLabel { background: transparent; border: none; }
        QLabel#topicLink { color: #ed916f; font-size: 13px; font-weight: 600; }
        QWidget#topicIcon { background: transparent; }
        QWidget#historyActionCell { background: transparent; }
        QPushButton#deleteRow { background: transparent; color: #b9ada9; border: 1px solid transparent; border-radius: 6px; padding: 0; font-size: 24px; }
        QPushButton#deleteRow:hover, QPushButton#deleteRow:focus { background: #33241f; color: #ed916f; border-color: #ed916f; }
        QFrame#topbar { background: #141416; border-bottom: 1px solid #2b292a; }
        QLabel#section, QLabel#resultadoComparador0, QLabel#resultadoComparador1, QLabel#resultadoComparador2, QLabel#resultadoComparador3 { font-size: 17px; font-weight: 600; }
        QLabel#caption { font-size: 12px; color: #a89f9c; }
        QLabel#badge { font-size: 11px; font-weight: 600; color: #d4afa0; background: #27201e; border: 1px solid #49362e; border-radius: 11px; padding: 4px 10px; }
        QLabel#metricAccent { font-size: 29px; font-weight: 600; color: #ed916f; }
        QFrame#card QPushButton#primary:disabled { background: #221c1c; color: #8f7a72; border-color: #4a3a33; }
        QWidget#dashboard QLineEdit, QWidget#dashboard QComboBox,
        QWidget#dashboard QSpinBox, QWidget#dashboard QDoubleSpinBox { padding: 7px 10px; }
        QWidget#dashboard QPushButton { padding: 9px 12px; }
        QWidget#assetIllustration { background: transparent; }
        QComboBox QAbstractItemView { background: #1b1b20; color: #f4f4f5; selection-background-color: #633e31; selection-color: white; border: 1px solid #51413e; }
        QScrollBar:vertical { background: #121216; width: 10px; margin: 0; }
        QScrollBar::handle:vertical { background: #6e5148; border-radius: 5px; min-height: 30px; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: transparent; }
        QScrollArea { border: none; }
        QToolTip { background: #eeeeee; color: #111111; }
        QWidget#access, QFrame#illustration, QStackedWidget#authStack,
        QStackedWidget#authStack QWidget { background: transparent; }
        QFrame#illustration QLabel { background: transparent; }
        QFrame#authCard { background: #171719; border: 1px solid #3d3330; border-radius: 20px; }
        QLabel#hero { font-size: 37px; font-weight: 600; }
        QFrame#authCard QLabel#title { font-size: 28px; }
        QFrame#authCard QLabel#muted { color: #aaa5a5; font-size: 12px; }
        QFrame#authCard QLineEdit { background: #1b1b20; border: 1px solid #484248; border-radius: 8px; padding: 11px; }
        QFrame#authCard QLineEdit:focus { border-color: #ed916f; }
        QFrame#authCard QPushButton { background: #202025; border: 1px solid #494047; border-radius: 8px; }
        QFrame#authCard QPushButton:hover { background: #30272a; border-color: #ed916f; }
        QFrame#authCard QPushButton#primary { background: #2a201d; border-color: #ed916f; color: #f4c3ad; }
        QFrame#authCard QPushButton#primary:hover { background: #3a2a24; color: #ffd2c0; border-color: #ffab89; }
        QFrame#authCard QPushButton:disabled { background: #242124; color: #aaa0a0; border-color: #3c3432; }
        QFrame#authCard QPushButton#link { background: transparent; border: none; color: #efaa8f; padding: 8px; }

        /* Controles con indicadores blancos independientes del tema de Windows. */
        QDateEdit { background: #1b1b20; border: 1px solid #484248; border-radius: 8px; padding: 11px; padding-right: 40px; }
        QDateEdit:focus { border-color: #ed916f; }
        /* Registro compacto: los siete campos, la casilla y «Crear cuenta» caben a 1180 × 820. */
        QWidget#registroContenido QLineEdit { padding: 8px 11px; }
        QWidget#registroContenido QDateEdit { padding: 8px 40px 8px 11px; }
        QWidget#registroContenido QPushButton#link { padding: 4px; }
        QComboBox, QSpinBox, QDoubleSpinBox { padding-right: 40px; }
        QWidget#dashboard QComboBox, QWidget#dashboard QSpinBox, QWidget#dashboard QDoubleSpinBox { padding-right: 40px; }
        QComboBox:hover, QDateEdit:hover { border-color: #a57561; }
        QComboBox::drop-down, QDateEdit::drop-down { subcontrol-origin: border; subcontrol-position: top right; width: 32px; border-left: 1px solid #484248; border-top-right-radius: 8px; border-bottom-right-radius: 8px; background: #242126; }
        QComboBox::drop-down:hover, QDateEdit::drop-down:hover { background: #493128; }
        QComboBox::down-arrow, QDateEdit::down-arrow { image: url(:/controles/abajo.xpm); width: 12px; height: 12px; }
        QComboBox QAbstractItemView { padding: 6px; outline: 0; border: 1px solid #705044; border-radius: 8px; background: #1b1b20; selection-background-color: #493128; selection-color: #ffffff; }
        QComboBox QAbstractItemView::item { min-height: 32px; padding: 4px 10px; }
        QSpinBox::up-button, QDoubleSpinBox::up-button { subcontrol-origin: border; subcontrol-position: top right; width: 30px; background: #29252a; border-left: 1px solid #484248; border-top-right-radius: 8px; }
        QSpinBox::down-button, QDoubleSpinBox::down-button { subcontrol-origin: border; subcontrol-position: bottom right; width: 30px; background: #29252a; border-left: 1px solid #484248; border-top: 1px solid #484248; border-bottom-right-radius: 8px; }
        QSpinBox::up-button:hover, QDoubleSpinBox::up-button:hover, QSpinBox::down-button:hover, QDoubleSpinBox::down-button:hover { background: #493128; }
        QSpinBox::up-arrow, QDoubleSpinBox::up-arrow { image: url(:/controles/arriba.xpm); width: 12px; height: 12px; }
        QSpinBox::down-arrow, QDoubleSpinBox::down-arrow { image: url(:/controles/abajo.xpm); width: 12px; height: 12px; }
        QCalendarWidget { background: #171719; color: white; }
        QCalendarWidget QWidget#qt_calendar_navigationbar { background: #27201e; padding: 6px; }
        QCalendarWidget QToolButton { color: white; background: transparent; border: 1px solid transparent; border-radius: 6px; padding: 7px; font-weight: 600; }
        QCalendarWidget QToolButton:hover { background: #493128; border-color: #ed916f; }
        QCalendarWidget QToolButton#qt_calendar_prevmonth { qproperty-icon: url(:/controles/izquierda.xpm); }
        QCalendarWidget QToolButton#qt_calendar_nextmonth { qproperty-icon: url(:/controles/derecha.xpm); }
        QCalendarWidget QMenu { background: #202025; color: white; border: 1px solid #705044; }
        QCalendarWidget QMenu::item { padding: 8px 20px; }
        QCalendarWidget QMenu::item:selected { background: #493128; }
        QCalendarWidget QAbstractItemView { background: #171719; alternate-background-color: #242126; color: #f4f4f5; selection-background-color: #ed916f; selection-color: #17100e; outline: 0; border: 1px solid #484248; font-size: 14px; }
        QCalendarWidget QAbstractItemView:disabled { color: #777077; }

        QListView#selectorOpciones { background: #1b1b20; color: #f4f4f5; border: 1px solid #705044; border-radius: 8px; padding: 4px; outline: 0; }
        QListView#selectorOpciones::item { padding: 4px 10px; min-height: 28px; border-radius: 4px; }
        QListView#selectorOpciones::item:hover { background: #33241f; color: #ffffff; }
        QListView#selectorOpciones::item:selected { background: #493128; color: #ffffff; }
        QListView#selectorOpciones QScrollBar:vertical { background: #242126; width: 12px; margin: 4px 1px; }
        QListView#selectorOpciones QScrollBar::handle:vertical { background: #ed916f; min-height: 28px; border-radius: 5px; }
        QListView#selectorOpciones QScrollBar::handle:vertical:hover { background: #ffab89; }

        /* Jerarquía de botones: principal con contorno cobre (sin relleno chillante) y peligro con contorno rojo. */
        QPushButton[rol="principal"] { background: #2a201d; color: #f4c3ad; border-color: #ed916f; }
        QPushButton[rol="principal"]:hover { background: #3a2a24; color: #ffd2c0; border-color: #ffab89; }
        QPushButton[rol="principal"]:focus { border: 2px solid #ffd2c0; }
        QPushButton#agregarAdmin { border-radius: 12px; padding: 0 20px; }
        QPushButton[rol="principal"]:disabled { background: #221c1c; color: #8f7a72; border-color: #4a3a33; }
        QPushButton[rol="peligro"] { background: transparent; color: #f2a48a; border: 1px solid #8c4b3b; }
        QPushButton[rol="peligro"]:hover { background: #3a2220; color: #ffc1ab; border-color: #e0785c; }
        QPushButton[rol="peligro"]:focus { border: 1px solid #ed916f; }
        QPushButton[rol="peligro"]:disabled { background: #242124; color: #aaa0a0; border-color: #3c3432; }

        /* Mi cuenta y Acerca de: nombres exclusivos para no alterar acceso ni otros módulos. */
        QWidget#rejillaAdaptable, QWidget#cuerpoTema { background: transparent; }
        QFrame#barraDialogo { background: #141416; border: none; border-top: 1px solid #2e2b2b; }
        QFrame#barraDialogo QLabel { background: transparent; color: #f2a48a; }
        QLabel#nombreFicha { font-size: 21px; font-weight: 600; }
        QFrame#iconTile { background: #241c1b; border: 1px solid #4a372f; border-radius: 12px; }
        QFrame#infoTile, QFrame#panelCuenta { background: #1c1819; border: 1px solid #382d2b; border-radius: 12px; }
        QFrame#infoTile QLabel, QFrame#panelCuenta QLabel { background: transparent; border: none; }
        QLabel#infoValue { font-size: 15px; font-weight: 600; color: #f2ece9; }
        QPushButton[rol="peligroLleno"] { background: #b8533d; color: #fff4ef; border-color: #b8533d; }
        QPushButton[rol="peligroLleno"]:hover { background: #cf6249; border-color: #cf6249; }
        QPushButton[rol="peligroLleno"]:focus { border: 2px solid #ffc1ab; }
        QPushButton[rol="peligroLleno"]:disabled { background: #3a2622; color: #c79a8c; border-color: #553229; }
        QLabel#valorResumen { font-size: 14px; font-weight: 600; color: #f2ece9; }
        QLabel#valorCambiado { font-size: 14px; font-weight: 600; color: #ed916f; }
        QLabel#encabezadoResumen { font-size: 11px; font-weight: 600; color: #a89f9c; letter-spacing: 1px; }
        QFrame#lineaResumen { background: #2e2b2b; border: none; max-height: 1px; min-height: 1px; }
        QLabel#unidadCampo { background: transparent; color: #a89f9c; font-size: 13px; }
        QPushButton#plazoRapido { padding: 7px 14px; font-size: 12px; border-radius: 15px; }
        QLineEdit#folioEntregado { font-size: 20px; font-weight: 600; letter-spacing: 3px; color: #ed916f; padding: 14px; }
        QFrame#acentoGuia { background: #ed916f; border: none; border-radius: 2px; }
        QFrame#bloqueGuia { background: rgba(23,23,25,245); border: 1px solid #3a3034; border-radius: 14px; }
        QFrame#bloqueAviso { background: #261c18; border: 1px solid #7a4b35; border-radius: 14px; }
        QFrame#bloqueEjemplo { background: #1d1a1e; border: 1px dashed #5d4b52; border-radius: 14px; }
        QFrame#bloqueGuia QLabel, QFrame#bloqueAviso QLabel, QFrame#bloqueEjemplo QLabel { background: transparent; border: none; }
        QLabel#numeroSeccion { background: #ed916f; color: #17100e; border-radius: 17px; font-size: 13px; font-weight: 700; }
        QFrame#bloqueGuia QLabel#numeroSeccion, QFrame#bloqueAviso QLabel#numeroSeccion, QFrame#bloqueEjemplo QLabel#numeroSeccion { background: #ed916f; border-radius: 17px; }
        QLabel#etiquetaBloque { font-size: 11px; font-weight: 700; letter-spacing: 1px; color: #f6c3ad; background: #3a2820; border-radius: 6px; padding: 3px 8px; }
        QFrame#bloqueGuia QLabel#etiquetaBloque, QFrame#bloqueAviso QLabel#etiquetaBloque, QFrame#bloqueEjemplo QLabel#etiquetaBloque { background: #3a2820; border-radius: 6px; }
        QLabel#terminoGlosario { color: #ed916f; font-size: 15px; font-weight: 600; }
        QPushButton#navTema, QPushButton#fuenteCard { background: rgba(23,23,25,245); border: 1px solid #484248; border-radius: 14px; text-align: left; padding: 0; }
        QPushButton#navTema:hover, QPushButton#fuenteCard:hover { background: #242022; border-color: #ed916f; }
        QPushButton#navTema:focus, QPushButton#fuenteCard:focus { border: 2px solid #ed916f; }
        QPushButton#navTema QLabel, QPushButton#fuenteCard QLabel { background: transparent; border: none; }
        QPushButton#indiceTema { background: transparent; border: none; border-left: 2px solid #3a3034; border-radius: 0; text-align: left; padding: 7px 12px; color: #cfc4c0; font-weight: 500; }
        QPushButton#indiceTema:hover, QPushButton#indiceTema:focus { color: #ffb293; border-left: 2px solid #ed916f; background: #221d1e; }

        /* Fase 1 — piezas comunes. Estados semánticos en tonos apagados que conviven con el cobre. */
        QLabel#badge[tono="exito"] { color: #8fdcab; background: #15261c; border-color: #2d5a3f; }
        QLabel#badge[tono="aviso"] { color: #f0c97c; background: #2a2214; border-color: #6a5427; }
        QLabel#badge[tono="peligro"] { color: #ff9d8c; background: #2c1614; border-color: #763a30; }
        QLabel#badge[tono="acento"] { color: #f4c3ad; background: #2a201d; border-color: #ed916f; }
        QFrame#avisoBreve { background: #1f1b1d; border: 1px solid #4a3a35; border-radius: 12px; }
        QFrame#avisoBreve[tono="exito"] { border-color: #2d5a3f; }
        QFrame#avisoBreve[tono="peligro"] { border-color: #763a30; }
        QFrame#avisoBreve QLabel { background: transparent; border: none; }
        QLabel#textoAviso { font-size: 14px; font-weight: 600; color: #f4f4f5; }
        QFrame#avisoBreve QLabel#marcaAviso { background: #2d5a3f; color: #e6fff0; border-radius: 13px; font-size: 14px; font-weight: 700; }
        QFrame#avisoBreve[tono="peligro"] QLabel#marcaAviso { background: #763a30; color: #fff0ec; }
        QLabel[vacio="true"] { background: rgba(20,18,21,235); border: 1px dashed #4a3c3a; border-radius: 16px; color: #c9bdb9; font-size: 14px; }
        /* Tablas: mismo relleno en celdas y encabezados; la selección conserva el cobre. */
        QTableWidget { outline: 0; }
        QTableWidget:focus { border-color: #6e5148; }
        QTableWidget::item { padding: 0 12px; border: none; }
        QTableWidget::item:selected { background: #4a2e25; color: #ffffff; }
        /* Foco visible solo al navegar con teclado (FocoTeclado en ComponentesVisuales.h), también donde el estilo base quita el borde. */
        QPushButton[focoTeclado="true"] { border: 1px solid #ffc7b0; outline: none; }
        QFrame#sidebar QPushButton[focoTeclado="true"] { border: 1px solid #ffc7b0; }
        QFrame#authCard QPushButton[focoTeclado="true"] { border: 1px solid #ffc7b0; }
        QFrame#authCard QPushButton#link[focoTeclado="true"] { border: 1px solid #ed916f; border-radius: 6px; }
        QCheckBox[focoTeclado="true"] { color: #ffc7b0; outline: none; }

        /* Fase 2 — estructura de los paneles (EstructuraPanel.h). */
        /* Barra lateral: la franja cobre del apartado activo la dibuja IndicadorNavegacion (EstructuraPanel.h), que se desliza entre botones. */
        QFrame#sidebar QPushButton { padding: 10px 12px; }
        QLabel#esloganLateral { font-size: 11px; color: #8f8480; }
        QFrame#bloqueUsuario { background: transparent; border: none; border-top: 1px solid #2c2729; }
        QLabel#usuarioLateral { font-size: 14px; font-weight: 600; color: #f4f4f5; }
        QLabel#rolLateral { font-size: 12px; color: #9d918d; }
        /* Listas en filas: el mismo aspecto que las tablas, con widgets dentro de cada celda. */
        QFrame#listaFilas { background: #111116; border: 1px solid #302e31; border-radius: 8px; }
        QFrame#cabeceraLista { background: #1d1b1e; border: none; border-bottom: 1px solid #353033; border-top-left-radius: 8px; border-top-right-radius: 8px; }
        QLabel#encabezadoLista { background: transparent; color: #b3a7a3; font-size: 12px; font-weight: 600; }
        /* Encabezados que ordenan o filtran (Clientes): mismo texto que el título; claro si ordena, cobre si filtra. */
        QFrame#cabeceraLista QWidget#celdaEncabezado { background: transparent; }
        QFrame#cabeceraLista QPushButton[encabezado="true"] { background: transparent; border: 1px solid transparent; border-radius: 6px; padding: 2px 0; margin: 0; color: #b3a7a3; font-size: 12px; font-weight: 600; text-align: left; min-height: 0; }
        QFrame#cabeceraLista QPushButton[encabezado="true"]:hover { color: #ffd2c0; }
        QFrame#cabeceraLista QPushButton[encabezado="true"]:focus { border: 1px solid transparent; }
        QFrame#cabeceraLista QPushButton[encabezado="true"][activo="true"] { color: #f4f0ee; }
        QFrame#cabeceraLista QPushButton[encabezado="true"][filtro="true"] { color: #ed916f; }
        QFrame#cabeceraLista QPushButton[encabezado="true"][focoTeclado="true"] { border: 1px solid #ffc7b0; }
        QFrame#cabeceraLista QPushButton[embudo="true"] { padding: 0; border-radius: 4px; }
        QFrame#cabeceraLista QPushButton[embudo="true"]:hover { background: #2a2224; }
        QMenu#menuEncabezado { background: #1d1b1e; color: #f4f0ee; border: 1px solid #494047; border-radius: 8px; padding: 6px; }
        QMenu#menuEncabezado::item { padding: 8px 28px 8px 28px; border-radius: 6px; }
        QMenu#menuEncabezado::item:selected { background: #3a2a24; color: #ffd2c0; }
        QMenu#menuEncabezado::item:checked { color: #f4c3ad; }
        QMenu#menuEncabezado::item:disabled { color: #8f8588; font-size: 11px; padding: 6px 12px 4px 12px; }
        QMenu#menuEncabezado::separator { height: 1px; background: #353033; margin: 6px 8px; }
        QFrame#filaLista { background: transparent; border: none; border-bottom: 1px solid #262224; }
        QFrame#filaLista:hover { background: #1d1a1c; }
        QWidget#celdaLista, QWidget#paginacionLista, QWidget#personaFila, QWidget#accionesFila { background: transparent; }
        QFrame#filaLista QPushButton { padding: 7px 12px; }
        QWidget#textosFila, QWidget#parDato, QFrame#panelCuenta QWidget#rejillaAdaptable { background: transparent; }

        /* Entrega A — pulido global y animaciones (Animaciones.h). */
        /* Texto secundario un poco más grande y claro: se lee mejor al 100 %. */
        QLabel#caption { font-size: 13px; color: #b8adaa; }
        /* Botón ocupado: espacio a la izquierda para el círculo que gira. */
        QPushButton[ocupado="true"] { padding-left: 38px; }
        /* Widgets dibujados a mano: sin el fondo general de QWidget detrás. */
        QWidget#barraFantasma, QWidget#indicadorNavegacion, QWidget#giroOcupado, QWidget#veloResalte { background: transparent; }
        QLabel#nombreFila { font-size: 14px; font-weight: 600; color: #f4f4f5; background: transparent; }
        QLabel#detalleFila { font-size: 13px; color: #b8adaa; background: transparent; }
    )");
}
