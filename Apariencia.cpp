#include "Apariencia.h"
#include <QFontDatabase>
#include <QFontMetricsF>
#include <QMutexLocker>
#include <QRegularExpression>
#include <QSettings>

namespace {
// Mezcla dos colores: 0 deja el primero y 100 deja el segundo.
QColor mezclar(const QColor &a, const QColor &b, int porcentaje)
{
    auto parte = [porcentaje](int x, int y) { return x + (y - x) * porcentaje / 100; };
    return QColor(parte(a.red(), b.red()), parte(a.green(), b.green()), parte(a.blue(), b.blue()));
}

// Ancho de un texto de muestra con una letra, un tamaño y un grosor.
double anchoTexto(const QString &letra, double tamano, int grosor)
{
    QFont fuente(letra);
    fuente.setPixelSize(qRound(tamano));
    fuente.setWeight(QFont::Weight(grosor));
    return QFontMetricsF(fuente).horizontalAdvance("Ver información de la cuenta");
}

// El elemento con ese nombre o, si no existe, el primero (el original).
template <typename T>
T buscar(const QList<T> &lista, const QString &nombre)
{
    for (const T &elemento : lista)
        if (elemento.nombre == nombre) return elemento;
    return lista.first();
}
}

bool Preferencias::operator==(const Preferencias &otra) const
{
    return tema == otra.tema && letra == otra.letra && tamano == otra.tamano && grosor == otra.grosor
        && esquinas == otra.esquinas && menuCompleto == otra.menuCompleto && fondo == otra.fondo
        && tarjetas == otra.tarjetas && botones == otra.botones && animaciones == otra.animaciones;
}

Apariencia::Apariencia() { usar(Preferencias()); }

Apariencia &Apariencia::actual()
{
    static Apariencia unica;
    return unica;
}

