#ifndef FINANCIONANTI_POO_H
#define FINANCIONANTI_POO_H

#include <string>
#include <cmath>
#include <stdexcept>
using namespace std;

// Modelo de consola para la exposicion. No forma parte de la aplicacion Qt.
class ComparadorPrestamos;

class Cliente {
private:
    string nombre;

public:
    Cliente(string nombre) {
        if (nombre.find_first_not_of(" \t\r\n") == string::npos ||
            nombre.size() > 40) {
            throw invalid_argument("Cliente: escribe un nombre de 1 a 40 bytes.");
        }
        this->nombre = nombre;
    }

    friend class ComparadorPrestamos;
};

// Clase abstracta: describe lo que todo prestamo debe poder calcular.
class Prestamo {
private:
    string nombre;

protected:
    double monto;
    int meses;

public:
    Prestamo(string nombre, double monto, int meses) {
        if (nombre.find_first_not_of(" \t\r\n") == string::npos ||
            nombre.size() > 50) {
            throw invalid_argument("Simulacion: escribe un nombre de 1 a 50 bytes.");
        }
        if (!isfinite(monto) || monto < 1 || monto > 10000000) {
            throw invalid_argument("Monto: de 1 a 10000000 MXN.");
        }
        if (meses < 1 || meses > 480) {
            throw invalid_argument("Plazo: de 1 a 480 meses enteros.");
        }
        this->nombre = nombre;
        this->monto = monto;
        this->meses = meses;
    }

    virtual double calcularMensualidad() const = 0;
    virtual string obtenerTipo() const = 0;

    double obtenerMonto() const {
        return monto;
    }

    int obtenerMeses() const {
        return meses;
    }

    // Totales teoricos: no aplica el redondeo de cada cuota del programa Qt.
    double calcularTotal() const {
        return calcularMensualidad() * meses;
    }

    double calcularIntereses() const {
        return calcularTotal() - monto;
    }

    virtual ~Prestamo() {}

    friend class ComparadorPrestamos;
};

class PrestamoSinIntereses : public Prestamo {
public:
    PrestamoSinIntereses(string nombre, double monto, int meses)
        : Prestamo(nombre, monto, meses) {}

    double calcularMensualidad() const override {
        return monto / meses;
    }

    string obtenerTipo() const override {
        return "Sin intereses";
    }
};

class PrestamoTasaFija : public Prestamo {
private:
    double tasaAnual;

public:
    PrestamoTasaFija(string nombre, double monto, int meses, double tasaAnual)
        : Prestamo(nombre, monto, meses) {
        if (!isfinite(tasaAnual) || tasaAnual < 0 || tasaAnual > 200) {
            throw invalid_argument("Tasa anual: de 0 a 200 por ciento.");
        }
        this->tasaAnual = tasaAnual;
    }

    double calcularMensualidad() const override {
        if (tasaAnual == 0) {
            return monto / meses;
        }
        double tasaMensual = tasaAnual / 100.0 / 12.0;
        return monto * tasaMensual /
            (-expm1(-meses * log1p(tasaMensual)));
    }

    string obtenerTipo() const override {
        return "Tasa nominal anual fija";
    }
};

// Tres clases participan: Cliente, Prestamo y ComparadorPrestamos.
// Solo se conceden los accesos necesarios; no se declara amistad mutua.
class ComparadorPrestamos {
public:
    string identificar(const Cliente &cliente, const Prestamo &prestamo) const {
        // Ambos nombres son privados. Estas lecturas requieren friend.
        return cliente.nombre + " / " + prestamo.nombre;
    }

    string menorTotal(const Prestamo &a, const Prestamo &b) const {
        if (a.monto != b.monto) {
            return "Los montos son distintos; no se declara una opcion ganadora.";
        }
        long long totalA = llround(a.calcularTotal() * 100);
        long long totalB = llround(b.calcularTotal() * 100);
        if (totalA == totalB) {
            return "Empate en el total redondeado a centavos.";
        }
        if (totalA < totalB) {
            return a.nombre + " (" + a.obtenerTipo() + ")";
        }
        return b.nombre + " (" + b.obtenerTipo() + ")";
    }
};

#endif
