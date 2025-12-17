#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <numeric>
#include <limits>

using namespace std;

struct Corredor
{
    string nome;
};

static void limparEntrada()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static string lerLinhaNaoVazia(const string &mensagem)
{
    string s;
    while (true)
    {
        cout << mensagem;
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

static int lerIntNaoNegativo(const string &mensagem)
{
    int x;
    while (true)
    {
        cout << mensagem;
        cin >> x;
        if (!cin.fail() && x >= 0)
        {
            limparEntrada();
            return x;
        }
        cout << "Valor invalido. Digite um inteiro >= 0.\n";
        limparEntrada();
    }
}

static double lerTempoSegundos(const string &mensagem)
{
    double t;
    while (true)
    {
        cout << mensagem;
        cin >> t;
        if (!cin.fail() && t > 0)
        {
            limparEntrada();
            return t;
        }
        cout << "Tempo invalido. Digite um valor > 0.\n";
        limparEntrada();
    }
}

static string toLowerCopy(string s)
{
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c)
              { return (char)tolower(c); });
    return s;
}

int main()
{
    vector<Corredor> corredores;
    unordered_map<string, vector<double>> tempos;

    int opcao;

    do
    {
        cout << "\n COMPETICAO DE CORRIDA \n";
        cout << "1 - Cadastrar corredor\n";
        cout << "2 - Registrar tempo de corrida\n";
        cout << "3 - Relatorio: corredores em ordem alfabetica\n";
        cout << "4 - Relatorio: tempo medio das corridas\n";
        cout << "5 - Relatorio: melhor tempo (corredor)\n";
        cout << "0 - Sair\n";
        cout << "Escolha uma opcao: ";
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
            string nome = lerLinhaNaoVazia("Digite o nome do corredor: ");

            auto it = find_if(corredores.begin(), corredores.end(),
                              [&](const Corredor &c)
                              {
                                  return toLowerCopy(c.nome) == toLowerCopy(nome);
                              });

            if (it != corredores.end())
            {
                cout << "Corredor ja cadastrado.\n";
                break;
            }

            corredores.push_back({nome});
            tempos[nome];
            cout << "Corredor cadastrado com sucesso.\n";
            break;
        }

        case 2:
        {
            if (corredores.empty())
            {
                cout << "Nenhum corredor cadastrado. Cadastre primeiro.\n";
                break;
            }

            string nome = lerLinhaNaoVazia("Digite o nome do corredor para registrar tempo: ");

            auto it = find_if(corredores.begin(), corredores.end(),
                              [&](const Corredor &c)
                              {
                                  return toLowerCopy(c.nome) == toLowerCopy(nome);
                              });

            if (it == corredores.end())
            {
                cout << "Corredor nao encontrado.\n";
                break;
            }

            double tempo = lerTempoSegundos("Digite o tempo em segundos: ");

            tempos[it->nome].push_back(tempo);

            cout << "Tempo registrado com sucesso.\n";
            break;
        }

        case 3:
        {
            if (corredores.empty())
            {
                cout << "Nenhum corredor cadastrado.\n";
                break;
            }

            vector<string> nomes;
            nomes.reserve(corredores.size());
            transform(corredores.begin(), corredores.end(), back_inserter(nomes),
                      [](const Corredor &c)
                      { return c.nome; });

            sort(nomes.begin(), nomes.end(),
                 [](const string &a, const string &b)
                 {
                     return toLowerCopy(a) < toLowerCopy(b);
                 });

            cout << "\n--- Corredores em ordem alfabetica ---\n";
            for_each(nomes.begin(), nomes.end(), [](const string &n)
                     { cout << n << "\n"; });
            break;
        }

        case 4:
        {
            vector<double> todosTempos;

            for (const auto &par : tempos)
            {
                const auto &lista = par.second;
                todosTempos.insert(todosTempos.end(), lista.begin(), lista.end());
            }

            if (todosTempos.empty())
            {
                cout << "Nao ha tempos registrados.\n";
                break;
            }

            double soma = accumulate(todosTempos.begin(), todosTempos.end(), 0.0);
            double media = soma / (double)todosTempos.size();

            cout << "\n Relatorio: tempo medio \n";
            cout << "Quantidade de tempos: " << todosTempos.size() << "\n";
            cout << "Tempo medio (s): " << media << "\n";
            break;
        }

        case 5:
        {
            if (tempos.empty())
            {
                cout << "Nenhum corredor cadastrado.\n";
                break;
            }

            string melhorCorredor = "";
            double melhorTempo = numeric_limits<double>::infinity();
            bool encontrou = false;

            for (const auto &par : tempos)
            {
                const string &nome = par.first;
                const vector<double> &lista = par.second;

                if (lista.empty())
                    continue;

                auto itMin = min_element(lista.begin(), lista.end());
                if (*itMin < melhorTempo)
                {
                    melhorTempo = *itMin;
                    melhorCorredor = nome;
                    encontrou = true;
                }
            }

            if (!encontrou)
            {
                cout << "Nao ha tempos registrados.\n";
                break;
            }

            cout << "\n Relatorio: melhor tempo \n";
            cout << "Corredor: " << melhorCorredor << "\n";
            cout << "Melhor tempo (s): " << melhorTempo << "\n";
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
