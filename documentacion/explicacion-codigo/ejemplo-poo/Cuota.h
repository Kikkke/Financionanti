#ifndef EXPO_CUOTA_H
#define EXPO_CUOTA_H

class CalculadoraPrestamos;

class Cuota {
private:
    int numero;
    double saldoInicial;
    double pago;
    double intereses;
    double abonoCapital;
    double saldoFinal;

public:
    // Una casilla sin generar tiene numero cero. No es una cuota de pago real.
    Cuota() {
        this->numero = 0;
        this->saldoInicial = 0;
        this->pago = 0;
        this->intereses = 0;
        this->abonoCapital = 0;
        this->saldoFinal = 0;
    }
    int obtenerNumero() const { return numero; }
    double obtenerSaldoInicial() const { return saldoInicial; }
    double obtenerPago() const { return pago; }
    double obtenerIntereses() const { return intereses; }
    double obtenerAbonoCapital() const { return abonoCapital; }
    double obtenerSaldoFinal() const { return saldoFinal; }

    friend class CalculadoraPrestamos;
};

#endif
