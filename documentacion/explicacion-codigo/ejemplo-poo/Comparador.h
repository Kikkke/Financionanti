#ifndef EXPO_COMPARADOR_H
#define EXPO_COMPARADOR_H

#include "Historial.h"

class Comparador {
private:
    const Historial &historial;
    const Simulacion* opcionA;
    const Simulacion* opcionB;

    void exigirOpciones() const {
        if (!puedeComparar()) throw logic_error("Selecciona dos simulaciones distintas y calculadas.");
    }
    string elegirMenor(double a, double b) const {
        if (llround(a * 100) == llround(b * 100)) return "Empate";
        return a < b ? opcionA->obtenerNombre() : opcionB->obtenerNombre();
    }

public:
    explicit Comparador(const Historial &historial) : historial(historial) {
        this->opcionA = nullptr;
        this->opcionB = nullptr;
    }
    bool seleccionarOpciones(int idA, int idB) {
        opcionA = historial.obtenerSimulacion(idA);
        opcionB = historial.obtenerSimulacion(idB);
        return puedeComparar();
    }
    bool esMismaSimulacion() const { return opcionA && opcionB && opcionA == opcionB; }
    bool puedeComparar() const {
        return opcionA && opcionB && !esMismaSimulacion() &&
               opcionA->tieneResultados() && opcionB->tieneResultados();
    }
    bool tienenMismoMonto() const {
        exigirOpciones();
        return opcionA->obtenerPrestamo().obtenerMonto() == opcionB->obtenerPrestamo().obtenerMonto();
    }
    string obtenerMenorMensualidad() const {
        exigirOpciones();
        return elegirMenor(opcionA->obtenerPagoMensualRegular(), opcionB->obtenerPagoMensualRegular());
    }
    string obtenerMenorTotal() const {
        exigirOpciones();
        return elegirMenor(opcionA->obtenerTotalPagar(), opcionB->obtenerTotalPagar());
    }
    string obtenerMenorPlazo() const {
        exigirOpciones();
        return elegirMenor(opcionA->obtenerPrestamo().obtenerPlazoMeses(),
                           opcionB->obtenerPrestamo().obtenerPlazoMeses());
    }
    double obtenerDiferenciaMensualidad() const {
        exigirOpciones();
        return round(abs(opcionA->obtenerPagoMensualRegular() -
                         opcionB->obtenerPagoMensualRegular()) * 100) / 100;
    }
    double obtenerDiferenciaTotal() const {
        exigirOpciones();
        return round(abs(opcionA->obtenerTotalPagar() - opcionB->obtenerTotalPagar()) * 100) / 100;
    }
    int obtenerDiferenciaPlazo() const {
        exigirOpciones();
        return abs(opcionA->obtenerPrestamo().obtenerPlazoMeses() -
                   opcionB->obtenerPrestamo().obtenerPlazoMeses());
    }
};

#endif
