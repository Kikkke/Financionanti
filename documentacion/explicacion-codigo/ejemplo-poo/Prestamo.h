#ifndef EXPO_PRESTAMO_H
#define EXPO_PRESTAMO_H

#include <cmath>
#include <stdexcept>
using namespace std;

class CalculadoraPrestamos;

class Prestamo {
private:
    double monto;
    double tasaAnual;
    int plazoMeses;

public:
    Prestamo(double monto, double tasaAnual, int plazoMeses) {
        this->monto = monto;
        this->tasaAnual = tasaAnual;
        this->plazoMeses = plazoMeses;
        if (!validarDatos()) throw invalid_argument("Condiciones de prestamo invalidas.");
        this->monto = round(monto * 100.0) / 100.0;
    }

    bool validarDatos() const {
        return isfinite(monto) && monto >= 1 && monto <= 10000000 &&
               isfinite(tasaAnual) && tasaAnual >= 0 && tasaAnual <= 200 &&
               plazoMeses >= 1 && plazoMeses <= 480;
    }
    double obtenerMonto() const { return monto; }
    double obtenerTasaAnual() const { return tasaAnual; }
    int obtenerPlazoMeses() const { return plazoMeses; }
    double obtenerTasaMensual() const { return tasaAnual / 100.0 / 12.0; }

    // Permiso explicito de acceso: no crea herencia.
    friend class CalculadoraPrestamos;
};

#endif
