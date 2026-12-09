#include "ContaCorrente.h"

#include <iostream>

ContaCorrente::ContaCorrente(const std::string& numero, const std::string& titular, double saldoInicial, double limite)
    : Conta(numero, titular, saldoInicial), limiteChequeEspecial(limite) {}

bool ContaCorrente::sacar(double valor) {
    iniciarOperacao();
    if (!verificarValor("Saque (CC)", valor)) {
        return false;
    }
    if (valor > consultarSaldo() + limiteChequeEspecial) {
        recusar("Saque (CC)", valor, "saldo e limite de cheque especial insuficientes");
        return false;
    }
    debitar(valor);
    registrarTransacao("Saque (CC): -R$ " + formatarValor(valor));
    return true;
}

void ContaCorrente::exibirDados() const {
    std::cout << "[Conta Corrente] ";
    Conta::exibirDados();
    std::cout << " | Limite Cheque Especial: R$ " << formatarValor(limiteChequeEspecial) << "\n";
}
