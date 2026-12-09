#include "ContaPoupanca.h"

#include <cmath>
#include <iostream>

ContaPoupanca::ContaPoupanca(const std::string& numero, const std::string& titular, double saldoInicial, double taxaJuros)
    : Conta(numero, titular, saldoInicial), taxaJuros(taxaJuros) {}

void ContaPoupanca::aplicarJuros() {
    iniciarOperacao();
    if (consultarSaldo() <= 0) {
        recusar("Aplicacao de juros", consultarSaldo(), "saldo zerado ou negativo, sem rendimento");
        return;
    }
    // Arredonda para centavos, como um extrato bancario real.
    const double rendimento = std::round(consultarSaldo() * taxaJuros * 100.0) / 100.0;
    creditar(rendimento);
    registrarTransacao("Rendimento de juros: +R$ " + formatarValor(rendimento));
}

bool ContaPoupanca::sacar(double valor) {
    iniciarOperacao();
    if (!verificarValor("Saque (CP)", valor)) {
        return false;
    }
    if (valor > consultarSaldo()) {
        recusar("Saque (CP)", valor, "saldo insuficiente na poupanca");
        return false;
    }
    debitar(valor);
    registrarTransacao("Saque (CP): -R$ " + formatarValor(valor));
    return true;
}

void ContaPoupanca::exibirDados() const {
    std::cout << "[Conta Poupanca] ";
    Conta::exibirDados();
    std::cout << " | Taxa de Juros: " << formatarValor(taxaJuros * 100) << "%\n";
}