const QList<Tema> &Apariencia::temas()
{
    // Nombre, ¿claro?, fondo, tarjeta, campo, borde, acento, título, tenue y cinta.
    static const QList<Tema> lista = {
        {"Cobre", false, "#08090c", "#171719", "#1b1b20", "#484248", "#ed916f", "#f4f4f5", "#b9ada9", "#a84729"},
        {"Medianoche dorada", false, "#0a0e1a", "#121829", "#182036", "#3a4560", "#e6b85c", "#f5f7fb", "#a3adc2", "#2e4a8c"},
        {"Petróleo y mandarina", false, "#061518", "#0d2024", "#132a2f", "#2f4d54", "#f7a859", "#f0f8f9", "#98b2b7", "#0e6470"},
        {"Carbón y limón", false, "#0d0e0a", "#171812", "#1f2119", "#45483a", "#d9e24c", "#f8f9f0", "#abad9c", "#59601a"},
        {"Café y crema", false, "#120c08", "#1e1510", "#271c16", "#523f33", "#ebcba0", "#fbf5ee", "#b8a595", "#6b4226"},
        {"Plata lunar", false, "#0c0d0f", "#16181b", "#1d2024", "#43484f", "#d3d9e2", "#fafbfc", "#a4aab3", "#4a5462"},
        {"Rojo toro", false, "#120606", "#1e0c0c", "#281212", "#562e2c", "#ff7a6b", "#fff3f1", "#c4a19c", "#a3191c"},
        {"Ciruela y oro rosa", false, "#150b13", "#21131e", "#2a1a27", "#553d4f", "#edb1a3", "#fcf4f6", "#bca3b3", "#7a2f5e"},
        {"Chocolate y fresa", false, "#170d0c", "#241614", "#2e1d1a", "#573a35", "#ff9fb2", "#fdf3f1", "#c3a5a0", "#7a2d3a"},
        {"Índigo y lila", false, "#0c0a20", "#151231", "#1c183e", "#3d3769", "#bcaaff", "#f5f3ff", "#a8a3cc", "#4a35b8"},
        {"Blanco y negro", false, "#000000", "#0d0d0d", "#161616", "#6a6a6a", "#ffffff", "#ffffff", "#c4c4c4", "#3a3a3a"},
        {"Atardecer violeta", false, "#180a22", "#251233", "#2f183f", "#573466", "#ffae6b", "#fff5f0", "#c4a3cc", "#a02f7d"},
        {"Esmeralda y oro", false, "#03140f", "#092119", "#0e2b21", "#265244", "#e8c968", "#f2faf6", "#96b8a9", "#0f7a55"},
        {"Gris y cielo", false, "#26282c", "#313439", "#393d43", "#5a6069", "#93c0ff", "#f5f6f8", "#bcc1c9", "#3f5f8c"},
        {"Oliva y crema", false, "#1a1c0e", "#272a17", "#31341e", "#585c39", "#efe6b5", "#fbfaee", "#bfc0a0", "#6b7026"},
        {"Navidad", false, "#05190f", "#0c2619", "#133122", "#305a44", "#ff8a80", "#fbf8ef", "#a5c0b0", "#b01f2a"},
        {"Eucalipto", false, "#1d2724", "#283430", "#313f3a", "#55675f", "#a9e0cc", "#f2f7f5", "#b6c7c0", "#3f7566"},
        {"Antifaz", false, "#09060b", "#15101a", "#1e1724", "#463852", "#cf8bff", "#fcf5ff", "#b9aac4", "#e0103f"},
        {"Barro y crema", true, "#faf3ea", "#fffdf9", "#fbf6ee", "#ddcbb8", "#b04a26", "#2e1d14", "#7a6252", "#e39a6f"},
        {"Lavanda", true, "#f5f1fc", "#ffffff", "#faf8fe", "#d3c7ea", "#6941c6", "#231642", "#665b80", "#b79cf0"},
        {"Arena y turquesa", true, "#f8f1e3", "#fffdf8", "#fbf6eb", "#ddcfb4", "#0b7570", "#2b2417", "#746650", "#4db8ae"},
        {"Salvia", true, "#f1f4ec", "#ffffff", "#f8faf5", "#cbd5bf", "#4c6b3a", "#1f2a18", "#616e57", "#a9c192"},
        {"Papel y tinta", true, "#f7f7f5", "#ffffff", "#fafaf9", "#d4d4d0", "#1f1f1f", "#111111", "#5e5e5a", "#cfcfca"},
        {"Banco clásico", true, "#f6f3ea", "#ffffff", "#faf8f2", "#d6cfbc", "#1b2f5b", "#141c2e", "#5f6473", "#c9a34e"},
        {"Champaña", true, "#fbf8ef", "#ffffff", "#fdfbf5", "#e3d8bc", "#8a6a14", "#2c2412", "#756a4e", "#e3c565"},
        {"Menta y chocolate", true, "#ecf7f1", "#ffffff", "#f6fbf8", "#c0dccd", "#6b3a24", "#24160f", "#4e534c", "#8fd6b4"},
        {"Mármol y esmeralda", true, "#f5f6f5", "#ffffff", "#fafbfa", "#d2d8d5", "#046b4d", "#13211c", "#48554f", "#a9cdbd"},
        {"Café con leche", true, "#ece2d7", "#faf5ef", "#f5eee5", "#cdb9a5", "#6b3f22", "#2a1a10", "#5a4638", "#b98d66"},
        {"Algodón de azúcar", true, "#f8effc", "#ffffff", "#fcf8fe", "#e3cdee", "#a01e86", "#2c1433", "#604869", "#9fd0f8"},
        {"Niebla", true, "#dbe2e8", "#f3f6f8", "#eaeff3", "#b5c2cc", "#24567a", "#15232d", "#404e5a", "#93abbe"},
        {"Sandía y turquesa", true, "#e8f8f5", "#ffffff", "#f3fcfa", "#b8e0d8", "#bd264d", "#10302b", "#3e5c57", "#72d8ca"},
        {"Chicle y turquesa", true, "#ffe6f2", "#ffffff", "#fff6fa", "#f3bfd9", "#04696f", "#122f33", "#55535f", "#ff8fc4"},
        {"Lila y oliva", true, "#ebe5f4", "#fefdff", "#f6f2fa", "#cdc0e0", "#4c5710", "#25261a", "#57535f", "#b9a3dd"},
        {"Concreto y mostaza", true, "#dfdfdc", "#f8f8f6", "#efefec", "#bcbcb5", "#6b4a00", "#1e1e1a", "#4f4f49", "#f0b81c"},
        {"Malva y granate", true, "#e2cde8", "#fbf4fc", "#f3e7f6", "#c19fcc", "#93102f", "#38124a", "#533660", "#a654cf"},
    };
    return lista;
}

