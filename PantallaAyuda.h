#include "Presentacion.h"
#pragma once
#include "ContenidoAyuda.h"
#include "FondoAcceso.h"
#include "IconosVisuales.h"
#include "EstructuraPanel.h"
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QResizeEvent>
#include <QDesktopServices>
#include <QUrl>

class RejillaTemas : public QWidget
{
public:
    explicit RejillaTemas(QWidget *parent = nullptr) : QWidget(parent)
    {
        setObjectName("helpContent");
        grid = new QGridLayout(this);
        grid->setContentsMargins(0,0,0,0);
        grid->setSpacing(16);
        grid->setSizeConstraint(QLayout::SetNoConstraint);
        connect(&Apariencia::actual(), &Apariencia::cambiada, this, [this] { distribuir(); });
    }
    QSize minimumSizeHint() const override { return QSize(0,grid->minimumSize().height()); }
    void agregar(QPushButton *b) { botones.append(b); distribuir(); }
protected:
    void resizeEvent(QResizeEvent *event) override { QWidget::resizeEvent(event); distribuir(); }
private:
    void distribuir()
    {
        const int columnas = width() >= medida(870) ? 3 : width() >= medida(506) ? 2 : 1;
        const int alto = columnas == 1 ? medida(150) : qMax(232, medida(190));
        for (int i=0;i<botones.size();++i) {
            botones[i]->setFixedHeight(alto);
            grid->addWidget(botones[i],i/columnas,i%columnas);
        }
        for (int i=0;i<3;++i) grid->setColumnStretch(i,i<columnas ? 1 : 0);
    }
    QGridLayout *grid;
    QList<QPushButton *> botones;
};

// Detalle de un tema: artículo de lectura (~860 px) y, en pantallas anchas, un índice lateral.
class CuerpoTema : public QWidget
{
public:
    CuerpoTema(QWidget *articulo, QWidget *lateral) : lateral(lateral)
    {
        setObjectName("cuerpoTema");
        articulo->setObjectName("cuerpoTema");
        auto *l = new QHBoxLayout(this);
        l->setContentsMargins(0,0,0,0);
        l->setSpacing(24);
        l->addWidget(articulo, 1);
        if (lateral) { lateral->setFixedWidth(300); l->addWidget(lateral, 0, Qt::AlignTop); }
        l->addStretch(0); /* El sobrante queda a la derecha: el artículo no se centra. */
    }
protected:
    void resizeEvent(QResizeEvent *event) override
    {
        QWidget::resizeEvent(event);
        if (lateral) lateral->setVisible(width() >= medida(1060));
    }
private:
    QWidget *lateral;
};

