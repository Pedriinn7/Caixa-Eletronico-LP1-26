#include <cmath>
#include <cstddef>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "ContaCorrente.h"
#include "ContaPoupanca.h"

using Contas = std::vector<std::unique_ptr<Conta>>;

namespace {

// Lancada quando a entrada padrao termina (fim de arquivo ou Ctrl+D).
struct EntradaEncerrada {};

std::string aparar(const std::string& s) {
    const auto ini = s.find_first_not_of(" \t\r\n");
    if (ini == std::string::npos) {
        return "";
    }
    const auto fim = s.find_last_not_of(" \t\r\n");
    return s.substr(ini, fim - ini + 1);
}

std::string lerLinha(const std::string& prompt) {
    std::cout << prompt;
    std::string linha;
    if (!std::getline(std::cin, linha)) {
        throw EntradaEncerrada{};
    }
    return aparar(linha);
}

// Verdadeiro para "1.500" ou "1.234.568": primeiro grupo de 1 a 3 digitos
// e demais grupos com exatamente 3 digitos (separador de milhar).
bool pareceSeparadorDeMilhar(const std::string& s) {
    if (s.find_first_not_of("0123456789.") != std::string::npos) {
        return false;
    }
    std::vector<std::string> grupos(1);
    for (char c : s) {
        if (c == '.') {
            grupos.emplace_back();
        } else {
            grupos.back() += c;
        }
    }
    if (grupos.size() < 2 || grupos[0].empty() || grupos[0].size() > 3) {
        return false;
    }
    for (std::size_t i = 1; i < grupos.size(); ++i) {
        if (grupos[i].size() != 3) {
            return false;
        }
    }
    return true;
}

// Aceita "1500", "1500,00", "1.500,00", "1.500", "0.05" e "1.234.568".
// Com virgula, a virgula e a casa decimal e os pontos sao milhar.
// Sem virgula, "X.YYY" e "X.YYY.ZZZ" sao milhar; qualquer outro ponto e decimal.
std::optional<double> converterReal(std::string s) {
    if (s.empty() || s.find_first_not_of("0123456789.,-") != std::string::npos) {
        return std::nullopt;
    }
    if (const auto virgula = s.find(','); virgula != std::string::npos) {
        std::string semMilhar;
        for (std::size_t i = 0; i < virgula; ++i) {
            if (s[i] != '.') {
                semMilhar += s[i];
            }
        }
        s = semMilhar + "." + s.substr(virgula + 1);
    } else if (pareceSeparadorDeMilhar(s)) {
        std::string semMilhar;
        for (char c : s) {
            if (c != '.') {
                semMilhar += c;
            }
        }
        s = semMilhar;
    }
    try {
        std::size_t pos = 0;
        const double valor = std::stod(s, &pos);
        if (pos != s.size() || !std::isfinite(valor)) {
            return std::nullopt;
        }
        return valor;
    } catch (...) {
        return std::nullopt;
    }
}

std::optional<int> converterInteiro(const std::string& s) {
    try {
        std::size_t pos = 0;
        const int valor = std::stoi(s, &pos);
        if (pos != s.size()) {
            return std::nullopt;
        }
        return valor;
    } catch (...) {
        return std::nullopt;
    }
}

double lerNumero(const std::string& prompt, bool aceitaZero) {
    while (true) {
        const auto valor = converterReal(lerLinha(prompt));
        if (valor && (aceitaZero ? *valor >= 0 : *valor > 0)) {
            return *valor;
        }
        std::cout << "Valor invalido.\n";
    }
}

// Taxa de juros e fracao: 0,05 representa 5%.
double lerTaxa() {
    while (true) {
        const double taxa = lerNumero("Taxa de juros (ex: 0,05 para 5%): ", true);
        if (taxa <= 1.0) {
            return taxa;
        }
        std::cout << "Taxa deve estar entre 0 e 1 (ex: 0,05 para 5%).\n";
    }
}

Conta* buscarConta(const Contas& contas, const std::string& numero) {
    for (const auto& conta : contas) {
        if (conta->getNumero() == numero) {
            return conta.get();
        }
    }
    return nullptr;
}

Conta* selecionarConta(const Contas& contas) {
    Conta* conta = buscarConta(contas, lerLinha("Informe o numero da conta: "));
    if (!conta) {
        std::cout << "Conta nao encontrada!\n";
    }
    return conta;
}

void exibirMenu() {
    std::cout << "\n=== CAIXA ELETRONICO ===\n"
              << "1. Cadastrar Conta Corrente\n"
              << "2. Cadastrar Conta Poupanca\n"
              << "3. Depositar\n"
              << "4. Sacar\n"
              << "5. Consultar Saldo\n"
              << "6. Aplicar Juros (Poupanca)\n"
              << "7. Exibir Historico de Transacoes\n"
              << "8. Exibir Dados da Conta\n"
              << "0. Sair\n";
}

// Mostra o resultado de uma operacao: sucesso ou o motivo guardado pela conta.
void mostrarResultado(const Conta& conta, bool sucesso, const std::string& mensagemSucesso) {
    if (sucesso) {
        std::cout << mensagemSucesso << "\n";
    } else {
        std::cout << "Operacao nao realizada: " << conta.ultimoErro() << ".\n";
    }
}

void cadastrar(Contas& contas, bool corrente) {
    const std::string numero = lerLinha("Numero da conta: ");
    if (numero.empty()) {
        std::cout << "Numero invalido.\n";
        return;
    }
    if (buscarConta(contas, numero)) {
        std::cout << "Ja existe uma conta com esse numero.\n";
        return;
    }
    const std::string titular = lerLinha("Titular: ");
    if (titular.empty()) {
        std::cout << "Titular invalido.\n";
        return;
    }
    const double saldoInicial = lerNumero("Saldo inicial: R$ ", true);

    if (corrente) {
        const double limite = lerNumero("Limite cheque especial: R$ ", true);
        contas.push_back(std::make_unique<ContaCorrente>(numero, titular, saldoInicial, limite));
    } else {
        const double taxa = lerTaxa();
        contas.push_back(std::make_unique<ContaPoupanca>(numero, titular, saldoInicial, taxa));
    }
    std::cout << "Conta cadastrada com sucesso!\n";
}

void opDepositar(const Contas& contas) {
    if (Conta* conta = selecionarConta(contas)) {
        conta->depositar(lerNumero("Valor do deposito: R$ ", false));
        mostrarResultado(*conta, conta->ultimoErro().empty(), "Deposito realizado com sucesso!");
    }
}

void opSacar(const Contas& contas) {
    if (Conta* conta = selecionarConta(contas)) {
        const bool sucesso = conta->sacar(lerNumero("Valor do saque: R$ ", false));
        mostrarResultado(*conta, sucesso,
                         "Saque realizado com sucesso!\nSaldo atual: R$ " +
                             Conta::formatarValor(conta->consultarSaldo()));
    }
}

void opConsultarSaldo(const Contas& contas) {
    if (Conta* conta = selecionarConta(contas)) {
        conta->registrarConsultaSaldo();
        std::cout << "Saldo atual: R$ " << Conta::formatarValor(conta->consultarSaldo()) << "\n";
    }
}

void opExibirDados(const Contas& contas) {
    if (Conta* conta = selecionarConta(contas)) {
        conta->exibirDados();
        std::cout << "\n";
    }
}

void opAplicarJuros(const Contas& contas) {
    Conta* conta = selecionarConta(contas);
    if (!conta) {
        return;
    }
    // Conta nao tem aplicarJuros() no UML; so a poupanca o possui.
    if (auto* poupanca = dynamic_cast<ContaPoupanca*>(conta)) {
        const double saldoAntes = poupanca->consultarSaldo();
        poupanca->aplicarJuros();
        mostrarResultado(*poupanca, poupanca->ultimoErro().empty(),
                         "Juros aplicados! Rendimento de R$ " +
                             Conta::formatarValor(poupanca->consultarSaldo() - saldoAntes));
    } else {
        std::cout << "Operacao valida apenas para Conta Poupanca.\n";
    }
}

void opHistorico(const Contas& contas) {
    if (Conta* conta = selecionarConta(contas)) {
        conta->exibirHistorico();
    }
}

}

int main() {
    Contas contas;

    try {
        int opcao = -1;
        do {
            exibirMenu();
            opcao = converterInteiro(lerLinha("Escolha: ")).value_or(-1);

            switch (opcao) {
                case 1: cadastrar(contas, true); break;
                case 2: cadastrar(contas, false); break;
                case 3: opDepositar(contas); break;
                case 4: opSacar(contas); break;
                case 5: opConsultarSaldo(contas); break;
                case 6: opAplicarJuros(contas); break;
                case 7: opHistorico(contas); break;
                case 8: opExibirDados(contas); break;
                case 0: break;
                default: std::cout << "Opcao invalida.\n"; break;
            }
        } while (opcao != 0);
    } catch (const EntradaEncerrada&) {
        std::cout << "\nEntrada encerrada.\n";
    }

    return 0;
}
