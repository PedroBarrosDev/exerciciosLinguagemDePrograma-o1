#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

class ContaBancaria
{
private:
    string titular;
    int numeroConta;
    double saldo;

public:
    ContaBancaria(const string &titular, int numeroConta, double saldoInicial)
        : titular(titular), numeroConta(numeroConta)
    {
        if (saldoInicial < 0.0)
            saldo = 0.0;
        else
            saldo = saldoInicial;
    }

    void depositar(double valor)
    {
        if (valor <= 0.0)
        {
            cout << "Erro: valor de deposito deve ser positivo.\n";
            return;
        }
        saldo += valor;
        cout << "Deposito realizado com sucesso.\n";
    }

    void sacar(double valor)
    {
        if (valor <= 0.0)
        {
            cout << "Erro: valor de saque deve ser positivo.\n";
            return;
        }
        if (valor > saldo)
        {
            cout << "Erro: saldo insuficiente.\n";
            return;
        }
        saldo -= valor;
        cout << "Saque realizado com sucesso.\n";
    }

    void exibirInformacoes() const
    {
        cout << fixed << setprecision(2);
        cout << "\n Informacoes da conta \n";
        cout << "Titular: " << titular << "\n";
        cout << "Numero da conta: " << numeroConta << "\n";
        cout << "Saldo: " << saldo << "\n";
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

static string lerLinhaNaoVazia(const string &msg)
{
    string s;
    while (true)
    {
        cout << msg;
        getline(cin, s);
        if (!s.empty())
            return s;
        cout << "Entrada invalida. Tente novamente.\n";
    }
}

static void mostrarMenu()
{
    cout << "\n CONTA BANCARIA \n";
    cout << "1 - Abrir conta\n";
    cout << "2 - Depositar\n";
    cout << "3 - Sacar\n";
    cout << "4 - Exibir informacoes da conta\n";
    cout << "0 - Sair\n";
    cout << "Escolha uma opcao: ";
}

int main()
{
    ContaBancaria *conta = nullptr;
    int opcao;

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

        switch (opcao)
        {
        case 1:
        {
            if (conta != nullptr)
            {
                cout << "Conta ja foi criada.\n";
                break;
            }

            cout << "\n Abertura de conta \n";
            string titular = lerLinhaNaoVazia("Nome do titular: ");
            int numero = lerInt("Numero da conta: ");
            double saldoInicial = lerDouble("Saldo inicial: ");

            conta = new ContaBancaria(titular, numero, saldoInicial);
            cout << "Conta criada com sucesso.\n";
            break;
        }

        case 2:
        {
            if (conta == nullptr)
            {
                cout << "Nenhuma conta criada.\n";
                break;
            }
            double valor = lerDouble("Valor para deposito: ");
            conta->depositar(valor);
            break;
        }

        case 3:
        {
            if (conta == nullptr)
            {
                cout << "Nenhuma conta criada.\n";
                break;
            }
            double valor = lerDouble("Valor para saque: ");
            conta->sacar(valor);
            break;
        }

        case 4:
        {
            if (conta == nullptr)
            {
                cout << "Nenhuma conta criada.\n";
                break;
            }
            conta->exibirInformacoes();
            break;
        }

        case 0:
            cout << "Encerrando...\n";
            break;

        default:
            cout << "Opcao invalida.\n";
            break;
        }

    } while (opcao != 0);

    delete conta;
    return 0;
}
