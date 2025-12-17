#include <iostream>
#include <string>
#include <unordered_map>
#include <stdexcept>
#include <limits>
#include <iomanip>

using namespace std;

class BancoException : public runtime_error
{
public:
    explicit BancoException(const string &msg) : runtime_error(msg) {}
};

class SaldoNegativoException : public BancoException
{
public:
    explicit SaldoNegativoException(const string &msg) : BancoException(msg) {}
};

class SaqueMaiorQueSaldoException : public BancoException
{
public:
    explicit SaqueMaiorQueSaldoException(const string &msg) : BancoException(msg) {}
};

class DepositoInvalidoException : public BancoException
{
public:
    explicit DepositoInvalidoException(const string &msg) : BancoException(msg) {}
};

class ContaInexistenteException : public BancoException
{
public:
    explicit ContaInexistenteException(const string &msg) : BancoException(msg) {}
};

class EntradaInvalidaException : public BancoException
{
public:
    explicit EntradaInvalidaException(const string &msg) : BancoException(msg) {}
};

struct Conta
{
    int numero;
    double saldo;

    Conta() : numero(0), saldo(0.0) {}

    Conta(int numeroConta, double saldoInicial) : numero(numeroConta), saldo(saldoInicial)
    {
        if (saldoInicial < 0.0)
        {
            throw SaldoNegativoException("Nao pode criar conta com saldo negativo.");
        }
    }

    void depositar(double valor)
    {
        if (valor <= 0.0)
        {
            throw DepositoInvalidoException("Valor de deposito deve ser positivo.");
        }
        saldo += valor;

        if (saldo < 0.0)
        {
            throw SaldoNegativoException("Saldo nao pode ficar negativo.");
        }
    }

    void sacar(double valor)
    {
        if (valor <= 0.0)
        {
            throw EntradaInvalidaException("Valor de saque deve ser positivo.");
        }

        if (valor > saldo)
        {
            throw SaqueMaiorQueSaldoException("Quantia a ser retirada nao pode ser maior que o saldo disponivel.");
        }
        saldo -= valor;

        if (saldo < 0.0)
        {
            throw SaldoNegativoException("Saldo nao pode ficar negativo.");
        }
    }
};

class Banco
{
private:
    unordered_map<int, Conta> contas;

    Conta &obterContaOuFalhar(int numeroConta)
    {
        auto it = contas.find(numeroConta);
        if (it == contas.end())
        {
            throw ContaInexistenteException("Conta nao existe.");
        }
        return it->second;
    }

public:
    void criarConta(int numeroConta, double saldoInicial)
    {
        if (numeroConta < 0)
        {
            throw EntradaInvalidaException("Numero da conta deve ser >= 0.");
        }

        if (contas.find(numeroConta) != contas.end())
        {
            throw BancoException("Conta ja existe.");
        }

        contas.emplace(numeroConta, Conta(numeroConta, saldoInicial));
    }

    void depositar(int numeroConta, double valor)
    {
        Conta &c = obterContaOuFalhar(numeroConta);
        c.depositar(valor);
    }

    void sacar(int numeroConta, double valor)
    {
        Conta &c = obterContaOuFalhar(numeroConta);
        c.sacar(valor);
    }

    double saldo(int numeroConta)
    {
        Conta &c = obterContaOuFalhar(numeroConta);
        return c.saldo;
    }

    bool existeConta(int numeroConta) const
    {
        return contas.find(numeroConta) != contas.end();
    }
};

static void limparEntrada()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static int lerInt(const string &msg)
{
    int x;
    while (true)
    {
        cout << msg;
        cin >> x;
        if (!cin.fail())
        {
            limparEntrada();
            return x;
        }
        cout << "Entrada invalida. Digite um inteiro.\n";
        limparEntrada();
    }
}

static double lerDouble(const string &msg)
{
    double x;
    while (true)
    {
        cout << msg;
        cin >> x;
        if (!cin.fail())
        {
            limparEntrada();
            return x;
        }
        cout << "Entrada invalida. Digite um numero.\n";
        limparEntrada();
    }
}

static void mostrarMenu()
{
    cout << "\n SISTEMA BANCARIO \n";
    cout << "1 - Criar conta\n";
    cout << "2 - Depositar\n";
    cout << "3 - Sacar\n";
    cout << "4 - Exibir saldo\n";
    cout << "0 - Sair\n";
    cout << "Escolha uma opcao: ";
}

int main()
{
    Banco banco;
    int opcao;

    cout << fixed << setprecision(2);

    do
    {
        mostrarMenu();
        cin >> opcao;

        if (cin.fail())
        {
            cout << "Opcao invalida.\n";
            limparEntrada();
            continue;
        }
        limparEntrada();

        try
        {
            switch (opcao)
            {
            case 1:
            {
                int numero = lerInt("Digite o numero da conta: ");
                double saldoInicial = lerDouble("Digite o saldo inicial: ");
                banco.criarConta(numero, saldoInicial);
                cout << "Conta criada com sucesso.\n";
                break;
            }

            case 2:
            {
                int numero = lerInt("Digite o numero da conta: ");
                double valor = lerDouble("Digite o valor do deposito: ");
                banco.depositar(numero, valor);
                cout << "Deposito realizado com sucesso.\n";
                break;
            }

            case 3:
            {
                int numero = lerInt("Digite o numero da conta: ");
                double valor = lerDouble("Digite o valor do saque: ");
                banco.sacar(numero, valor);
                cout << "Saque realizado com sucesso.\n";
                break;
            }

            case 4:
            {
                int numero = lerInt("Digite o numero da conta: ");
                double s = banco.saldo(numero);
                cout << "Saldo atual: " << s << "\n";
                break;
            }

            case 0:
                cout << "Encerrando...\n";
                break;

            default:
                cout << "Opcao invalida.\n";
                break;
            }
        }
        catch (const BancoException &e)
        {
            cout << "Erro: " << e.what() << "\n";
        }
        catch (const exception &e)
        {
            cout << "Erro inesperado: " << e.what() << "\n";
        }

    } while (opcao != 0);

    return 0;
}
