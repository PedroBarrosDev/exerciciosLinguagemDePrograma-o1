#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <limits>
#include <iomanip>

using namespace std;

class Produto
{
protected:
    string nome;
    double preco;

public:
    Produto(const string &nome, double preco)
        : nome(nome), preco(preco) {}

    virtual ~Produto() {}

    virtual void exibirInformacoes() const
    {
        cout << "Nome: " << nome << "\n";
        cout << "Preco: " << fixed << setprecision(2) << preco << "\n";
    }
};

enum class TipoUso
{
    Domestico = 1,
    Hospitalar = 2,
    Industrial = 3
};

class ProdutoLimpeza : public Produto
{
private:
    TipoUso tipoUso;

public:
    ProdutoLimpeza(const string &nome, double preco, TipoUso tipoUso)
        : Produto(nome, preco), tipoUso(tipoUso) {}

    void exibirInformacoes() const override
    {
        Produto::exibirInformacoes();
        cout << "Tipo de uso: ";
        switch (tipoUso)
        {
        case TipoUso::Domestico:
            cout << "Domestico\n";
            break;
        case TipoUso::Hospitalar:
            cout << "Hospitalar\n";
            break;
        case TipoUso::Industrial:
            cout << "Industrial\n";
            break;
        }
    }
};

class ProdutoAlimenticio : public Produto
{
private:
    string validade;

public:
    ProdutoAlimenticio(const string &nome, double preco, const string &validade)
        : Produto(nome, preco), validade(validade) {}

    void exibirInformacoes() const override
    {
        Produto::exibirInformacoes();
        cout << "Validade: " << validade << "\n";
    }
};

class ProdutoEletronico : public Produto
{
private:
    int voltagem;
    int garantiaMeses;

public:
    ProdutoEletronico(const string &nome, double preco, int voltagem, int garantiaMeses)
        : Produto(nome, preco), voltagem(voltagem), garantiaMeses(garantiaMeses) {}

    void exibirInformacoes() const override
    {
        Produto::exibirInformacoes();
        cout << "Voltagem: " << voltagem << " V\n";
        cout << "Garantia (meses): " << garantiaMeses << "\n";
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
    cout << "\n CADASTRO DE PRODUTOS \n";
    cout << "1 - Cadastrar produto de limpeza\n";
    cout << "2 - Cadastrar produto alimenticio\n";
    cout << "3 - Cadastrar produto eletronico\n";
    cout << "4 - Exibir produtos cadastrados\n";
    cout << "0 - Sair\n";
    cout << "Escolha uma opcao: ";
}

int main()
{
    vector<shared_ptr<Produto>> produtos;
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
            cout << "\n Produto de limpeza \n";
            string nome = lerLinhaNaoVazia("Nome: ");
            double preco = lerDouble("Preco: ");

            cout << "Tipo de uso (1-Domestico, 2-Hospitalar, 3-Industrial): ";
            int tipo = lerInt("");

            if (tipo < 1 || tipo > 3)
            {
                cout << "Tipo invalido.\n";
                break;
            }

            produtos.push_back(
                make_shared<ProdutoLimpeza>(
                    nome, preco, static_cast<TipoUso>(tipo)));

            cout << "Produto de limpeza cadastrado.\n";
            break;
        }

        case 2:
        {
            cout << "\n Produto alimenticio \n";
            string nome = lerLinhaNaoVazia("Nome: ");
            double preco = lerDouble("Preco: ");
            string validade = lerLinhaNaoVazia("Validade: ");

            produtos.push_back(
                make_shared<ProdutoAlimenticio>(nome, preco, validade));

            cout << "Produto alimenticio cadastrado.\n";
            break;
        }

        case 3:
        {
            cout << "\n Produto eletronico \n";
            string nome = lerLinhaNaoVazia("Nome: ");
            double preco = lerDouble("Preco: ");
            int voltagem = lerInt("Voltagem: ");
            int garantia = lerInt("Garantia em meses: ");

            produtos.push_back(
                make_shared<ProdutoEletronico>(nome, preco, voltagem, garantia));

            cout << "Produto eletronico cadastrado.\n";
            break;
        }

        case 4:
        {
            cout << "\n Lista de produtos \n";
            if (produtos.empty())
            {
                cout << "Nenhum produto cadastrado.\n";
                break;
            }

            for (size_t i = 0; i < produtos.size(); i++)
            {
                cout << "\nProduto " << (i + 1) << "\n";
                produtos[i]->exibirInformacoes();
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
