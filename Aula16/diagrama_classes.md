classDiagram
direction LR

class Titular {
+string nome
+string cpf
}

class ContaStatus {
<<enumeration>>
ATIVA
ENCERRADA
}

class OperacaoTipo {
<<enumeration>>
ABERTURA
DEPOSITO
SAQUE
TRANSFERENCIA_ENVIO
TRANSFERENCIA_RECEBIMENTO
ENCERRAMENTO
}

class Operacao {
+string id
+OperacaoTipo tipo
+double valor
+string descricao
+string dataHora
+int contaOrigem
+int contaDestino
}

class ContaBancaria {
+Titular titular
+int numeroConta
+double saldo
+ContaStatus status
+ContaBancaria(titular: Titular, numeroConta: int, saldoInicial: double)
+double getSaldo()
+ContaStatus getStatus()
+vector~Operacao~ getExtrato()
+bool podeEncerrar()
+void encerrar()
}

class SistemaFinanceiro {
+ContaBancaria abrirConta(titular: Titular, numeroConta: int, saldoInicial: double)
+void depositar(numeroConta: int, valor: double)
+void sacar(numeroConta: int, valor: double)
+void transferir(contaOrigem: int, contaDestino: int, valor: double)
+double consultarSaldo(numeroConta: int)
+vector~Operacao~ obterExtrato(numeroConta: int)
+void encerrarConta(numeroConta: int)
}

class invalid_argument {
<<exception>>
}

class runtime_error {
<<exception>>
}

class ContaInexistenteException {
<<exception>>
}

class ContaEncerradaException {
<<exception>>
}

class SaldoInsuficienteException {
<<exception>>
}

class ContaNaoZeradaException {
<<exception>>
}

Titular "1" --> "0.._" ContaBancaria : titular
ContaBancaria "1" o-- "0.._" Operacao : extrato
SistemaFinanceiro "1" o-- "0..\*" ContaBancaria : contas

Operacao --> OperacaoTipo
ContaBancaria --> ContaStatus

invalid_argument <|-- runtime_error
runtime_error <|-- ContaInexistenteException
runtime_error <|-- ContaEncerradaException
runtime_error <|-- SaldoInsuficienteException
runtime_error <|-- ContaNaoZeradaException
