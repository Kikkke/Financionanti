#include <memory>
#include <optional>
#include "Simulador.h"
#include "AvatarUsuario.h"
#include "FotoPerfil.h"
#include "EditarPerfil.h"
#include "FichaPersona.h"
#include <QCryptographicHash>
#include "PanelPrincipal.h"
#include "FondoAcceso.h"
#include "MarcaFinancionanti.h"
#include "PantallaAyuda.h"
#include "HistorialSimulaciones.h"
#include "ComparadorSimulaciones.h"
#include <QButtonGroup>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFrame>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTableWidget>
#include <QVBoxLayout>

namespace {
QLabel *texto(const QString &contenido, const char *tipo = "")
{
    auto *label = new QLabel(contenido);
    label->setTextFormat(Qt::PlainText);
    label->setObjectName(tipo);
    label->setWordWrap(true);
    if (QString::fromLatin1(tipo) == "badge" || QString::fromLatin1(tipo) == "eyebrow")
        label->setWordWrap(false);
    return label;
}
QVBoxLayout *pagina(QStackedWidget *stack, const QString &titulo, const QString &descripcion,
                    const QString &imagen = {})
{
    // El mismo fondo del acceso, compartido por todos los apartados.
    auto *contenido = new FondoAcceso;
    contenido->setObjectName("page");
    auto *layout = columnaCentrada(contenido);
    auto *cabecera = new QHBoxLayout;
    auto *titulos = new QVBoxLayout;
    titulos->setSpacing(12);
    titulos->addWidget(texto(descripcion.section("  /  ", 0, 0), "eyebrow"));
    titulos->addWidget(texto(titulo, "title"));
    titulos->addWidget(texto(descripcion.section("  /  ", 1), "muted"));
    cabecera->addLayout(titulos, 1);
    if (!imagen.isEmpty()) {
        auto *ilustracion = new IlustracionAcceso(imagen);
        ilustracion->setFixedSize(64, 64);
        cabecera->addWidget(ilustracion);
    }
    layout->addLayout(cabecera);
    auto *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setWidget(contenido);
    stack->addWidget(scroll);
    return layout;
}
QVBoxLayout *tarjeta(QBoxLayout *padre)
{
    auto *frame = new QFrame;
    frame->setObjectName("card");
    auto *layout = new QVBoxLayout(frame);
    layout->setContentsMargins(24, 16, 24, 16);
    layout->setSpacing(8);
    padre->addWidget(frame);
    return layout;
}
QPushButton *boton(QBoxLayout *layout, const QString &titulo, bool principal = false)
{
    auto *b = new QPushButton(titulo);
    if (principal) b->setObjectName("primary");
    b->setCursor(Qt::PointingHandCursor);
    layout->addWidget(b);
    return b;
}
void campo(QVBoxLayout *layout, const QString &etiqueta, QWidget *control)
{
    auto *label = texto(etiqueta);
    label->setBuddy(control);
    layout->addWidget(label);
    layout->addWidget(control);
}
QTableWidget *tabla(QVBoxLayout *layout, const QStringList &cabeceras,
                     const QList<QStringList> &filas)
{
    auto *t = new QTableWidget(filas.size(), cabeceras.size());
    t->setHorizontalHeaderLabels(cabeceras);
    for (int r = 0; r < filas.size(); ++r)
        for (int c = 0; c < filas[r].size(); ++c)
            t->setItem(r, c, new QTableWidgetItem(filas[r][c]));
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::SingleSelection);
    t->setAlternatingRowColors(true);
    t->verticalHeader()->hide();
    t->verticalHeader()->setDefaultSectionSize(40);
    t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    t->setMinimumHeight(230);
    layout->addWidget(t);
    return t;
}
}

