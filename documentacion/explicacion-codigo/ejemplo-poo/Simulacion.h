#ifndef EXPO_SIMULACION_H
#define EXPO_SIMULACION_H

#include <string>
#include "CalculadoraPrestamos.h"
using namespace std;

class Historial;

class Simulacion {
private:
    int idSimulacion;
    string nombre;
    Prestamo prestamo;
    bool calculada;
    bool eliminada;
    double pagoMensualRegular;
    double interesesTotales;
    double totalPagar;
    Cuota cuotas[480];
    int cantidadCuotas;
    string moneda;
    string frecuencia;

    static bool nombreValido(const string &nombre) {
        return nombre.find_first_not_of(" \t\r\n") != string::npos && nombre.size() <= 50;
    }
    void exigirResultados() const {
        if (!tieneResultados()) throw logic_error("La simulacion no tiene resultados disponibles.");
    }

public:
    Simulacion(int idSimulacion, string nombre, const Prestamo &prestamo)
        : prestamo(prestamo) {
        if (idSimulacion <= 0 || !nombreValido(nombre)) {
            throw invalid_argument("Identificador o nombre de simulacion invalido.");
        }
        this->idSimulacion = idSimulacion;
        this->nombre = nombre;
        this->calculada = false;
        this->eliminada = false;
        this->pagoMensualRegular = 0;
        this->interesesTotales = 0;
        this->totalPagar = 0;
        this->cantidadCuotas = 0;
        this->moneda = "MXN";
        this->frecuencia = "MENSUAL";
    }
    bool calcular(const CalculadoraPrestamos &calculadora) {
        if (eliminada) return false;
        cantidadCuotas = calculadora.generarAmortizacion(prestamo, cuotas);
        pagoMensualRegular = round(calculadora.calcularMensualidad(prestamo) * 100) / 100;
        interesesTotales = calculadora.calcularIntereses(cuotas, cantidadCuotas);
        totalPagar = calculadora.calcularTotal(cuotas, cantidadCuotas);
        calculada = true;
        return true;
    }
    bool actualizarYRecalcular(string nombre, const Prestamo &condiciones,
                               const CalculadoraPrestamos &calculadora) {
        if (eliminada || !nombreValido(nombre)) return false;
        if (this->nombre == nombre && prestamo.obtenerMonto() == condiciones.obtenerMonto() &&
            prestamo.obtenerTasaAnual() == condiciones.obtenerTasaAnual() &&
            prestamo.obtenerPlazoMeses() == condiciones.obtenerPlazoMeses()) return false;
        this->nombre = nombre;
        this->prestamo = condiciones;
        return calcular(calculadora);
    }
    int obtenerId() const { return idSimulacion; }
    string obtenerNombre() const { return nombre; }
    bool tieneResultados() const { return calculada && !eliminada; }
    bool estaEliminada() const { return eliminada; }
    const Prestamo &obtenerPrestamo() const { return prestamo; }
    double obtenerPagoMensualRegular() const { exigirResultados(); return pagoMensualRegular; }
    double obtenerInteresesTotales() const { exigirResultados(); return interesesTotales; }
    double obtenerTotalPagar() const { exigirResultados(); return totalPagar; }
    int obtenerCantidadCuotas() const { exigirResultados(); return cantidadCuotas; }
    const Cuota &obtenerCuota(int indice) const {
        exigirResultados();
        if (indice < 0 || indice >= cantidadCuotas) throw out_of_range("Indice de cuota invalido.");
        return cuotas[indice];
    }
    string obtenerMoneda() const { return moneda; }
    string obtenerFrecuencia() const { return frecuencia; }

    friend class Historial;
};

#endif
