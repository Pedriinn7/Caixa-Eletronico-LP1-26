#ifndef CONTA_H
#define CONTA_H

#include <string>
#include <vector>

class Conta {
private:
    std::string numero;
    std::string titular;
    double saldo;
    std::vector<std::string> historico;
    std::string motivoRecusa;

protected:
    void creditar(double valor);
    void debitar(double valor);
    void registrarTransacao(const std::string& descricao);

    // Limpa o motivo da recusa anterior; chamar no inicio de cada operacao.
    void iniciarOperacao();

    // Registra a recusa no historico e guarda o motivo para o main exibir.
    void recusar(const std::string& operacao, double valor, const std::string& motivo);

    // Retorna false (e registra a recusa) se o valor nao for positivo.
    bool verificarValor(const std::string& operacao, double valor);

public:
    Conta(const std::string& numero, const std::string& titular, double saldoInicial);
    virtual ~Conta() = default;

    // Uma conta tem identidade propria: copiar pela base fatiaria o objeto polimorfico.
    Conta(const Conta&) = delete;
    Conta& operator=(const Conta&) = delete;

    const std::string& getNumero() const;
    double consultarSaldo() const;

    // Motivo da ultima operacao recusada ("" se a ultima operacao deu certo).
    const std::string& ultimoErro() const;

    // Formata um valor no padrao brasileiro: 1234.5 -> "1.234,50".
    static std::string formatarValor(double valor);

    void registrarConsultaSaldo();   // registra a consulta no historico
    void exibirHistorico() const;

    virtual void depositar(double valor);
    virtual bool sacar(double valor) = 0;
    virtual void exibirDados() const;
};

#endif