PanelPrincipal::PanelPrincipal(QWidget *parent) : QWidget(parent)
{
    setObjectName("dashboard");
    auto *raiz = new QHBoxLayout(this);
    raiz->setContentsMargins(0, 0, 0, 0);
    raiz->setSpacing(0);
    auto *lateral = new QFrame;
    lateral->setObjectName("sidebar");
    lateral->setFixedWidth(206);
    auto *menu = new QVBoxLayout(lateral);
    menu->setContentsMargins(16, 24, 16, 20);
    menu->setSpacing(12);
    menu->addWidget(logoFinancionanti(64));
    menu->addWidget(texto("FinancionantiMex", "brandSidebar"));
    menu->addWidget(texto("Una forma impresionanti de obtener un préstamo", "caption"));
    auto *avatarLateral=new AvatarCliente;avatarLateral->setFixedSize(56,56);menu->addWidget(avatarLateral);
    auto *saludoLateral=texto("Bienvenido, Usuario","section");menu->addWidget(saludoLateral);
    menu->addSpacing(8);
    menu->addWidget(texto("ESPACIO DE TRABAJO", "eyebrow"));
    auto *pantallas = new QStackedWidget;
    auto *grupo = new QButtonGroup(this);
    const QStringList nombres = {"Inicio · Simulador", "Historial", "Comparador", "Acerca de", "Mi cuenta"};
    for (int i = 0; i < nombres.size(); ++i) {
        auto *b = boton(menu, nombres[i]);
        b->setCheckable(true);
        grupo->addButton(b, i);
        connect(b, &QPushButton::clicked, this, [pantallas, i]() { pantallas->setCurrentIndex(i); });
    }
    grupo->button(0)->setChecked(true);
    connect(pantallas, &QStackedWidget::currentChanged, this, [grupo](int i) {
        if (auto *b = grupo->button(i)) b->setChecked(true);
    });
    menu->addStretch();
    connect(boton(menu, "Cerrar sesión"), &QPushButton::clicked, this, [this, pantallas]() {
        pantallas->setCurrentIndex(0);
        emit salirSolicitado();
    });
    raiz->addWidget(lateral);
    auto *cuerpo = new QVBoxLayout;
    cuerpo->setSpacing(0);
    auto *barra = new QFrame;
    barra->setObjectName("topbar");
    auto *filaBarra = new QHBoxLayout(barra);
    filaBarra->setContentsMargins(28, 12, 28, 12);
    auto *ruta = texto("Mi espacio  /  Inicio · Simulador", "muted");
    ruta->setWordWrap(false);
    filaBarra->addWidget(ruta);
    filaBarra->addStretch();
    filaBarra->addWidget(texto("MXN  ·  SIMULADOR", "badge"));
    connect(pantallas, &QStackedWidget::currentChanged, this, [ruta, nombres](int i) {
        ruta->setText("Mi espacio  /  " + nombres.value(i));
    });
    cuerpo->addWidget(barra);
    cuerpo->addWidget(pantallas, 1);
    raiz->addLayout(cuerpo, 1);

    auto *sim = pagina(pantallas, "Simula tu próximo paso", "INICIO  /  Define tu préstamo y consulta su desglose en una sola vista.", "simulador.png");
    auto *zona = new QHBoxLayout;
    zona->setSpacing(18);
    sim->addLayout(zona);
    auto *form = tarjeta(zona);
    zona->setStretch(0, 3);
    form->addWidget(texto("Condiciones del préstamo", "section"));
    form->addWidget(texto("01 · IDENTIFICA TU PLAN", "eyebrow"));
    auto *nombre = new QLineEdit;
    nombre->setObjectName("nombreSimulacion");nombre->setMaxLength(50);
    nombre->setValidator(new QRegularExpressionValidator(QRegularExpression("[\\p{L}\\p{M}\\p{N} _]*"),nombre));
    campo(form, "Nombre de la simulación", nombre);
    nombre->setPlaceholderText("Por ejemplo: computadora o estudios");
    form->addSpacing(8);
    form->addWidget(texto("02 · MONTO Y TASA", "eyebrow"));
    auto *condiciones = new QHBoxLayout;
    condiciones->setSpacing(16);
    form->addLayout(condiciones);
    auto *colMonto = new QVBoxLayout;
    auto *colTasa = new QVBoxLayout;
    condiciones->addLayout(colMonto, 1);
    condiciones->addLayout(colTasa, 1);
    auto campoIcono = [](QVBoxLayout *col, const QString &titulo, QWidget *control, int tipo) {
        auto *fila = new QHBoxLayout;
        auto *icono = new IconoTema(tipo); icono->setFixedSize(22,22);
        fila->addWidget(icono);
        auto *label = texto(titulo); label->setBuddy(control);
        fila->addWidget(label,1);
        col->addLayout(fila); col->addWidget(control);
    };
    auto *monto = new QLineEdit;
    monto->setObjectName("montoSimulacion");monto->setMaxLength(32);
    monto->setPlaceholderText("1.00 a 10000000.00");
    monto->setMinimumWidth(0);monto->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Fixed);
    campoIcono(colMonto, "Monto solicitado (MXN)", monto, 8);
    auto *tasa = new QLineEdit;
    tasa->setObjectName("tasaSimulacion");tasa->setMaxLength(32);tasa->setPlaceholderText("0.00 a 200.00");
    campoIcono(colTasa, "Tasa nominal anual (%)", tasa, 2);
    form->addWidget(texto("Usa punto decimal, sin separadores de miles. Escribe 12 para 12 % anual; no introduzcas el CAT.", "caption"));
    form->addSpacing(8);
    form->addWidget(texto("03 · ELIGE EL PLAZO", "eyebrow"));
    auto *meses = new QLineEdit;
    meses->setObjectName("mesesSimulacion");meses->setMaxLength(32);meses->setPlaceholderText("1 a 480 meses enteros");
    campoIcono(form, "Tiempo para pagar", meses, 9);
    auto *plazos = new QHBoxLayout;
    plazos->setSpacing(8); form->addLayout(plazos);
    for(int plazo : {3,6,12,24}) {
        auto *rapido = boton(plazos, QString::number(plazo)+" meses");
        rapido->setObjectName("quickTerm"); rapido->setCheckable(true);
        rapido->setChecked(false);
        connect(rapido,&QPushButton::clicked,this,[meses,plazo]() { meses->setText(QString::number(plazo)); });
        connect(meses,&QLineEdit::textChanged,rapido,[rapido,plazo](const QString &valor) { rapido->setChecked(valor==QString::number(plazo)); });
        // Pulsar el plazo activo debe conservar su selección.
        connect(rapido,&QPushButton::clicked,rapido,[rapido,meses,plazo]() { rapido->setChecked(meses->text()==QString::number(plazo)); });
    }
    auto *calcular=boton(form,"Calcular préstamo",true);
    auto *estado=texto("Completa las condiciones y pulsa Calcular préstamo.","sampleNotice");
    estado->setObjectName("estadoSimulacion");form->addWidget(estado);
    form->addStretch();
    auto *metricas = new QVBoxLayout;
    metricas->setSpacing(12);
    zona->addLayout(metricas, 2);
    QList<QLabel*> cifras;
    const QStringList titulos = {"Cuota mensual regular", "Intereses totales", "Total por pagar"};
    const QStringList valores = {"—", "—", "—"};
    for (int i = 0; i < 3; ++i) {
        auto *c = tarjeta(metricas);
        c->setSpacing(5);
        c->addWidget(texto(titulos[i], "muted"));
        auto *valor = texto(valores[i], i == 0 ? "metricAccent" : "metric");
        cifras.append(valor);c->addWidget(valor);
        c->addWidget(texto("MXN", "caption"));
    }
    auto *detalle = tarjeta(sim);
    auto *encabezado = new QHBoxLayout;
    detalle->addLayout(encabezado);
    encabezado->addWidget(texto("Tabla de amortización", "section"));
    encabezado->addStretch();
    auto *resumen=texto("SIN CALCULAR","badge");encabezado->addWidget(resumen);
    auto *amortizacion=tabla(detalle,{"Mes","Saldo inicial","Interés","Capital","Pago","Saldo final"},{});
    amortizacion->setMinimumHeight(260);
    amortizacion->horizontalHeader()->setMinimumSectionSize(125);
    amortizacion->setObjectName("amortizationTable");
    amortizacion->setShowGrid(false);
    amortizacion->setSelectionMode(QAbstractItemView::NoSelection);
    for(int r=0;r<amortizacion->rowCount();++r)
        for(int c=0;c<amortizacion->columnCount();++c)
            amortizacion->item(r,c)->setTextAlignment((c==0?Qt::AlignCenter:Qt::AlignRight)|Qt::AlignVCenter);
    const QStringList ayudas={"Número del pago mensual.","Lo que debes al comenzar el mes.",
        "Costo por usar el dinero durante ese mes.","Parte del pago que reduce tu deuda.",
        "Importe que pagas ese mes: capital más interés.","Lo que queda por pagar después del abono."};
    for(int c=0;c<ayudas.size();++c) amortizacion->horizontalHeaderItem(c)->setToolTip(ayudas[c]);
    auto *interpretar = boton(detalle, "¿Cómo se interpreta? →");
    interpretar->setObjectName("helpLink");
    auto *pie = new QHBoxLayout;
    detalle->addLayout(pie);
    pie->addWidget(texto("Importes en MXN. Sin comisiones, seguros, impuestos ni CAT.", "caption"), 1);
    auto *guardar=boton(pie,"Guardar simulación");guardar->setEnabled(false);
    struct EstadoCalculo {
        CalculoPrestamo resultado;
        std::optional<CondicionesPrestamo> guardado;
        int guardadoId=0; // ID en MySQL del último guardado de esta pantalla.
        bool vigente=false,ocupado=false;
    };
    auto calculo=std::make_shared<EstadoCalculo>();
    auto leer=[=](){return EntradaPrestamo{nombre->text(),monto->text(),tasa->text(),meses->text()};};
    auto invalidar=[=]() {
        calculo->vigente=false;guardar->setEnabled(false);
        for(auto *valor:cifras)valor->setText("—");
        amortizacion->setRowCount(0);resumen->setText("SIN CALCULAR");
        estado->setText("Vuelve a calcular antes de guardar.");
    };
    for(auto *campo:{nombre,monto,tasa,meses})connect(campo,&QLineEdit::textChanged,this,invalidar);
    connect(calcular,&QPushButton::clicked,this,[=]() {
        if(calculo->ocupado)return;
        const auto resultado=MotorPrestamo::calcular(leer());
        invalidar();
        if(!resultado.valido()){estado->setText(resultado.error);return;}
        calculo->resultado=resultado;calculo->vigente=true;
        const QList<qint64> valores{resultado.regular,resultado.intereses,resultado.total};
        for(int i=0;i<3;++i)cifras[i]->setText("$"+MotorPrestamo::dinero(valores[i]));
        resumen->setText(QString::number(resultado.condiciones.meses)+" MESES · "+MotorPrestamo::decimal(resultado.condiciones.tasa)+" % ANUAL");
        amortizacion->setRowCount(resultado.cuotas.size());
        for(int fila=0;fila<resultado.cuotas.size();++fila) {
            const auto &q=resultado.cuotas[fila];
            const QStringList celdas{QString::number(q.numero),MotorPrestamo::dinero(q.inicial),MotorPrestamo::dinero(q.interes),MotorPrestamo::dinero(q.capital),MotorPrestamo::dinero(q.pago),MotorPrestamo::dinero(q.final)};
            for(int col=0;col<celdas.size();++col) {
                auto *item=new QTableWidgetItem(celdas[col]);
                item->setTextAlignment((col==0?Qt::AlignCenter:Qt::AlignRight)|Qt::AlignVCenter);
                amortizacion->setItem(fila,col,item);
            }
        }
        const bool repetido=calculo->guardado && *calculo->guardado==resultado.condiciones;
        guardar->setEnabled(!repetido);
        estado->setText(resultado.aviso+(repetido?" Esta simulación ya se guardó.":""));
    });
    connect(guardar,&QPushButton::clicked,this,[=]() {
        if(calculo->ocupado || !calculo->vigente || !calculo->resultado.valido())return;
        const auto datos=calculo->resultado.condiciones;
        const auto actual=MotorPrestamo::calcular(leer());
        if(!actual.valido() || !(actual.condiciones==datos)){invalidar();return;}
        if(calculo->guardado && *calculo->guardado==datos)return;
        calculo->ocupado=true;setEnabled(false);guardar->setEnabled(false);
        estado->setText("Guardando la simulación y todas sus cuotas…");
        const Sesion identidad=sesionActual;
        auto *observador=new QFutureWatcher<GuardadoSimulacion>(this);
        connect(observador,&QFutureWatcher<GuardadoSimulacion>::finished,this,[=]() {
            const auto resultado=observador->result();observador->deleteLater();
            calculo->ocupado=false;setEnabled(true);
            if(!resultado.correcto()){estado->setText(resultado.error);guardar->setEnabled(calculo->vigente);return;}
            calculo->guardado=datos;calculo->guardadoId=resultado.id;guardar->setEnabled(false);
            emit simulacionGuardada();
            estado->setText("Simulación guardada correctamente con todas sus cuotas. "+calculo->resultado.aviso);
        });
        observador->setFuture(QtConcurrent::run([identidad,datos]() {
            ConexionBD conexion;QString error;
            if(!conexion.abrir(error)){GuardadoSimulacion r;r.error=error;return r;}
            return ServicioSimulaciones(conexion.base()).guardar(identidad,datos);
        }));
    });
    sim->addStretch();

    auto *hist = pagina(pantallas, "Historial de simulaciones", "HISTORIAL  /  Consulta y organiza tus simulaciones guardadas.", "historial.png");
    auto *historial=new HistorialSimulaciones;
    hist->addWidget(historial,1);
    connect(pantallas,&QStackedWidget::currentChanged,this,[this,historial](int pagina){
        if(pagina==1)historial->recargar(sesionActual);
    });
    connect(this,&PanelPrincipal::simulacionGuardada,this,[this,historial]{historial->recargar(sesionActual);});
    // Si se elimina justo la simulación guardada desde Inicio, el mismo cálculo puede guardarse otra vez.
    connect(historial,&HistorialSimulaciones::simulacionEliminada,this,[calculo,guardar,estado](int id){
        if(!calculo->guardadoId || id!=calculo->guardadoId)return;
        calculo->guardado.reset();calculo->guardadoId=0;
        if(calculo->vigente && !calculo->ocupado){
            guardar->setEnabled(true);
            estado->setText("La simulación guardada se eliminó del historial. Puedes volver a guardar este cálculo.");
        }
    });

    auto *comp = pagina(pantallas, "Compara tus opciones", "COMPARADOR  /  Compara pagos, intereses y plazos de tus simulaciones guardadas.", "comparador.png");
    auto *comparador=new ComparadorSimulaciones;comp->addWidget(comparador);
    connect(pantallas,&QStackedWidget::currentChanged,this,[this,comparador](int pagina){if(pagina==2)comparador->iniciar(sesionActual);});

    comp->addStretch();
    auto *ayuda = new PantallaAyuda;
    pantallas->addWidget(ayuda);
    auto *cuenta=pagina(pantallas,"Mi cuenta","PERFIL  /  Consulta y edita tus datos.");
    // La tarjeta usa toda la columna centrada: sin ancho máximo propio ni huecos a la derecha.
    auto *marco=new QFrame;marco->setObjectName("card");cuenta->addWidget(marco);
    auto *perfil=new QVBoxLayout(marco);perfil->setContentsMargins(28,28,28,28);perfil->setSpacing(22);
    // Encabezado: foto editable, identidad y la acción principal con texto visible.
    auto *cabecera=new QHBoxLayout;cabecera->setSpacing(20);perfil->addLayout(cabecera);
    auto *avatar=new AvatarCliente;avatar->setFixedSize(96,96);auto *camara=botonFoto();cabecera->addWidget(avatarEditable(avatar,camara),0,Qt::AlignVCenter);
    auto *identidad=new QVBoxLayout;identidad->setSpacing(6);cabecera->addLayout(identidad,1);
    identidad->addStretch();identidad->addWidget(texto("CLIENTE","badge"),0,Qt::AlignLeft);
    auto *nombrePerfil=texto("","title");identidad->addWidget(nombrePerfil);
    auto *correoCabecera=texto("","muted");identidad->addWidget(correoCabecera);identidad->addStretch();
    auto *editar=new QPushButton("Editar mis datos");editar->setObjectName("editarPerfil");usarRol(editar,"principal");
    editar->setToolTip("Editar mis datos");editar->setAccessibleName("Editar mis datos");editar->setCursor(Qt::PointingHandCursor);
    QPixmap lapiz(24,24);lapiz.fill(Qt::transparent);
    {QPainter p(&lapiz);p.setRenderHint(QPainter::Antialiasing);p.setPen(QPen(QColor("#17100e"),1.8,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));p.setBrush(Qt::NoBrush);
     QPolygonF contorno;contorno<<QPointF(4,16)<<QPointF(16,4)<<QPointF(20,8)<<QPointF(8,20)<<QPointF(3,21)<<QPointF(4,16);p.drawPolyline(contorno);p.drawLine(QPointF(13,7),QPointF(17,11));}
    editar->setIcon(QIcon(lapiz));editar->setIconSize(QSize(18,18));cabecera->addWidget(editar,0,Qt::AlignVCenter);

    // Datos personales en fichas: dos columnas desde 560 px; el correo ocupa la fila completa.
    auto *encabezadoDatos=new QVBoxLayout;encabezadoDatos->setSpacing(4);perfil->addLayout(encabezadoDatos);
    encabezadoDatos->addWidget(texto("Datos personales","section"));
    encabezadoDatos->addWidget(texto("Para modificarlos usa Editar mis datos; los cambios confirmados se guardan en tu cuenta.","caption"));
    auto *fichas=new RejillaAdaptable(560,100000,12);perfil->addWidget(fichas);
    auto ficha=[fichas](int icono,const QString &titulo,bool completo){return agregarDato(fichas,icono,titulo,{},completo);};
    auto *correoPerfil=ficha(10,"Correo electrónico",true);
    auto *nombresPerfil=ficha(11,"Nombre(s)",false);
    auto *fechaPerfil=ficha(9,"Fecha de nacimiento",false);
    auto *paternoPerfil=ficha(14,"Apellido paterno",false);
    auto *maternoPerfil=ficha(14,"Apellido materno",false);

    // Seguridad y actividad: lado a lado desde 760 px, apiladas en ventanas estrechas.
    auto *paneles=new RejillaAdaptable(760,100000,16);perfil->addWidget(paneles);
    auto panel=[paneles](int icono,const QString &titulo,const QString &descripcion){QVBoxLayout *l=nullptr;paneles->agregar(crearSeccion(icono,titulo,descripcion,&l));return l;};
    auto *seg=panel(12,"Seguridad de la cuenta","Contraseña protegida");
    seg->addWidget(texto("Tu contraseña nunca se muestra en pantalla. Para cambiarla necesitarás escribir la actual.","muted"));
    seg->addStretch();
    auto *cambiarClave=new QPushButton("Cambiar contraseña");cambiarClave->setCursor(Qt::PointingHandCursor);filaAcciones(seg)->addWidget(cambiarClave);
    auto *act=panel(13,"Tu actividad","Resumen de tus simulaciones guardadas");
    auto *resumenActividad=new QHBoxLayout;resumenActividad->setSpacing(28);act->addLayout(resumenActividad);
    auto *columnaTotal=new QVBoxLayout;columnaTotal->setSpacing(2);resumenActividad->addLayout(columnaTotal);
    auto *totalSimulaciones=texto("—","metricAccent");columnaTotal->addWidget(totalSimulaciones);columnaTotal->addWidget(texto("Simulaciones guardadas","caption"));columnaTotal->addStretch();
    auto *columnaUltima=new QVBoxLayout;columnaUltima->setSpacing(3);resumenActividad->addLayout(columnaUltima,1);
    columnaUltima->addWidget(texto("Última simulación","caption"));
    auto *ultimaSimulacion=texto("—","infoValue");columnaUltima->addWidget(ultimaSimulacion);
    auto *detalleUltima=texto("","caption");columnaUltima->addWidget(detalleUltima);columnaUltima->addStretch();
    act->addStretch();
    auto *verHistorial=new QPushButton("Ver mi historial  →");verHistorial->setCursor(Qt::PointingHandCursor);filaAcciones(act)->addWidget(verHistorial);
    connect(verHistorial,&QPushButton::clicked,this,[pantallas](){pantallas->setCurrentIndex(1);});
    // Solo lectura: reutiliza ServicioHistorial en un hilo; una consulta más reciente descarta la anterior.
    auto consultaActividad=std::make_shared<quint64>(0);
    auto cargarActividad=[this,consultaActividad,totalSimulaciones,ultimaSimulacion,detalleUltima](){
        const quint64 solicitud=++*consultaActividad;const Sesion identidad=sesionActual;
        detalleUltima->setText("Consultando tu historial…");
        auto *observador=new QFutureWatcher<ResultadoHistorial>(this);
        connect(observador,&QFutureWatcher<ResultadoHistorial>::finished,this,[=](){
            const auto r=observador->result();observador->deleteLater();
            if(solicitud!=*consultaActividad)return;
            if(!r.correcto()){totalSimulaciones->setText("—");ultimaSimulacion->setText("—");detalleUltima->setText("No se pudo consultar tu actividad. Vuelve a abrir Mi cuenta para reintentar.");return;}
            totalSimulaciones->setText(QString::number(r.registros.size()));
            if(r.registros.isEmpty()){ultimaSimulacion->setText("Aún no tienes simulaciones");detalleUltima->setText("Calcula y guarda una desde Inicio.");return;}
            const auto &u=r.registros.first();const QLocale mx(QLocale::Spanish,QLocale::Mexico);
            ultimaSimulacion->setText(u.nombre);
            detalleUltima->setText("$"+MotorPrestamo::dinero(u.montoCentavos)+"  ·  "+mx.toString(u.tasaDiezmilesimas/10000.0,'f',u.tasaDiezmilesimas%100?4:2)+" %  ·  "+QString::number(u.meses)+(u.meses==1?" mes":" meses"));
        });
        observador->setFuture(QtConcurrent::run([identidad](){
            ConexionBD conexion;QString error;
            if(!conexion.abrir(error)){ResultadoHistorial r;r.error=error;return r;}
            return ServicioHistorial(conexion.base()).listar(identidad);
        }));
    };
    connect(pantallas,&QStackedWidget::currentChanged,this,[cargarActividad](int pagina){if(pagina==4)cargarActividad();});

    // Se llena con la sesión real mediante cargarPerfilSesion antes de mostrar el panel.
    struct PerfilCuenta {QString nombre,correo,paterno,materno;QDate nacimiento;QByteArray clave;QPixmap foto;};
    auto modelo=std::make_shared<PerfilCuenta>();
    connect(camara,&QPushButton::clicked,this,[this,modelo,avatar,avatarLateral](){if(editarFoto(this,modelo->foto,[](){return true;},&sesionActual)){avatar->setFoto(modelo->foto);avatarLateral->setFoto(modelo->foto);}});

    auto actualizar=[modelo,nombrePerfil,correoCabecera,correoPerfil,nombresPerfil,paternoPerfil,maternoPerfil,fechaPerfil,saludoLateral](){
        saludoLateral->setText("Bienvenido, "+(modelo->nombre.isEmpty()?QString("Usuario"):modelo->nombre));
        nombrePerfil->setText(nombreCompleto(modelo->nombre,modelo->paterno,modelo->materno));
        correoCabecera->setText(modelo->correo);correoPerfil->setText(modelo->correo);
        nombresPerfil->setText(modelo->nombre);paternoPerfil->setText(modelo->paterno);maternoPerfil->setText(modelo->materno);
        fechaPerfil->setText(fechaLarga(modelo->nacimiento));
    };actualizar();
    connect(this,&PanelPrincipal::cargarPerfilSesion,this,[this,modelo,actualizar,avatar,avatarLateral](const QString &nombres,const QString &paterno,const QString &materno,const QString &correo,const QDate &nacimiento){
        modelo->nombre=nombres;modelo->paterno=paterno;modelo->materno=materno;
        modelo->correo=correo;modelo->nacimiento=nacimiento;modelo->clave.clear();modelo->foto=QPixmap(sesionActual.fotoRuta);
        avatar->setFoto(modelo->foto);avatarLateral->setFoto(modelo->foto);actualizar();
    });
    // "Cambiar contraseña" abre el mismo editor: la contraseña se cambia ahí con la actual.
    auto abrirEditor=[this,modelo,actualizar](){
        if(editarPerfil(this,modelo->nombre,modelo->paterno,modelo->materno,modelo->correo,modelo->nacimiento,[](const QString &,const QString &){return true;},&sesionActual))actualizar();
    };
    connect(editar,&QPushButton::clicked,this,abrirEditor);
    connect(cambiarClave,&QPushButton::clicked,this,abrirEditor);
    cuenta->addStretch();

    connect(interpretar,&QPushButton::clicked,this,[pantallas,ayuda]() {
        ayuda->mostrarTablaAmortizacion();
        pantallas->setCurrentWidget(ayuda);
    });
}
