#ifndef EXPO_CALCULADORA_PRESTAMOS_H
#define EXPO_CALCULADORA_PRESTAMOS_H

#include "Prestamo.h"
#include "Cuota.h"
using namespace std;

class CalculadoraPrestamos {
private:
    static double centavos(double valor) { return round(valor * 100.0) / 100.0; }

public:
    double calcularMensualidad(const Prestamo &prestamo) const {
        // Lectura de atributos privados autorizada por friend en Prestamo.
        if (prestamo.tasaAnual == 0) return prestamo.monto / prestamo.plazoMeses;
        double tasa = prestamo.tasaAnual / 100.0 / 12.0;
        return prestamo.monto * tasa /
               (-expm1(-prestamo.plazoMeses * log1p(tasa)));
    }

    // Referencia a un arreglo de exactamente 480 elementos: no pierde su capacidad.
    int generarAmortizacion(const Prestamo &prestamo, Cuota (&cuotas)[480]) const {
        double saldo = prestamo.monto;
        double mensualidad = centavos(calcularMensualidad(prestamo));
        for (int i = 0; i < prestamo.plazoMeses; i++) {
            double interes = centavos(saldo * prestamo.obtenerTasaMensual());
            double capital = centavos(mensualidad - interes);
            if (capital < 0) capital = 0;
            if (capital > saldo || i == prestamo.plazoMeses - 1) capital = saldo;
            // Escritura de atributos privados autorizada por friend en Cuota.
            cuotas[i].numero = i + 1;
            cuotas[i].saldoInicial = saldo;
            cuotas[i].intereses = interes;
            cuotas[i].abonoCapital = capital;
            cuotas[i].pago = centavos(capital + interes);
            saldo = centavos(saldo - capital);
            cuotas[i].saldoFinal = saldo;
        }
        // Si se reutiliza el arreglo con un plazo menor, limpia las casillas sobrantes.
        for (int i = prestamo.plazoMeses; i < 480; i++) cuotas[i] = Cuota();
        return prestamo.plazoMeses;
    }

    double calcularIntereses(const Cuota (&cuotas)[480], int cantidad) const {
        if (cantidad < 0 || cantidad > 480) throw out_of_range("Cantidad de cuotas invalida.");
        double suma = 0;
        for (int i = 0; i < cantidad; i++) suma += cuotas[i].intereses;
        return centavos(suma);
    }
    double calcularTotal(const Cuota (&cuotas)[480], int cantidad) const {
        if (cantidad < 0 || cantidad > 480) throw out_of_range("Cantidad de cuotas invalida.");
        double suma = 0;
        for (int i = 0; i < cantidad; i++) suma += cuotas[i].pago;
        return centavos(suma);
    }
};

#endif
