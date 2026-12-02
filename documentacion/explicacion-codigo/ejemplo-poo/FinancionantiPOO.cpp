#include "FinancionantiPOO.h"
#include <iostream>
#include <iomanip>
#include <sstream>
using namespace std;

int main() {
    string nombreCliente, nombrePlan, entrada;
    double monto, tasaAnual;
    int meses;

    cout << "FINANCIONANTIMEX - MODELO DE CONSOLA PARA POO" << endl;
    cout << "Nombre del cliente: ";
    if (!getline(cin, nombreCliente)) return 1;
    cout << "Nombre de la simulacion: ";
    if (!getline(cin, nombrePlan)) return 1;

    cout << "Monto en MXN (1 a 10000000, con punto decimal): ";
    if (!getline(cin, entrada)) return 1;
    istringstream lecturaMonto(entrada);
    if (!(lecturaMonto >> monto) || !(lecturaMonto >> ws).eof()) {
        cout << "Monto invalido. Escribe solamente el numero." << endl;
        return 1;
    }

    cout << "Plazo en meses enteros (1 a 480): ";
    if (!getline(cin, entrada)) return 1;
    istringstream lecturaMeses(entrada);
    if (!(lecturaMeses >> meses) || !(lecturaMeses >> ws).eof()) {
        cout << "Plazo invalido. Escribe un numero entero." << endl;
        return 1;
    }

    cout << "Tasa nominal anual de la segunda opcion (0 a 200): ";
    if (!getline(cin, entrada)) return 1;
    istringstream lecturaTasa(entrada);
    if (!(lecturaTasa >> tasaAnual) || !(lecturaTasa >> ws).eof()) {
        cout << "Tasa invalida. Escribe solamente el numero." << endl;
        return 1;
    }

    try {
        Cliente cliente(nombreCliente);
        PrestamoSinIntereses sinIntereses(nombrePlan, monto, meses);
        PrestamoTasaFija tasaFija(nombrePlan, monto, meses, tasaAnual);
        ComparadorPrestamos comparador;

        // Apuntadores a la base: no copian ni cortan los objetos hijos.
        Prestamo* opciones[2] = {&sinIntereses, &tasaFija};

        cout << fixed << setprecision(2);
        for (int i = 0; i < 2; i++) {
            Prestamo* prestamo = opciones[i];
            cout << "\n--- OPCION " << i + 1 << " ---" << endl;
            cout << comparador.identificar(cliente, *prestamo) << endl;
            cout << "Tipo: " << prestamo->obtenerTipo() << endl;
            cout << "Monto: $" << prestamo->obtenerMonto() << " MXN" << endl;
            cout << "Meses: " << prestamo->obtenerMeses() << endl;
            cout << "Mensualidad teorica: $"
                 << prestamo->calcularMensualidad() << " MXN" << endl;
            cout << "Intereses teoricos: $"
                 << prestamo->calcularIntereses() << " MXN" << endl;
            cout << "Total teorico: $"
                 << prestamo->calcularTotal() << " MXN" << endl;
        }

        cout << "\nResultado por total: "
             << comparador.menorTotal(*opciones[0], *opciones[1]) << endl;
        cout << "La opcion sin intereses es una referencia educativa, no una oferta."
             << endl;
        cout << "El programa Qt conserva su motor de cuotas y redondeos original."
             << endl;
    } catch (const invalid_argument &error) {
        cout << "Datos invalidos: " << error.what() << endl;
        return 1;
    }

    return 0;
}
