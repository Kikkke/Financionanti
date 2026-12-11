#pragma once
#include <QColor>
#include <QFont>
#include <QHash>
#include <QList>
#include <QMutex>
#include <QObject>
#include <QString>

// Los ocho colores que definen un tema. Los demás tonos se obtienen mezclándolos.
struct Tema {
    QString nombre;
    bool claro = false;
    QColor fondo, tarjeta, campo, borde, acento, titulo, tenue, cinta;
};

// Una letra: la del texto, la de los títulos y un ajuste para que todas se vean de tamaño parecido.
struct Letra {
    QString nombre, texto, titulos;
    double ajuste = 1;
    bool delgada = false;   // ¿Tiene también grosor delgado?
    bool cantidades = true; // ¿La letra de los títulos sirve para las cantidades?
};

// Lo que se puede elegir en «Apariencia». Los valores iniciales son el diseño original.
struct Preferencias {
    QString tema = "Cobre";
    QString letra = "Segoe UI";
    int tamano = 1;   // 0 chica, 1 normal, 2 grande, 3 muy grande
    int grosor = 1;   // 0 delgada, 1 normal, 2 gruesa
    int esquinas = 1; // 0 rectas, 1 suaves, 2 redondas
    int fondo = 0;    // 0 cinta, 1 liso, 2 degradado, 3 ondas, 4 puntos, 5 cuadrícula, 6 círculos, 7 luces
    int tarjetas = 0; // 0 con borde, 1 con sombra, 2 planas
    int botones = 0;  // 0 contorno, 1 rellenos, 2 suaves
    bool menuCompleto = true;
    bool animaciones = true;

    bool operator==(const Preferencias &otra) const;
};

// Aspecto de la aplicación: es el único lugar donde se definen los colores y las letras.
// Los estilos y los textos los piden por su nombre entre llaves, por ejemplo {acento}.
class Apariencia : public QObject
{
    Q_OBJECT
public:
    Apariencia(); // Empieza con el diseño original.
    static Apariencia &actual(); // La que usa toda la aplicación.

    static const QList<Tema> &temas();
    static const QList<Letra> &letras(); // Solo las instaladas en esta computadora.

    const Preferencias &preferencias() const { return elegidas; }
    void usar(const Preferencias &nuevas);
    void cargar();        // Lee lo guardado en esta computadora.
    void guardar() const;

    QColor color(const QString &nombre) const;
    bool temaClaro() const { return claro; }
    QString letra() const { return tipo.texto; }
    QFont fuente(double puntos, bool negrita = false, bool titulo = false) const; // Para el PDF.
    // Convierte un ancho o alto del diseño original al que necesita la letra elegida. Nunca lo reduce.
    int medida(int pixeles) const { return qRound(pixeles * proporcion); }
    QString aplicar(const QString &texto) const; // Pone los colores, la letra, el tamaño y el grosor.
signals:
    void cambiada();
private:
    void calcularColores(const Tema &tema);
    QString valor(const QString &marca) const;
    int peso(int original) const;

    Preferencias elegidas;
    QHash<QString, QColor> colores;
    mutable QMutex candado; // El correo y el PDF se preparan en otro hilo y también leen los colores.
    Letra tipo;
    bool claro = false;
    double escala = 1;     // Tamaño de los textos.
    double proporcion = 1; // Cuánto más anchos son los textos que en el diseño original.
};

// Color para lo que se dibuja con QPainter. El alfa va de 0 (transparente) a 255.
inline QColor colorTema(const QString &nombre, int alfa = 255)
{
    QColor c = Apariencia::actual().color(nombre);
    c.setAlpha(alfa);
    return c;
}

inline int medida(int pixeles) { return Apariencia::actual().medida(pixeles); }

// Hace algo ahora y lo repite cada vez que cambie la apariencia, mientras exista el dueño.
// Sirve para los iconos y textos que se preparan una sola vez.
template <typename Accion>
void alCambiarApariencia(QObject *dueno, Accion accion)
{
    accion();
    QObject::connect(&Apariencia::actual(), &Apariencia::cambiada, dueno, accion);
}
