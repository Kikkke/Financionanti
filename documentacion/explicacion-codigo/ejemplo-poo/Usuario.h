#ifndef EXPO_USUARIO_H
#define EXPO_USUARIO_H

#include <string>
#include <stdexcept>
using namespace std;

// Modelo escolar independiente. No autentica cuentas de FinancionantiMex.
enum class RolUsuario { CLIENTE, ADMINISTRADOR };
enum class Permiso { CONSULTAR_PERFIL, SIMULAR, CONSULTAR_HISTORIAL, ADMINISTRAR };

class Usuario {
protected:
    int idUsuario;
    string nombres;
    string apellidoPaterno;
    string apellidoMaterno;
    string correo;

    static bool textoValido(const string &texto, unsigned int maximo) {
        return texto.find_first_not_of(" \t\r\n") != string::npos &&
               texto.size() <= maximo;
    }

    static bool correoValido(const string &correo) {
        size_t arroba = correo.find('@');
        size_t punto = correo.rfind('.');
        return correo.size() <= 254 && arroba != string::npos && arroba > 0 &&
               correo.find('@', arroba + 1) == string::npos &&
               punto != string::npos && punto > arroba + 1 &&
               punto + 1 < correo.size() &&
               correo.find_first_of(" \t\r\n") == string::npos;
    }

public:
    Usuario(int idUsuario, string nombres, string apellidoPaterno,
            string apellidoMaterno, string correo) {
        if (idUsuario <= 0 || !textoValido(nombres, 40) ||
            !textoValido(apellidoPaterno, 40) || !textoValido(apellidoMaterno, 40) ||
            !correoValido(correo)) {
            throw invalid_argument("Datos de usuario invalidos.");
        }
        this->idUsuario = idUsuario;
        this->nombres = nombres;
        this->apellidoPaterno = apellidoPaterno;
        this->apellidoMaterno = apellidoMaterno;
        this->correo = correo;
    }

    int obtenerId() const { return idUsuario; }
    string obtenerNombreCompleto() const {
        return nombres + " " + apellidoPaterno + " " + apellidoMaterno;
    }
    string obtenerCorreo() const { return correo; }

    bool actualizarPerfil(string nombres, string paterno, string materno, string correo) {
        if (!textoValido(nombres, 40) || !textoValido(paterno, 40) ||
            !textoValido(materno, 40) || !correoValido(correo)) return false;
        if (this->nombres == nombres && apellidoPaterno == paterno &&
            apellidoMaterno == materno && this->correo == correo) return false;
        this->nombres = nombres;
        this->apellidoPaterno = paterno;
        this->apellidoMaterno = materno;
        this->correo = correo;
        return true;
    }

    virtual RolUsuario obtenerRol() const = 0;
    // El diagrama usa un conjunto. Aqui se consulta cada permiso con un booleano.
    virtual bool obtenerPermisos(Permiso permiso) const = 0;

    string obtenerResumen() const {
        string rol = obtenerRol() == RolUsuario::CLIENTE ? "Cliente" : "Administrador";
        return rol + ": " + obtenerNombreCompleto() + " / " + correo;
    }
    virtual ~Usuario() {}
};

#endif
