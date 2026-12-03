#ifndef EXPO_CLIENTE_H
#define EXPO_CLIENTE_H

#include "Usuario.h"
#include "Historial.h"

class Administrador;

class Cliente : public Usuario {
private:
    bool habilitado;
    string motivoDeshabilitacion;
    Historial historial;

public:
    Cliente(int idUsuario, string nombres, string paterno, string materno, string correo)
        : Usuario(idUsuario, nombres, paterno, materno, correo), historial(idUsuario) {
        this->habilitado = true;
        this->motivoDeshabilitacion = "";
    }
    RolUsuario obtenerRol() const override { return RolUsuario::CLIENTE; }
    bool obtenerPermisos(Permiso permiso) const override {
        if (permiso == Permiso::CONSULTAR_PERFIL) return true;
        return habilitado && (permiso == Permiso::SIMULAR || permiso == Permiso::CONSULTAR_HISTORIAL);
    }
    Simulacion crearSimulacion(int id, string nombre, double monto, double tasa, int plazo) const {
        if (!obtenerPermisos(Permiso::SIMULAR)) throw logic_error("Cliente deshabilitado.");
        Prestamo condiciones(monto, tasa, plazo);
        Simulacion simulacion(id, nombre, condiciones);
        CalculadoraPrestamos calculadora;
        simulacion.calcular(calculadora);
        return simulacion;
    }
    bool guardarSimulacion(Simulacion &simulacion) {
        return habilitado && historial.guardarSimulacion(simulacion);
    }
    const Historial &obtenerHistorial() const {
        if (!obtenerPermisos(Permiso::CONSULTAR_HISTORIAL)) throw logic_error("Cliente deshabilitado.");
        return historial;
    }
    bool estaHabilitado() const { return habilitado; }
    string obtenerMotivoDeshabilitacion() const { return motivoDeshabilitacion; }

    friend class Administrador;
};

#endif
