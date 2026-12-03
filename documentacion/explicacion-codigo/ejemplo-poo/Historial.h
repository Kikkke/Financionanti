#ifndef EXPO_HISTORIAL_H
#define EXPO_HISTORIAL_H

#include "Simulacion.h"

class Historial {
private:
    int idCliente;
    Simulacion* simulaciones[10];
    int cantidad;

public:
    explicit Historial(int idCliente) {
        if (idCliente <= 0) throw invalid_argument("Cliente invalido.");
        this->idCliente = idCliente;
        this->cantidad = 0;
        for (int i = 0; i < 10; i++) simulaciones[i] = nullptr;
    }
    bool guardarSimulacion(Simulacion &simulacion) {
        if (cantidad == 10 || !simulacion.tieneResultados()) return false;
        // Incluso un registro eliminado conserva su identificador dentro de esta muestra.
        for (int i = 0; i < cantidad; i++) {
            if (simulaciones[i]->obtenerId() == simulacion.obtenerId()) return false;
        }
        simulaciones[cantidad] = &simulacion;
        cantidad++;
        return true;
    }
    const Simulacion* obtenerSimulacion(int idSimulacion) const {
        for (int i = 0; i < cantidad; i++) {
            if (simulaciones[i]->obtenerId() == idSimulacion &&
                !simulaciones[i]->estaEliminada()) return simulaciones[i];
        }
        return nullptr;
    }
    int consultarSimulaciones(const Simulacion* (&resultado)[10]) const {
        int encontradas = 0;
        for (int i = 0; i < 10; i++) resultado[i] = nullptr;
        for (int i = 0; i < cantidad; i++) {
            if (!simulaciones[i]->estaEliminada()) resultado[encontradas++] = simulaciones[i];
        }
        return encontradas;
    }
    int buscarSimulacion(const string &nombre, const Simulacion* (&resultado)[10]) const {
        int encontradas = 0;
        for (int i = 0; i < 10; i++) resultado[i] = nullptr;
        for (int i = 0; i < cantidad; i++) {
            if (!simulaciones[i]->estaEliminada() &&
                simulaciones[i]->obtenerNombre().find(nombre) != string::npos) {
                resultado[encontradas++] = simulaciones[i];
            }
        }
        return encontradas;
    }
    bool eliminarSimulacion(int idSimulacion) {
        for (int i = 0; i < cantidad; i++) {
            if (simulaciones[i]->obtenerId() == idSimulacion && !simulaciones[i]->eliminada) {
                simulaciones[i]->eliminada = true; // Acceso autorizado por friend en Simulacion.
                return true;
            }
        }
        return false;
    }
    int obtenerIdCliente() const { return idCliente; }
};

#endif