const QList<Letra> &Apariencia::letras()
{
    static const QList<Letra> instaladas = [] {
        // Nombre, letra del texto, letra de los títulos, ajuste de tamaño, si tiene grosor delgado y
        // si la letra de los títulos sirve para las cantidades.
        const QList<Letra> todas = {
            {"Segoe UI", "Segoe UI", "Segoe UI", 1, true},
            {"Arial", "Arial", "Arial", 0.99},
            {"Comic Sans", "Comic Sans MS", "Comic Sans MS", 0.98},
            {"Cambria", "Cambria", "Cambria", 1.06},
            {"Bookman", "Bookman Old Style", "Bookman Old Style", 0.95},
            {"Century Schoolbook", "Century Schoolbook", "Century Schoolbook", 0.97},
            {"Garamond", "Garamond", "Garamond", 1.16},
            {"Consolas", "Consolas", "Consolas", 1.02},
            {"Cooper Black", "Trebuchet MS", "Cooper Black", 1},
            {"Britannic", "Corbel", "Britannic Bold", 1.07, true},
            {"Ink Free", "Segoe UI", "Ink Free", 1, true},
            {"Broadway", "Century Gothic", "Broadway", 0.95},
            {"Lucida Fax", "Lucida Fax", "Lucida Fax", 0.9},
            {"Courier New", "Courier New", "Courier New", 0.97},
            {"Californian", "Californian FB", "Californian FB", 1.11},
            {"Calisto", "Calisto MT", "Calisto MT", 1.06},
            {"High Tower", "High Tower Text", "High Tower Text", 1.17},
            {"Impact", "Arial", "Impact", 0.99},
            {"Arial Black", "Segoe UI", "Arial Black", 1, true},
            {"Bauhaus", "Century Gothic", "Bauhaus 93", 0.95, false, false}, // Su coma parece un punto.
            {"Jokerman", "Trebuchet MS", "Jokerman", 1},
        };
        const QStringList familias = QFontDatabase::families();
        QList<Letra> disponibles;
        for (const Letra &l : todas)
            if (familias.contains(l.texto) && familias.contains(l.titulos)) disponibles << l;
        return disponibles.isEmpty() ? todas.mid(0, 1) : disponibles;
    }();
    return instaladas;
}

void Apariencia::usar(const Preferencias &nuevas)
{
    static const double tamanos[] = {0.9, 1, 1.15, 1.3};
    elegidas = nuevas;
    const Tema tema = buscar(temas(), elegidas.tema);
    tipo = buscar(letras(), elegidas.letra);
    elegidas.tema = tema.nombre;
    elegidas.letra = tipo.nombre;
    elegidas.tamano = qBound(0, elegidas.tamano, 3);
    elegidas.grosor = qBound(tipo.delgada ? 0 : 1, elegidas.grosor, 2);
    elegidas.esquinas = qBound(0, elegidas.esquinas, 2);
    elegidas.fondo = qBound(0, elegidas.fondo, 7);
    elegidas.tarjetas = qBound(0, elegidas.tarjetas, 2);
    elegidas.botones = qBound(0, elegidas.botones, 2);
    escala = tipo.ajuste * tamanos[elegidas.tamano];
    proporcion = qMax(1.0, anchoTexto(tipo.texto, 14 * escala, peso(600)) / anchoTexto("Segoe UI", 14, 600));
    claro = tema.claro;
    calcularColores(tema);
    emit cambiada();
}

