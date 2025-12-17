#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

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
        cout << "Entrada invalida. Digite um inteiro >= " << minVal << ".\n";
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
        cout << "Entrada invalida. Digite um numero >= " << fixed << setprecision(2) << minVal << ".\n";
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

static string toLowerCopy(string s)
{
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c)
              { return (char)tolower(c); });
    return s;
}

class Produto
{
private:
    string nome;
    double preco;
    int quantidadeEstoque;

public:
    Produto(const string &nome, double preco, int quantidade)
        : nome(nome), preco(preco), quantidadeEstoque(quantidade) {}

    const string &getNome() const { return nome; }
    double getPreco() const { return preco; }
    int getQuantidadeEstoque() const { return quantidadeEstoque; }

    bool temEstoque(int qtd) const
    {
        return quantidadeEstoque >= qtd;
    }

    void reduzirEstoque(int qtd)
    {
        quantidadeEstoque -= qtd;
    }
};

struct ItemCarrinho
{
    string nome;
    double precoUnitario;
    int quantidade;

    double subtotal() const
    {
        return precoUnitario * quantidade;
    }
};

class Carrinho
{
private:
    vector<ItemCarrinho> itens;

public:
    void adicionarProduto(vector<Produto> &catalogo, const string &nomeProduto, int qtdDesejada = 1)
    {
        if (qtdDesejada <= 0)
        {
            cout << "Quantidade invalida.\n";
            return;
        }

        auto itProd = find_if(catalogo.begin(), catalogo.end(),
                              [&](const Produto &p)
                              {
                                  return toLowerCopy(p.getNome()) == toLowerCopy(nomeProduto);
                              });

        if (itProd == catalogo.end())
        {
            cout << "Produto indisponivel.\n";
            return;
        }

        if (!itProd->temEstoque(qtdDesejada))
        {
            cout << "Produto indisponivel.\n";
            return;
        }

        auto itItem = find_if(itens.begin(), itens.end(),
                              [&](const ItemCarrinho &item)
                              {
                                  return toLowerCopy(item.nome) == toLowerCopy(nomeProduto);
                              });

        if (itItem == itens.end())
        {
            ItemCarrinho novo;
            novo.nome = itProd->getNome();
            novo.precoUnitario = itProd->getPreco();
            novo.quantidade = qtdDesejada;
            itens.push_back(novo);
        }
        else
        {
            itItem->quantidade += qtdDesejada;
        }

        itProd->reduzirEstoque(qtdDesejada);

        cout << "Produto adicionado ao carrinho.\n";
    }

    bool vazio() const
    {
        return itens.empty();
    }

    double total() const
    {
        double soma = 0.0;
        for (const auto &item : itens)
            soma += item.subtotal();
        return soma;
    }

    void imprimirCarrinho() const
    {
        cout << "\n Itens do carrinho \n";
        if (itens.empty())
        {
            cout << "Carrinho vazio.\n";
            return;
        }

        cout << fixed << setprecision(2);

        for (const auto &item : itens)
        {
            cout << "Produto: " << item.nome
                 << " | Preco: " << item.precoUnitario
                 << " | Quantidade: " << item.quantidade
                 << " | Subtotal: " << item.subtotal()
                 << "\n";
        }

        cout << "Total final: " << total() << "\n";
    }
};

static void cadastrarProduto(vector<Produto> &catalogo)
{
    cout << "\n Cadastro de produto \n";
    string nome = lerLinhaNaoVazia("Nome: ");
    double preco = lerDoubleMin("Preco (>= 0): ", 0.0);
    int qtd = lerIntMin("Quantidade (>= 0): ", 0);

    auto it = find_if(catalogo.begin(), catalogo.end(),
                      [&](const Produto &p)
                      {
                          return toLowerCopy(p.getNome()) == toLowerCopy(nome);
                      });

    if (it != catalogo.end())
    {
        cout << "Produto ja cadastrado.\n";
        return;
    }

    catalogo.emplace_back(nome, preco, qtd);
    cout << "Produto cadastrado com sucesso.\n";
}

static void listarProdutos(const vector<Produto> &catalogo)
{
    cout << "\n--- Catalogo de produtos ---\n";
    if (catalogo.empty())
    {
        cout << "Nenhum produto cadastrado.\n";
        return;
    }

    cout << fixed << setprecision(2);
    for (const auto &p : catalogo)
    {
        cout << "Nome: " << p.getNome()
             << " | Preco: " << p.getPreco()
             << " | Estoque: " << p.getQuantidadeEstoque()
             << "\n";
    }
}

static void mostrarMenu()
{
    cout << "\n CARRINHO DE COMPRAS \n";
    cout << "1 - Cadastrar produto no catalogo\n";
    cout << "2 - Listar produtos do catalogo\n";
    cout << "3 - Adicionar produto ao carrinho\n";
    cout << "4 - Ver carrinho\n";
    cout << "5 - Finalizar compra\n";
    cout << "0 - Sair\n";
    cout << "Escolha uma opcao: ";
}

int main()
{
    vector<Produto> catalogo;
    Carrinho carrinho;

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
            cadastrarProduto(catalogo);
            break;

        case 2:
            listarProdutos(catalogo);
            break;

        case 3:
        {
            if (catalogo.empty())
            {
                cout << "Catalogo vazio. Cadastre produtos primeiro.\n";
                break;
            }

            string nome = lerLinhaNaoVazia("Digite o nome do produto: ");
            int qtd = lerIntMin("Digite a quantidade: ", 1);

            carrinho.adicionarProduto(catalogo, nome, qtd);
            break;
        }

        case 4:
            carrinho.imprimirCarrinho();
            break;

        case 5:
            cout << "\n Finalizar compra \n";
            carrinho.imprimirCarrinho();
            if (!carrinho.vazio())
            {
                cout << "Compra finalizada.\n";
            }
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
