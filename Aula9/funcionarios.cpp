#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

struct Validador
{
    static bool validarSalario(double salario)
    {
        return salario >= 0.0;
    }
};

struct Funcionario
{
    int id;
    string nome;
    double salario;

    static int proximoId;

    Funcionario(const string &nomeFunc, double salarioFunc)
        : id(proximoId++), nome(nomeFunc), salario(salarioFunc) {}
};

int Funcionario::proximoId = 1;

static void limparEntrada()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static string lerLinhaNaoVazia(const string &msg)
{
    string s;
    while (true)
    {
        cout << msg;
        getline(cin, s);
        while (!s.empty() && isspace((unsigned char)s.front()))
            s.erase(s.begin());
        while (!s.empty() && isspace((unsigned char)s.back()))
            s.pop_back();
        if (!s.empty())
            return s;
        cout << "Entrada invalida. Tente novamente.\n";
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
    cout << "\n SISTEMA DE FUNCIONARIOS \n";
    cout << "1 - Cadastrar funcionario\n";
    cout << "2 - Listar funcionarios\n";
    cout << "0 - Sair\n";
    cout << "Escolha uma opcao: ";
}

int main()
{
    vector<Funcionario> funcionarios;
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

        switch (opcao)
        {
        case 1:
        {
            cout << "\n Cadastro de funcionario \n";
            string nome = lerLinhaNaoVazia("Digite o nome: ");
            double salario = lerDouble("Digite o salario: ");

            if (!Validador::validarSalario(salario))
            {
                cout << "Salario invalido. Nao pode ser negativo.\n";
                break;
            }

            Funcionario f(nome, salario);
            funcionarios.push_back(f);

            cout << "Funcionario cadastrado com sucesso.\n";
            cout << "ID gerado automaticamente: " << f.id << "\n";
            break;
        }

        case 2:
        {
            cout << "\n Lista de funcionarios \n";
            if (funcionarios.empty())
            {
                cout << "Nenhum funcionario cadastrado.\n";
                break;
            }

            for (const auto &f : funcionarios)
            {
                cout << "ID: " << f.id << "\n";
                cout << "Nome: " << f.nome << "\n";
                cout << "Salario: " << f.salario << "\n";
                cout << "----------------------------\n";
            }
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

    return 0;
}
