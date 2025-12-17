#include <iostream>
#include <string>
#include <limits>

using namespace std;

class Carro
{
private:
    string marca;
    string modelo;
    int anoFabricacao;
    int velocidadeAtual;

public:
    Carro(const string &marca,
          const string &modelo,
          int anoFabricacao,
          int velocidadeInicial)
        : marca(marca), modelo(modelo), anoFabricacao(anoFabricacao)
    {

        if (velocidadeInicial < 0)
            velocidadeAtual = 0;
        else
            velocidadeAtual = velocidadeInicial;
    }

    void acelerar(int valor)
    {
        if (valor <= 0)
        {
            cout << "Erro: valor para acelerar deve ser positivo.\n";
            return;
        }
        velocidadeAtual += valor;
        cout << "Carro acelerado com sucesso.\n";
    }

    void frear(int valor)
    {
        if (valor <= 0)
        {
            cout << "Erro: valor para frear deve ser positivo.\n";
            return;
        }

        velocidadeAtual -= valor;
        if (velocidadeAtual < 0)
            velocidadeAtual = 0;

        cout << "Carro freado com sucesso.\n";
    }

    void exibirInformacoes() const
    {
        cout << "\n Informacoes do carro \n";
        cout << "Marca: " << marca << "\n";
        cout << "Modelo: " << modelo << "\n";
        cout << "Ano de fabricacao: " << anoFabricacao << "\n";
        cout << "Velocidade atual: " << velocidadeAtual << " km/h\n";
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
    cout << "\n MENU DO CARRO \n";
    cout << "1 - Acelerar\n";
    cout << "2 - Frear\n";
    cout << "3 - Exibir informacoes do carro\n";
    cout << "0 - Sair\n";
    cout << "Escolha uma opcao: ";
}

int main()
{
    cout << " Cadastro do carro \n";
    string marca = lerLinhaNaoVazia("Marca: ");
    string modelo = lerLinhaNaoVazia("Modelo: ");
    int ano = lerInt("Ano de fabricacao: ");
    int velocidadeInicial = lerInt("Velocidade inicial: ");

    Carro carro(marca, modelo, ano, velocidadeInicial);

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
            int valor = lerInt("Valor para acelerar: ");
            carro.acelerar(valor);
            carro.exibirInformacoes();
            break;
        }

        case 2:
        {
            int valor = lerInt("Valor para frear: ");
            carro.frear(valor);
            carro.exibirInformacoes();
            break;
        }

        case 3:
            carro.exibirInformacoes();
            break;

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