// Las preferencias se guardan en un archivo de la persona que usa la computadora, no en MySQL.
// En Windows: AppData/Roaming/FinancionantiMex/apariencia.ini
static QSettings archivoApariencia()
{
    return QSettings(QSettings::IniFormat, QSettings::UserScope, "FinancionantiMex", "apariencia");
}

void Apariencia::cargar()
{
    const QSettings archivo = archivoApariencia();
    Preferencias p;
    p.tema = archivo.value("tema", p.tema).toString();
    p.letra = archivo.value("letra", p.letra).toString();
    p.tamano = archivo.value("tamano", p.tamano).toInt();
    p.grosor = archivo.value("grosor", p.grosor).toInt();
    p.esquinas = archivo.value("esquinas", p.esquinas).toInt();
    p.menuCompleto = archivo.value("menuCompleto", p.menuCompleto).toBool();
    // Antes solo se podía elegir entre con cinta o liso.
    p.fondo = archivo.value("fondo", archivo.value("cinta", true).toBool() ? 0 : 1).toInt();
    p.tarjetas = archivo.value("tarjetas", p.tarjetas).toInt();
    p.botones = archivo.value("botones", p.botones).toInt();
    p.animaciones = archivo.value("animaciones", p.animaciones).toBool();
    usar(p);
}

void Apariencia::guardar() const
{
    QSettings archivo = archivoApariencia();
    archivo.setValue("tema", elegidas.tema);
    archivo.setValue("letra", elegidas.letra);
    archivo.setValue("tamano", elegidas.tamano);
    archivo.setValue("grosor", elegidas.grosor);
    archivo.setValue("esquinas", elegidas.esquinas);
    archivo.setValue("menuCompleto", elegidas.menuCompleto);
    archivo.setValue("fondo", elegidas.fondo);
    archivo.setValue("tarjetas", elegidas.tarjetas);
    archivo.setValue("botones", elegidas.botones);
    archivo.setValue("animaciones", elegidas.animaciones);
}

