#pragma once
#include <QSqlDatabase>
#include <QString>

// Una conexión por instancia, creada y utilizada dentro de un mismo hilo.
class ConexionBD {
public:
    ConexionBD();
    ~ConexionBD();
    ConexionBD(const ConexionBD &) = delete;
    ConexionBD &operator=(const ConexionBD &) = delete;
    bool abrir(QString &error);
    // Archivo local con los grupos [mysql] y [correo].
    static QString rutaConfiguracion();
    QSqlDatabase base() const { return conexion; }
private:
    QString nombre;
    QSqlDatabase conexion;
};
