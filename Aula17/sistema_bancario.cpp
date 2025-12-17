#include <iostream>
#include <string>
#include <stdexcept>
#include <iomanip>

using namespace std;

class Conta
{
private:
    int numero;
    string titular;
    double saldo;

public:
    Conta(int numero, const string &titular, double saldoInicial)
        : numero(numero), titular(titular)
    {
        if (saldoInicial < 0.0)
            saldo = 0.0;
        else
            saldo = saldoInicial;
    }

    Conta &operator+=(double valor)
    {
        if (valor <= 0.0)
        {
            throw invalid_argument("Valor de deposito deve ser positivo.");
        }
        saldo += valor;
        return *this;
    }

    Conta operator-(double valor) const
    {
        if (valor <= 0.0)
        {
            throw invalid_argument("Valor deve ser positivo.");
        }
        if (valor > saldo)
        {
            throw runtime_error("Saldo insuficiente para a operacao.");
        }

        Conta copia = *this;
        copia.saldo -= valor;
        return copia;
    }

    void receber(double valor)
    {
        if (valor <= 0.0)
        {
            throw invalid_argument("Valor invalido.");
        }
        saldo += valor;
    }

    friend ostream &operator<<(ostream &os, const Conta &c)
    {
        os << fixed << setprecision(2);
        os << "Numero da conta: " << c.numero << "\n";
        os << "Titular: " << c.titular << "\n";
        os << "Saldo: " << c.saldo << "\n";
        return os;
    }

    double getSaldo() const
    {
        return saldo;
    }
};

int main()
{
    try
    {
        Conta conta1(1001, "Alice", 1000.00);
        Conta conta2(1002, "Bob", 300.00);

        cout << " Contas iniciais \n";
        cout << conta1 << "\n";
        cout << conta2 << "\n";

        conta1 += 500.00;
        cout << " Apos deposito \n";
        cout << conta1 << "\n";

        double valorTransferencia = 200.00;

        conta1 = conta1 - valorTransferencia;
        conta2.receber(valorTransferencia);

        cout << " Apos transferencia \n";
        cout << conta1 << "\n";
        cout << conta2 << "\n";
    }
    catch (const exception &e)
    {
        cout << "Erro: " << e.what() << "\n";
    }

    return 0;
}