void Apariencia::calcularColores(const Tema &t)
{
    const QMutexLocker bloqueo(&candado);
    // Tarjeta teñida con el acento: fondos y bordes de lo que está activo o seleccionado.
    auto tinte = [&t](int porcentaje) { return mezclar(t.tarjeta, t.acento, porcentaje); };
    // Tarjeta con algo del color del texto: superficies que destacan un poco.
    auto relieve = [&t](int porcentaje) { return mezclar(t.tarjeta, t.titulo, porcentaje); };
    // Acento que resalta más: se aclara en los temas oscuros y se oscurece en los claros.
    const QColor contraste = t.claro ? t.titulo : QColor(Qt::white);
    const QColor acentoClaro = mezclar(t.acento, contraste, 45);
    // Lo que se escribe encima de un color: negro si es claro y blanco si es oscuro.
    auto encima = [](const QColor &c) { return qGray(c.rgb()) > 130 ? QColor("#17100e") : QColor(Qt::white); };
    // Los documentos tienen hoja blanca: un acento casi blanco se oscurece con el color de la cinta.
    const int luz = qGray(t.acento.rgb());
    const QColor impreso = luz > 200 ? mezclar(t.acento, t.cinta, 50) : t.acento;

    colores = {
        {"fondo", t.fondo}, {"tarjeta", t.tarjeta}, {"campo", t.campo}, {"borde", t.borde},
        {"acento", t.acento}, {"titulo", t.titulo}, {"tenue", t.tenue}, {"cinta", t.cinta},
        // Superficies y líneas
        {"barra", mezclar(t.tarjeta, t.fondo, 20)}, {"tabla", mezclar(t.tarjeta, t.fondo, 40)},
        {"boton", mezclar(t.campo, t.titulo, 3)}, {"realce", relieve(3)}, {"realceFuerte", relieve(6)},
        {"linea", mezclar(t.tarjeta, t.borde, 45)}, {"lineaFuerte", mezclar(t.tarjeta, t.borde, 72)},
        // Tonos del acento
        {"acentoFondo", tinte(8)}, {"acentoSuave", tinte(14)}, {"acentoMedio", tinte(24)},
        {"acentoBorde", tinte(38)}, {"acentoApagado", tinte(62)},
        {"acentoEnlace", mezclar(t.acento, contraste, 25)}, {"acentoClaro", acentoClaro},
        {"acentoBrillo", mezclar(t.acento, contraste, 60)},
        {"acentoTenue", mezclar(t.tenue, acentoClaro, 50)},
        {"sobreAcento", encima(t.acento)},
        // Textos
        {"texto", mezclar(t.titulo, t.tenue, 15)}, {"textoSuave", mezclar(t.tenue, t.titulo, 25)},
        {"apagado", mezclar(t.tenue, t.tarjeta, 18)}, {"desactivado", mezclar(t.tenue, t.tarjeta, 45)},
        // Imagen del inicio de sesión: la ropa, aclarada si taparía sus líneas negras, y el círculo.
        {"ropa", luz < 100 ? mezclar(t.acento, Qt::white, (100 - luz) * 100 / (255 - luz)) : t.acento},
        {"circulo", t.claro ? mezclar(t.fondo, t.cinta, 45) : mezclar(Qt::white, mezclar(t.fondo, t.cinta, 40), 24)},
        // Documentos
        {"tinta", "#222222"}, {"impreso", impreso}, {"sobreImpreso", encima(impreso)},
        {"filaImpresa", mezclar(Qt::white, impreso, 10)},
        // Avisos: verde, ámbar y rojo significan lo mismo en todos los temas.
        {"exito", t.claro ? "#1d6b3a" : "#8fdcab"}, {"exitoFondo", t.claro ? "#e3f3e8" : "#15261c"},
        {"exitoBorde", t.claro ? "#9cceb0" : "#2d5a3f"}, {"exitoLleno", "#2d5a3f"},
        {"aviso", t.claro ? "#7a5200" : "#f0c97c"}, {"avisoFondo", t.claro ? "#fdf1d8" : "#2a2214"},
        {"avisoBorde", t.claro ? "#e0bf7a" : "#6a5427"},
        {"peligro", t.claro ? "#a82a1c" : "#ff9d8c"}, {"peligroFondo", t.claro ? "#fde8e4" : "#2c1614"},
        {"peligroBorde", t.claro ? "#e3a79c" : "#763a30"},
        {"peligroLleno", "#b6513c"}, {"peligroRealce", "#cf6249"}, {"sobreLleno", "#fff4ef"},
    };

    // Estilo de las tarjetas. Sin borde, la línea toma el color de la tarjeta y no se nota.
    const bool conBorde = elegidas.tarjetas == 0;
    auto linea = [&](const char *nombre) { return conBorde ? colores.value(nombre) : t.tarjeta; };
    colores.insert("tarjetaArriba", linea("borde"));
    colores.insert("tarjetaAbajo", linea("barra"));
    colores.insert("tarjetaLados", linea("linea"));
    colores.insert("tarjetaBorde", linea("lineaFuerte"));

    // Estilo de los botones: fondo, texto y borde del principal, los mismos al pasar el puntero
    // («Activo»), y fondo y borde de los demás.
    const QStringList partes = {"principalFondo", "principalTexto", "principalBorde", "principalFondoActivo",
                                "principalTextoActivo", "principalBordeActivo", "boton", "botonBorde"};
    const QStringList estilos[] = {
        {"acentoFondo", "acentoClaro", "acento", "acentoSuave", "acentoBrillo", "acentoEnlace", "boton", "borde"}, // Contorno
        {"acento", "sobreAcento", "acento", "acentoEnlace", "sobreAcento", "acentoEnlace", "realceFuerte", "lineaFuerte"}, // Rellenos
        {"acentoMedio", "acentoClaro", "acentoMedio", "acentoBorde", "titulo", "acentoBorde", "realceFuerte", "realceFuerte"}, // Suaves
    };
    for (int i = 0; i < partes.size(); ++i) colores.insert(partes[i], colores.value(estilos[elegidas.botones][i]));
}

