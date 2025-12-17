#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

enum class Orientacao
{
    Retrato,
    Paisagem
};

struct Item
{
    string nome;
    int quantidade;
    double valorUnitario;

    double subtotal() const
    {
        return quantidade * valorUnitario;
    }
};

struct Pedido
{
    int id;
    vector<Item> itens;

    void adicionarItem(const Item &item)
    {
        itens.push_back(item);
    }

    double total() const
    {
        double soma = 0.0;
        for (const auto &it : itens)
            soma += it.subtotal();
        return soma;
    }
};

struct Impressora
{
    void imprimir(const Item &item, Orientacao orientacao = Orientacao::Retrato) const
    {
        if (orientacao == Orientacao::Paisagem)
        {
            cout << "[Paisagem] ";
        }
        else
        {
            cout << "[Retrato] ";
        }

        cout << "Item -> Nome: " << item.nome
             << " | Quantidade: " << item.quantidade
             << " | Valor unitario: " << fixed << setprecision(2) << item.valorUnitario
             << " | Subtotal: " << fixed << setprecision(2) << item.subtotal()
             << "\n";
    }

    void imprimir(const Pedido &pedido, Orientacao orientacao = Orientacao::Retrato) const
    {
        cout << "\n==============================\n";
        if (orientacao == Orientacao::Paisagem)
        {
            cout << "IMPRESSAO EM PAISAGEM\n";
        }
        else
        {
            cout << "IMPRESSAO EM RETRATO\n";
        }

        cout << "Pedido ID: " << pedido.id << "\n";
        cout << "Quantidade de itens: " << pedido.itens.size() << "\n";
        cout << "------------------------------\n";

        if (pedido.itens.empty())
        {
            cout << "Nenhum item no pedido.\n";
        }
        else
        {
            for (const auto &it : pedido.itens)
            {
                imprimir(it, orientacao);
            }
        }

        cout << "------------------------------\n";
        cout << "Total do pedido: " << fixed << setprecision(2) << pedido.total() << "\n";
        cout << "==============================\n";
    }
};

static void limparEntrada()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static int lerIntMin(const string &msg, int minVal)
{
    int x;
    while (true)
    {
        cout << msg;
        cin >> x;
        if (!cin.fail() && x >= minVal)
        {
            limparEntrada();
            return x;
        }
        cout << "Valor invalido. Digite um inteiro >= " << minVal << ".\n";
        limparEntrada();
    }
}

static double lerDoubleMin(const string &msg, double minVal)
{
    double x;
    while (true)
    {
        cout << msg;
        cin >> x;
        if (!cin.fail() && x >= minVal)
        {
            limparEntrada();
            return x;
        }
        cout << "Valor invalido. Digite um numero >= " << fixed << setprecision(2) << minVal << ".\n";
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
        while (!s.empty() && isspace((unsigned char)s.front()))
            s.erase(s.begin());
        while (!s.empty() && isspace((unsigned char)s.back()))
            s.pop_back();
        if (!s.empty())
            return s;
        cout << "Entrada invalida. Tente novamente.\n";
    }
}

static Orientacao escolherOrientacao()
{
    int op = lerIntMin("Escolha a orientacao (1 - Retrato, 2 - Paisagem): ", 1);
    return (op == 2) ? Orientacao::Paisagem : Orientacao::Retrato;
}

static void mostrarMenu()
{
    cout << "\n SISTEMA DE PEDIDOS \n";
    cout << "1 - Adicionar item ao pedido\n";
    cout << "2 - Mostrar total do pedido\n";
    cout << "3 - Imprimir pedido\n";
    cout << "4 - Imprimir um item (por indice)\n";
    cout << "0 - Sair\n";
    cout << "Escolha uma opcao: ";
}

int main()
{
    Pedido pedido;
    Impressora impressora;

    pedido.id = lerIntMin("Digite o id do pedido (>= 0): ", 0);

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
            cout << "\n Adicionar item \n";
            string nome = lerLinhaNaoVazia("Nome do item: ");
            int qtd = lerIntMin("Quantidade (>= 1): ", 1);
            double valor = lerDoubleMin("Valor unitario (>= 0): ", 0.0);

            Item item{nome, qtd, valor};
            pedido.adicionarItem(item);

            cout << "Item adicionado com sucesso.\n";
            break;
        }

        case 2:
        {
            cout << "\n Total do pedido \n";
            cout << "Total: " << fixed << setprecision(2) << pedido.total() << "\n";
            break;
        }

        case 3:
        {
            cout << "\n Imprimir pedido \n";
            Orientacao ori = escolherOrientacao();
            impressora.imprimir(pedido, ori);
            break;
        }

        case 4:
        {
            cout << "\n Imprimir um item \n";
            if (pedido.itens.empty())
            {
                cout << "Nao ha itens no pedido.\n";
                break;
            }

            cout << "Itens cadastrados (indice -> nome):\n";
            for (int i = 0; i < (int)pedido.itens.size(); i++)
            {
                cout << i << " -> " << pedido.itens[i].nome << "\n";
            }

            int idx = lerIntMin("Digite o indice do item: ", 0);
            if (idx < 0 || idx >= (int)pedido.itens.size())
            {
                cout << "Indice invalido.\n";
                break;
            }

            Orientacao ori = escolherOrientacao();
            impressora.imprimir(pedido.itens[idx], ori);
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
