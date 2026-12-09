#include "Conta.h"

#include <cmath>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace {

std::string agora() {
    const std::time_t t = std::time(nullptr);
    std::ostringstream oss;
    oss << std::put_time(std::localtime(&t), "%d/%m/%Y %H:%M:%S");
    return oss.str();
}

}

Conta::Conta(const std::string& numero, const std::string& titular, double saldoInicial)
    : numero(numero), titular(titular), saldo(saldoInicial) {
    registrarTransacao("Conta criada com saldo inicial de R$ " + formatarValor(saldoInicial));
}

void Conta::creditar(double valor) {
    saldo += valor;
}

void Conta::debitar(double valor) {
    saldo -= valor;
}

void Conta::registrarTransacao(const std::string& descricao) {
    historico.push_back("[" + agora() + "] " + descricao);
}

void Conta::iniciarOperacao() {
    motivoRecusa.clear();
}

void Conta::recusar(const std::string& operacao, double valor, const std::string& motivo) {
    registrarTransacao(operacao + " RECUSADO (R$ " + formatarValor(valor) + "): " + motivo);
    motivoRecusa = motivo;
}

bool Conta::verificarValor(const std::string& operacao, double valor) {
    if (valor <= 0) {
        recusar(operacao, valor, "valor deve ser positivo");
        return false;
    }
    return true;
}

const std::string& Conta::ultimoErro() const {
    return motivoRecusa;
}

std::string Conta::formatarValor(double valor) {
    const long long centavos = std::llround(std::fabs(valor) * 100.0);
    const bool negativo = valor < 0 && centavos != 0;
    const std::string digitos = std::to_string(centavos / 100);

    // Agrupa os milhares com ponto: 1234567 -> 1.234.567
    std::string inteira;
    for (std::size_t i = 0; i < digitos.size(); ++i) {
        if (i > 0 && (digitos.size() - i) % 3 == 0) {
            inteira += '.';
        }
        inteira += digitos[i];
    }

    std::ostringstream oss;
    oss << (negativo ? "-" : "") << inteira << ','
        << std::setw(2) << std::setfill('0') << centavos % 100;
    return oss.str();
}

const std::string& Conta::getNumero() const {
    return numero;
}

double Conta::consultarSaldo() const {
    return saldo;
}

void Conta::registrarConsultaSaldo() {
    registrarTransacao("Consulta de saldo: R$ " + formatarValor(consultarSaldo()));
}

void Conta::exibirHistorico() const {
    std::cout << "\n--- Historico da Conta " << numero << " ---\n";
    for (const auto& item : historico) {
        std::cout << "- " << item << "\n";
    }
}

void Conta::depositar(double valor) {
    iniciarOperacao();
    if (!verificarValor("Deposito", valor)) {
        return;
    }
    creditar(valor);
    registrarTransacao("Deposito: +R$ " + formatarValor(valor));
}

void Conta::exibirDados() const {
    std::cout << "Numero: " << numero
              << " | Titular: " << titular
              << " | Saldo: R$ " << formatarValor(saldo);
}
