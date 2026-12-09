# Trabalho LP1 | Pedro Victor Façanha dos Santos
# Caixa Eletronico

## Estrutura

| Arquivo | Conteudo |
|---|---|
| `Conta.h/.cpp` | Classe abstrata `Conta`: atributos, historico, operacoes comuns e `sacar` virtual puro |
| `ContaCorrente.h/.cpp` | Saque usando o limite de cheque especial |
| `ContaPoupanca.h/.cpp` | Saque limitado ao saldo e `aplicarJuros()` |
| `main.cpp` | Menu interativo, leitura validada de entradas e chamadas polimorficas |
| `Makefile` | Build com `-Wall -Wextra`, com rastreamento de dependencias dos headers |

## Decisoes de projeto

- **Taxa de juros** em fracao: `0,05` representa 5%. A taxa e validada entre 0 e 1 e exibida em percentual.
- **Aplicacao de juros** usa o saldo atual, arredonda o rendimento para centavos e ocorre em uma conta por vez.
- **`aplicarJuros()` so existe em `ContaPoupanca`**, como no UML. O `main` usa `dynamic_cast` para chama-lo a partir de um `Conta*`.
- **Saque em conta corrente** pode deixar o saldo negativo, ate o limite de cheque especial.
- **Saque em poupanca** nunca deixa o saldo negativo.
- **Historico por conta**, com data e hora em cada registro. Ficam registrados:
  - criacao da conta;
  - depositos (aceitos e recusados, com motivo);
  - saques (aceitos e recusados, com motivo e valor tentado);
  - consultas de saldo;
  - rendimentos e tentativas de juros recusadas (saldo zerado ou negativo).
- **Fora do historico**: consulta de dados (leitura do cadastro, nao e operacao do enunciado), visualizar o proprio historico e erros de menu (opcao invalida, conta inexistente, juros em conta corrente).
- **Motivo de recusa**: a conta guarda o motivo em `ultimoErro()` e o `main` exibe. Assim as regras de negocio nao imprimem nada, e as assinaturas da UML (`sacar` bool, `depositar` void) ficam intactas.
- **Formato brasileiro**: a saida usa `1.234,50`. A entrada aceita `1.500,00`, `1500,00` e `1.500` (= 1500). Sem virgula, um ponto seguido de exatamente 3 digitos e lido como milhar, entao para centavos use a virgula (`0,05`).
- **Saida sem acentos** (ex.: "Historico", "Deposito"), para evitar problemas de codificacao em terminais Windows.