QColor Apariencia::color(const QString &nombre) const
{
    const QMutexLocker bloqueo(&candado);
    Q_ASSERT_X(colores.contains(nombre), "Apariencia", qPrintable("Color desconocido: " + nombre));
    return colores.value(nombre);
}

// La letra elegida, con el tamaño que pide el documento y no el de la pantalla.
QFont Apariencia::fuente(double puntos, bool negrita, bool titulo) const
{
    QFont f(titulo ? tipo.titulos : tipo.texto);
    f.setPointSizeF(puntos * tipo.ajuste);
    f.setBold(negrita);
    return f;
}

// Grosor de un texto según lo elegido. En CSS, 400 es normal, 600 seminegrita y 700 negrita.
int Apariencia::peso(int original) const
{
    if (elegidas.grosor == 0) return original >= 700 ? 600 : original >= 500 ? 400 : 300;
    if (elegidas.grosor == 2) return original >= 500 ? 700 : 600;
    return original;
}

// Valor de una marca como {acento}. Si no es nuestra, devuelve un texto vacío.
QString Apariencia::valor(const QString &marca) const
{
    if (colores.contains(marca)) return color(marca).name();
    if (marca == "letra") return tipo.texto;
    if (marca == "letraTitulos") return tipo.titulos;
    if (marca == "letraCantidades") return tipo.cantidades ? tipo.titulos : tipo.texto;
    // Las flechas y la palomita son imágenes: hay una versión clara y otra oscura.
    if (marca == "flecha") return claro ? "-oscuro" : "-claro";
    if (marca == "palomita") return color("sobreAcento") == QColor(Qt::white) ? "-claro" : "-oscuro";
    // {r8} es una esquina de 8 píxeles y {p11}, la de una pastilla, que ya es redonda del todo.
    const int esquina = marca.mid(1).toInt();
    if (esquina > 0 && (marca[0] == 'r' || marca[0] == 'p')) {
        if (elegidas.esquinas == 0) return "0px";
        const double factor = marca[0] == 'p' ? qMin(1.0, escala) : elegidas.esquinas == 2 ? 1.6 : 1;
        return QString::number(qRound(esquina * factor)) + "px";
    }
    return {};
}

QString Apariencia::aplicar(const QString &texto) const
{
    static const QRegularExpression patron("\\{(\\w+)\\}|font-size: ?(\\d+)px|font-weight: ?(\\d+)");
    QString resultado;
    qsizetype desde = 0;
    for (auto i = patron.globalMatch(texto); i.hasNext();) {
        const auto m = i.next();
        resultado += texto.mid(desde, m.capturedStart() - desde);
        QString nuevo;
        if (m.hasCaptured(1)) nuevo = valor(m.captured(1));
        else if (m.hasCaptured(2)) nuevo = QString("font-size: %1px").arg(qRound(m.captured(2).toInt() * escala));
        else nuevo = QString("font-weight: %1").arg(peso(m.captured(3).toInt()));
        resultado += nuevo.isEmpty() ? m.captured() : nuevo;
        desde = m.capturedEnd();
    }
    return resultado + texto.mid(desde);
}
