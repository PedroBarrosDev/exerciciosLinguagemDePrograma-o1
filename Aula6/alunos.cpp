#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

struct Aluno
{
    int id;
    string nome;
    int idade;
    double nota1;
    double nota2;
    double nota3;
    double mediaFinal2;
    double media3;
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
        cout << "Entrada invalida. Tente novamente.\n";
        limparEntrada();
    }
}

static int lerIntMin(const string &msg, int minVal)
{
    int x;
    while (true)
    {
        x = lerInt(msg);
        if (x >= minVal)
            return x;
        cout << "Valor invalido. Digite um inteiro >= " << minVal << ".\n";
    }
}

static double lerDoubleIntervalo(const string &msg, double minVal, double maxVal)
{
    double x;
    while (true)
    {
        cout << msg;
        cin >> x;
        if (!cin.fail() && x >= minVal && x <= maxVal)
        {
            limparEntrada();
            return x;
        }
        cout << "Valor invalido. Digite um numero entre " << minVal << " e " << maxVal << ".\n";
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

static int encontrarAlunoPorId(const vector<Aluno> &alunos, int id)
{
    for (int i = 0; i < (int)alunos.size(); i++)
    {
        if (alunos[i].id == id)
            return i;
    }
    return -1;
}

static void cadastrarAluno(vector<Aluno> &alunos)
{
    cout << "\n Cadastro de Aluno \n";

    int id = lerIntMin("Digite o id do aluno (>= 0): ", 0);

    if (encontrarAlunoPorId(alunos, id) != -1)
    {
        cout << "Ja existe um aluno com esse id.\n";
        return;
    }

    string nome = lerLinhaNaoVazia("Digite o nome do aluno: ");
    int idade = lerIntMin("Digite a idade do aluno (>= 0): ", 0);

    double n1 = lerDoubleIntervalo("Digite a nota 1 (0 a 10): ", 0.0, 10.0);
    double n2 = lerDoubleIntervalo("Digite a nota 2 (0 a 10): ", 0.0, 10.0);
    double n3 = lerDoubleIntervalo("Digite a nota 3 (0 a 10): ", 0.0, 10.0);

    Aluno a;
    a.id = id;
    a.nome = nome;
    a.idade = idade;
    a.nota1 = n1;
    a.nota2 = n2;
    a.nota3 = n3;

    a.mediaFinal2 = (a.nota1 + a.nota2) / 2.0;

    a.media3 = (a.nota1 + a.nota2 + a.nota3) / 3.0;

    alunos.push_back(a);
    cout << "Aluno cadastrado com sucesso.\n";
}

static void exibirTodos(const vector<Aluno> &alunos)
{
    cout << "\n Alunos cadastrados \n";

    if (alunos.empty())
    {
        cout << "Nenhum aluno cadastrado.\n";
        return;
    }

    cout << fixed << setprecision(2);

    for (const auto &a : alunos)
    {
        cout << "Id: " << a.id << "\n";
        cout << "Nome: " << a.nome << "\n";
        cout << "Idade: " << a.idade << "\n";
        cout << "Notas: " << a.nota1 << ", " << a.nota2 << ", " << a.nota3 << "\n";
        cout << "Media final (2 notas): " << a.mediaFinal2 << "\n";
        cout << "Media (3 notas): " << a.media3 << "\n";
        cout << "-------------------------\n";
    }
}

static void buscarPorId(const vector<Aluno> &alunos)
{
    cout << "\n Buscar aluno por id \n";
    if (alunos.empty())
    {
        cout << "Nenhum aluno cadastrado.\n";
        return;
    }

    int id = lerIntMin("Digite o id para busca (>= 0): ", 0);
    int idx = encontrarAlunoPorId(alunos, id);

    if (idx == -1)
    {
        cout << "Aluno nao encontrado.\n";
        return;
    }

    const Aluno &a = alunos[idx];
    cout << fixed << setprecision(2);

    cout << "Id: " << a.id << "\n";
    cout << "Nome: " << a.nome << "\n";
    cout << "Idade: " << a.idade << "\n";
    cout << "Notas: " << a.nota1 << ", " << a.nota2 << ", " << a.nota3 << "\n";
    cout << "Media final (2 notas): " << a.mediaFinal2 << "\n";
    cout << "Media (3 notas): " << a.media3 << "\n";
}

static void mediaGeralTurma(const vector<Aluno> &alunos)
{
    cout << "\n Media geral da turma \n";
    if (alunos.empty())
    {
        cout << "Nenhum aluno cadastrado.\n";
        return;
    }

    double somaMedia2 = 0.0;
    double somaMedia3 = 0.0;

    for (const auto &a : alunos)
    {
        somaMedia2 += a.mediaFinal2;
        somaMedia3 += a.media3;
    }

    double mediaTurma2 = somaMedia2 / (double)alunos.size();
    double mediaTurma3 = somaMedia3 / (double)alunos.size();

    cout << fixed << setprecision(2);
    cout << "Media geral considerando media final (2 notas): " << mediaTurma2 << "\n";
    cout << "Media geral considerando 3 notas: " << mediaTurma3 << "\n";
}

static void mostrarMenu()
{
    cout << "\n MENU ESCOLAR \n";
    cout << "1 - Cadastrar aluno\n";
    cout << "2 - Exibir todos os alunos\n";
    cout << "3 - Buscar aluno por id\n";
    cout << "4 - Exibir media geral da turma\n";
    cout << "0 - Sair\n";
    cout << "Escolha uma opcao: ";
}

int main()
{
    vector<Aluno> alunos;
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
            cadastrarAluno(alunos);
            break;
        case 2:
            exibirTodos(alunos);
            break;
        case 3:
            buscarPorId(alunos);
            break;
        case 4:
            mediaGeralTurma(alunos);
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