class PantallaAyuda : public QWidget
{
public:
    explicit PantallaAyuda(QWidget *parent = nullptr) : QWidget(parent)
    {
        auto *raiz = new QVBoxLayout(this);
        raiz->setContentsMargins(0,0,0,0);
        vistas = new QStackedWidget;
        raiz->addWidget(vistas);
        connect(vistas, &QStackedWidget::currentChanged, this, [this]{ entradaSuave(vistas->currentWidget()); });
        auto nuevaPagina = [this]() {
            auto *fondo = new FondoAcceso;
            fondo->setObjectName("page");
            auto *layout = columnaCentrada(fondo);
            auto *scroll = new QScrollArea;
            scroll->setWidgetResizable(true);
            scroll->setWidget(fondo);
            vistas->addWidget(scroll);
            return layout;
        };
        const QStringList titulos = {"Sobre el simulador", "Cómo usar el software", "Tasa de interés", "Ejemplo de préstamo",
                                    "Monto, tasa y plazo", "Tabla de amortización", "Glosario financiero", "Fuentes y consultas"};
        const QStringList resumenes = {
            "Conoce el objetivo, el alcance y las funciones disponibles en el simulador.",
            "Recorre el inicio, el historial y el comparador paso a paso.",
            "Entiende cómo un porcentaje se convierte en intereses en pesos.",
            "Sigue un préstamo de $12,000 durante tres meses, pago por pago.",
            "Descubre qué cambia en tus pagos al modificar estas condiciones.",
            "Aprende a leer el saldo, los intereses y el abono a capital.",
            "Consulta 32 conceptos explicados con lenguaje sencillo y ejemplos.",
            "Amplía tus conocimientos con materiales de Banxico y CONDUSEF."};
        auto *indice = nuevaPagina();
        encabezadoPagina(indice, "ACERCA DE", "Aprende sobre tu préstamo",
                         "Elige un tema para consultar su explicación. Puedes pulsar cualquier parte de la tarjeta.", 0);
        auto *rejilla = new RejillaTemas;
        indice->addWidget(rejilla);
        indice->addStretch();
        const auto guia = guiaPrestamos();
        for (int i=0;i<titulos.size();++i) {
            auto *b = new QPushButton;
            b->setObjectName("topicCard");
            b->setAccessibleName(titulos[i]);
            b->setAccessibleDescription(resumenes[i]);
            b->setCursor(Qt::PointingHandCursor);
            b->setMinimumWidth(245);
            b->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
            auto *box = new QVBoxLayout(b);
            box->setContentsMargins(20,20,20,18);
            box->setSpacing(12);
            auto *cabecera = new QHBoxLayout;
            auto *titulo = label(titulos[i],"section");
            titulo->setAttribute(Qt::WA_TransparentForMouseEvents);
            cabecera->addWidget(titulo,1);
            cabecera->addWidget(new IconoTema(i),0,Qt::AlignTop);
            box->addLayout(cabecera);
            auto *resumen = label(resumenes[i],"muted");
            resumen->setAttribute(Qt::WA_TransparentForMouseEvents);
            box->addWidget(resumen);
            box->addStretch();
            auto *mas = label("Conocer más  →", "topicLink");
            mas->setAttribute(Qt::WA_TransparentForMouseEvents);
            box->addWidget(mas);
            rejilla->agregar(b);
            tarjetas.append(b);

            // Encabezado: categoría con posición, título, resumen e icono del tema.
            auto *detalle = nuevaPagina();
            auto *volver = new QPushButton("← Volver a los temas");
            volver->setCursor(Qt::PointingHandCursor);
            detalle->addWidget(volver,0,Qt::AlignLeft);
            auto *encabezado = new QHBoxLayout;
            encabezado->setSpacing(20);
            detalle->addLayout(encabezado);
            auto *textos = new QVBoxLayout;
            textos->setSpacing(10);
            encabezado->addLayout(textos,1);
            textos->addWidget(label(QString("ACERCA DE  ·  TEMA %1 DE %2").arg(i+1).arg(titulos.size()),"eyebrow"));
            textos->addWidget(label(titulos[i],"title"));
            textos->addWidget(label(resumenes[i],"muted"));
            encabezado->addWidget(marcoIcono(i,64,40),0,Qt::AlignTop);

            auto *articulo = new QWidget;
            auto *lectura = new QVBoxLayout(articulo);
            lectura->setContentsMargins(0,0,0,0);
            lectura->setSpacing(16);
            QFrame *lateral = nullptr;
            if (i<guia.size()) {
                // Cada sección en su propio bloque numerado; los avisos y ejemplos cambian de estilo.
                articulo->setMaximumWidth(860);
                lateral = new QFrame;
                lateral->setObjectName("card");
                auto *indiceLateral = new QVBoxLayout(lateral);
                indiceLateral->setContentsMargins(20,20,20,20);
                indiceLateral->setSpacing(4);
                indiceLateral->addWidget(label("EN ESTE TEMA","eyebrow"));
                indiceLateral->addSpacing(8);
                const auto secciones = seccionesGuia(i,guia[i].second);
                for (int j=0;j<secciones.size();++j) {
                    auto *bloque = bloqueGuia(i,j,secciones[j].first,secciones[j].second);
                    lectura->addWidget(bloque);
                    auto *ir = new QPushButton(QString::number(j+1).rightJustified(2,'0')+"   "+secciones[j].first);
                    ir->setObjectName("indiceTema");
                    ir->setCursor(Qt::PointingHandCursor);
                    indiceLateral->addWidget(ir);
                    connect(ir,&QPushButton::clicked,this,[this,i,bloque]() {
                        auto *scroll = qobject_cast<QScrollArea *>(vistas->widget(i+1));
                        // Entrega B: la lectura se desliza hasta la sección en lugar de saltar.
                        desplazarSuave(scroll->verticalScrollBar(),bloque->mapTo(scroll->widget(),QPoint(0,0)).y()-16);
                    });
                }
            } else if (i==6) {
                lectura->addWidget(new DocumentoLectura("<p style='font-size:15px;margin-top:0;margin-bottom:0'>Los términos van de los conceptos básicos del préstamo a los cargos y situaciones que este simulador no calcula, como comisiones, CAT o mora.</p>"));
                auto *terminos = new RejillaAdaptable(640,100000,12);
                for (const auto &termino : glosarioPrestamos()) {
                    auto *ficha = new QFrame;
                    ficha->setObjectName("infoTile");
                    auto *l = new QVBoxLayout(ficha);
                    l->setContentsMargins(18,16,18,16);
                    l->setSpacing(6);
                    auto *nombre = parrafo(termino.first);
                    nombre->setObjectName("terminoGlosario");
                    l->addWidget(nombre);
                    l->addWidget(parrafo(termino.second));
                    l->addStretch();
                    terminos->agregar(ficha);
                }
                lectura->addWidget(terminos);
            } else {
                lectura->addWidget(bloqueSimple("Conceptos contrastados con materiales de educación financiera de Banco de México y CONDUSEF. Los ejemplos numéricos fueron calculados para esta guía; no son ofertas de una institución."));
                const QStringList nombres={"Banco de México · Glosario financiero","CONDUSEF · Aprende sobre el crédito","Banco de México · Explicaciones del CAT"};
                const QStringList urls={"https://contigo.banxico.org.mx/glosario.html","https://webappsos.condusef.gob.mx/EducaTuCartera/credito.html","https://www.banxico.org.mx/CAT/Explicaciones.html"};
                const QList<int> iconos={6,8,2};
                auto *fuentes = new RejillaAdaptable(560,860,16);
                for (int j=0;j<urls.size();++j) {
                    auto *fuente = new QPushButton;
                    fuente->setObjectName("fuenteCard");
                    fuente->setCursor(Qt::PointingHandCursor);
                    fuente->setAccessibleName(nombres[j]);
                    fuente->setToolTip(urls[j]);
                    alCambiarApariencia(fuente, [fuente] { fuente->setFixedHeight(qMax(204, medida(170))); });
                    fuente->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
                    auto *l = new QVBoxLayout(fuente);
                    l->setContentsMargins(20,18,20,18);
                    l->setSpacing(8);
                    auto *icono = marcoIcono(iconos[j]);
                    icono->setAttribute(Qt::WA_TransparentForMouseEvents);
                    l->addWidget(icono);
                    auto *nombre = label(nombres[j],"section");
                    auto *sitio = label(QUrl(urls[j]).host(),"caption");
                    auto *abrir = label("Abrir sitio  ↗","topicLink");
                    l->addWidget(nombre);
                    l->addWidget(sitio);
                    l->addStretch();
                    l->addWidget(abrir);
                    for (auto *t : {nombre,sitio,abrir}) t->setAttribute(Qt::WA_TransparentForMouseEvents);
                    connect(fuente,&QPushButton::clicked,this,[url=urls[j]]() { QDesktopServices::openUrl(QUrl(url)); });
                    fuentes->agregar(fuente);
                }
                lectura->addWidget(fuentes);
            }

            // Navegación entre temas al terminar la lectura.
            auto *filaTemas = new FilaAdaptable(560);
            auto *navegacion = filaTemas->caja;
            lectura->addSpacing(8);
            lectura->addWidget(filaTemas);
            if (i>0) navegacion->addWidget(botonNavegacion(i-1,titulos[i-1],false),1); else navegacion->addStretch(1);
            if (i+1<titulos.size()) navegacion->addWidget(botonNavegacion(i+1,titulos[i+1],true),1); else navegacion->addStretch(1);
            lectura->addStretch();
            detalle->addWidget(new CuerpoTema(articulo,lateral));
            detalle->addStretch();
            connect(b,&QPushButton::clicked,this,[this,i]() { abrirTema(i); });
            connect(volver,&QPushButton::clicked,this,[this,b]() { vistas->setCurrentIndex(0); b->setFocus(); });
        }
    }
    void mostrarTablaAmortizacion() { abrirTema(5); }
private:
    QStackedWidget *vistas;
    QList<QPushButton *> tarjetas;
    void abrirTema(int tema)
    {
        vistas->setCurrentIndex(tema+1);
        auto *scroll=qobject_cast<QScrollArea *>(vistas->currentWidget());
        scroll->verticalScrollBar()->setValue(0);
    }
    QPushButton *botonNavegacion(int destino, const QString &titulo, bool siguiente)
    {
        auto *n = new QPushButton;
        n->setObjectName("navTema");
        n->setCursor(Qt::PointingHandCursor);
        n->setAccessibleName(QString(siguiente ? "Siguiente tema: " : "Tema anterior: ")+titulo);
        alCambiarApariencia(n, [n] { n->setFixedHeight(medida(80)); });
        n->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
        auto *l = new QVBoxLayout(n);
        l->setContentsMargins(20,14,20,14);
        l->setSpacing(4);
        auto *direccion = label(siguiente ? "SIGUIENTE TEMA  →" : "←  TEMA ANTERIOR","caption");
        auto *nombre = label(titulo,"section");
        for (auto *t : {direccion,nombre}) {
            t->setWordWrap(false);
            t->setAttribute(Qt::WA_TransparentForMouseEvents);
            if (siguiente) t->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
            l->addWidget(t);
        }
        connect(n,&QPushButton::clicked,this,[this,destino]() { abrirTema(destino); });
        return n;
    }
    // Divide la guía en secciones (título, texto) sin cambiar el contenido educativo.
    static QList<QPair<QString,QString>> seccionesGuia(int tema,const QString &texto) {
        const QList<QStringList> titulos={
            {"Para qué sirve","Lo que puedes hacer","Alcance de la simulación"},
            {"Acceso y registro","Configura tu simulación","Límites y guardado","Organiza tu historial","Compara tus opciones","Cambia la apariencia","Ayuda y cierre de sesión"},
            {"Porcentaje y dinero","De tasa anual a mensual","Primer pago","Los intereses disminuyen","La clave: el saldo pendiente"},
            {"Condiciones del ejemplo","Mes 1","Mes 2","Mes 3","Resultado final","Caso sin intereses"},
            {"Monto","Tasa","Plazo","Compara dos plazos","Antes de decidir"},
            {"Cómo leer cada columna","Sigue el recorrido del dinero","Interés y capital","Fórmula del pago","Interpretación"}};
        QList<QPair<QString,QString>> secciones;const auto bloques=texto.split("\n\n",Qt::SkipEmptyParts);
        for(int j=0;j<bloques.size();++j){QString b=bloques[j];const auto salto=b.indexOf('\n');if(salto>0 && b.left(salto)==b.left(salto).toUpper())b=b.mid(salto+1);else if(b.startsWith("MÁS ") || b.startsWith("FUNCIONES DISPONIBLES:"))b=b.mid(b.indexOf(':')+1).trimmed();
            secciones.append({j<titulos[tema].size()?titulos[tema][j]:"Para tener en cuenta",b});}
        return secciones;
    }
    // 0: sección normal; 1: aviso (límites del modelo); 2: ejemplo numérico.
    static int tipoBloque(int tema,int seccion) {
        static const QList<QPair<int,int>> avisos={{0,2},{1,2},{2,4},{4,4},{5,4}};
        static const QList<QPair<int,int>> ejemplos={{2,2},{3,5},{4,3},{5,3}};
        return avisos.contains({tema,seccion})?1:ejemplos.contains({tema,seccion})?2:0;
    }
    // Los meses del ejemplo se presentan como tabla con las mismas palabras y cifras de la guía.
    static QString cuerpoHtml(int tema,int seccion,const QString &texto) {
        const QString estilo="font-size:15px;margin-top:0;margin-bottom:0";
        if(tema==3 && seccion>=1 && seccion<=3 && texto.contains(": ")) {
            QString filas;const auto partes=texto.mid(texto.indexOf(": ")+2).split("; ");
            for(int k=0;k<partes.size();++k){QString parte=partes[k].trimmed();if(parte.endsWith('.'))parte.chop(1);
                const auto corte=parte.lastIndexOf(" $");if(corte<0)return "<p style='"+estilo+"'>"+escaparTexto(texto)+"</p>";
                QString nombre=parte.left(corte);nombre[0]=nombre[0].toUpper();const bool ultimo=k==partes.size()-1;
                filas+=QString("<tr><td style='padding:7px 12px;color:%1'>%2</td><td align='right' style='padding:7px 12px;color:%3;font-weight:%4'>%5</td></tr>")
                    .arg(QString(ultimo?"{acento}":"{textoSuave}"),escaparTexto(nombre),QString(ultimo?"{acento}":"{texto}"),QString(ultimo?"700":"600"),escaparTexto(parte.mid(corte+1)));}
            return "<table width='100%' cellspacing='0' style='font-size:15px'>"+filas+"</table>";
        }
        return "<p style='"+estilo+"'>"+escaparTexto(texto)+"</p>";
    }
    static QFrame *bloqueGuia(int tema,int seccion,const QString &titulo,const QString &texto) {
        const int tipo=tipoBloque(tema,seccion);
        auto *f=new QFrame;f->setObjectName(tipo==1?"bloqueAviso":tipo==2?"bloqueEjemplo":"bloqueGuia");
        auto *l=new QHBoxLayout(f);l->setContentsMargins(0,20,24,18);l->setSpacing(16);
        auto *acento=new QFrame;acento->setObjectName("acentoGuia");acento->setFixedWidth(4);l->addWidget(acento);
        auto *numero=new QLabel(QString::number(seccion+1).rightJustified(2,'0'));numero->setObjectName("numeroSeccion");
        numero->setFixedSize(34,34);numero->setAlignment(Qt::AlignCenter);l->addWidget(numero,0,Qt::AlignTop);
        auto *contenido=new QVBoxLayout;contenido->setSpacing(8);l->addLayout(contenido,1);
        if(tipo){auto *etiqueta=label(tipo==1?"IMPORTANTE":"EJEMPLO","etiquetaBloque");etiqueta->setWordWrap(false);contenido->addWidget(etiqueta,0,Qt::AlignLeft);}
        auto *nombre=parrafo(titulo);nombre->setObjectName("section");contenido->addWidget(nombre);
        auto *lector=new DocumentoLectura(cuerpoHtml(tema,seccion,texto));lector->document()->setDocumentMargin(0);contenido->addWidget(lector);
        return f;
    }
    static QFrame *bloqueSimple(const QString &texto) {
        auto *f=new QFrame;f->setObjectName("bloqueAviso");
        auto *l=new QHBoxLayout(f);l->setContentsMargins(0,18,24,18);l->setSpacing(16);
        auto *acento=new QFrame;acento->setObjectName("acentoGuia");acento->setFixedWidth(4);l->addWidget(acento);
        auto *contenido=new QVBoxLayout;contenido->setSpacing(8);l->addLayout(contenido,1);
        auto *etiqueta=label("NOTA","etiquetaBloque");etiqueta->setWordWrap(false);contenido->addWidget(etiqueta,0,Qt::AlignLeft);
        contenido->addWidget(parrafo(texto));
        return f;
    }
    static QLabel *label(const QString &t,const char *tipo="") {
        auto *l=new QLabel(t); l->setWordWrap(true); l->setObjectName(tipo); return l;
    }
    static QLabel *parrafo(const QString &t) {
        auto *l=label(t); l->setTextFormat(Qt::PlainText);
        l->setTextInteractionFlags(Qt::TextSelectableByMouse | Qt::TextSelectableByKeyboard);
        return l;
    }
};
