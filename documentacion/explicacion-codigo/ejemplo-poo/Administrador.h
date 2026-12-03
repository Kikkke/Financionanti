#ifndef EXPO_ADMINISTRADOR_H
#define EXPO_ADMINISTRADOR_H

#include "Cliente.h"

class Administrador : public Usuario {
private:
    // Dato ficticio en memoria para estudiar encapsulamiento; no es cifrado.
    string folioProtegido;

public:
    Administrador(int idUsuario, string nombres, string paterno, string materno,
                  string correo, string folio)
        : Usuario(idUsuario, nombres, paterno, materno, correo) {
        if (!textoValido(folio, 40)) throw invalid_argument("Folio de muestra invalido.");
        this->folioProtegido = folio;
    }
    RolUsuario obtenerRol() const override { return RolUsuario::ADMINISTRADOR; }
    bool obtenerPermisos(Permiso permiso) const override {
        return permiso == Permiso::CONSULTAR_PERFIL || permiso == Permiso::ADMINISTRAR;
    }
    bool validarFolio(const string &folioIngresado) const {
        return folioProtegido == folioIngresado;
    }
    bool deshabilitarCliente(Cliente &cliente, const string &motivo) const {
        if (!cliente.habilitado || !textoValido(motivo, 200)) return false;
        cliente.motivoDeshabilitacion = motivo;
        cliente.habilitado = false;
        return true;
    }
    bool editarSimulacion(Simulacion &simulacion, string nombre,
                         const Prestamo &condiciones, const string &motivo) const {
        if (!textoValido(motivo, 200)) return false;
        CalculadoraPrestamos calculadora;
        return simulacion.actualizarYRecalcular(nombre, condiciones, calculadora);
    }
    bool eliminarSimulacion(Historial &historial, int id, const string &motivo) const {
        if (!textoValido(motivo, 200)) return false;
        return historial.eliminarSimulacion(id);
    }
};

#endif
