#include <iostream>
#include <string>
#include <cstring>
#include <fstream>
#include <limits>
#include <random>
#include <ctime>

using namespace std;

static int randomInt(int a, int b)
{
    static mt19937 rng((unsigned)time(nullptr));
    uniform_int_distribution<int> dist(a, b);
    return dist(rng);
}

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
        cout << "Entrada invalida.\n";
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
        cout << "Entrada invalida.\n";
    }
}

struct DadosJogador
{
    char nome[32];
    int hp;
    int ataqueMin;
    int ataqueMax;
};

struct DadosMonstro
{
    char nome[32];
    int hp;
    int ataqueMin;
    int ataqueMax;
};

struct SaveGame
{
    int versao = 1;
    DadosJogador jogador;
    DadosMonstro monstro;
};

static void copiarParaCharArray(char dest[], size_t tam, const string &s)
{
    std::memset(dest, 0, tam);
    std::strncpy(dest, s.c_str(), tam - 1);
}

static string charArrayParaString(const char src[], size_t tam)
{
    size_t i = 0;
    while (i < tam && src[i] != '\0')
        i++;
    return string(src, src + i);
}

static bool salvarPartida(const string &arquivo, const SaveGame &save)
{
    ofstream out(arquivo, ios::binary);
    if (!out)
        return false;

    out.write(reinterpret_cast<const char *>(&save), sizeof(SaveGame));
    return (bool)out;
}

static bool carregarPartida(const string &arquivo, SaveGame &save)
{
    ifstream in(arquivo, ios::binary);
    if (!in)
        return false;

    in.read(reinterpret_cast<char *>(&save), sizeof(SaveGame));
    if (!in)
        return false;

    if (save.versao != 1)
        return false;

    return true;
}

static void mostrarStatus(const SaveGame &s)
{
    cout << "\n Status \n";
    cout << "Jogador: " << charArrayParaString(s.jogador.nome, sizeof(s.jogador.nome))
         << " | HP: " << s.jogador.hp << "\n";
    cout << "Monstro: " << charArrayParaString(s.monstro.nome, sizeof(s.monstro.nome))
         << " | HP: " << s.monstro.hp << "\n";
}

static SaveGame criarNovoJogo()
{
    SaveGame s;

    cout << "\n Criar personagem \n";
    string nomeJogador = lerLinhaNaoVazia("Digite o nome do jogador: ");

    int hpJog = lerIntMin("Digite o HP inicial do jogador (>= 1): ", 1);
    int atkMinJ = lerIntMin("Ataque minimo do jogador (>= 1): ", 1);
    int atkMaxJ = lerIntMin("Ataque maximo do jogador (>= ataque minimo): ", atkMinJ);

    cout << "\n Criar monstro \n";
    string nomeMonstro = lerLinhaNaoVazia("Digite o nome do monstro: ");

    int hpMon = lerIntMin("Digite o HP inicial do monstro (>= 1): ", 1);
    int atkMinM = lerIntMin("Ataque minimo do monstro (>= 1): ", 1);
    int atkMaxM = lerIntMin("Ataque maximo do monstro (>= ataque minimo): ", atkMinM);

    copiarParaCharArray(s.jogador.nome, sizeof(s.jogador.nome), nomeJogador);
    s.jogador.hp = hpJog;
    s.jogador.ataqueMin = atkMinJ;
    s.jogador.ataqueMax = atkMaxJ;

    copiarParaCharArray(s.monstro.nome, sizeof(s.monstro.nome), nomeMonstro);
    s.monstro.hp = hpMon;
    s.monstro.ataqueMin = atkMinM;
    s.monstro.ataqueMax = atkMaxM;

    return s;
}

static void jogar(SaveGame &s, const string &arquivoSave)
{
    while (s.jogador.hp > 0 && s.monstro.hp > 0)
    {
        mostrarStatus(s);

        cout << "\nSeu turno. Escolha uma opcao:\n";
        cout << "1 - Atacar\n";
        cout << "2 - Salvar partida\n";
        cout << "0 - Sair para o menu (sem salvar)\n";

        int op = lerIntMin("Opcao: ", 0);

        if (op == 2)
        {
            if (salvarPartida(arquivoSave, s))
            {
                cout << "Partida salva com sucesso.\n";
            }
            else
            {
                cout << "Erro ao salvar partida.\n";
            }
            continue;
        }

        if (op == 0)
        {
            cout << "Saindo para o menu...\n";
            return;
        }

        int danoJog = randomInt(s.jogador.ataqueMin, s.jogador.ataqueMax);
        s.monstro.hp -= danoJog;
        cout << "Voce atacou e causou " << danoJog << " de dano.\n";

        if (s.monstro.hp <= 0)
        {
            cout << "\nVoce venceu! O monstro foi derrotado.\n";
            break;
        }

        int danoMon = randomInt(s.monstro.ataqueMin, s.monstro.ataqueMax);
        s.jogador.hp -= danoMon;
        cout << "O monstro atacou e causou " << danoMon << " de dano.\n";

        if (s.jogador.hp <= 0)
        {
            cout << "\nVoce perdeu! Seu personagem foi derrotado.\n";
            break;
        }
    }

    cout << "\nFim do jogo.\n";
}

static void menu()
{
    const string arquivoSave = "savegame.bin";

    while (true)
    {
        cout << "\n JOGO COM SAVE \n";
        cout << "1 - Novo jogo\n";
        cout << "2 - Carregar jogo\n";
        cout << "0 - Sair\n";
        cout << "Escolha uma opcao: ";

        int op;
        cin >> op;

        if (cin.fail())
        {
            cout << "Opcao invalida.\n";
            limparEntrada();
            continue;
        }
        limparEntrada();

        if (op == 0)
        {
            cout << "Encerrando...\n";
            return;
        }

        if (op == 1)
        {
            SaveGame s = criarNovoJogo();
            jogar(s, arquivoSave);
        }
        else if (op == 2)
        {
            SaveGame s;
            if (carregarPartida(arquivoSave, s))
            {
                cout << "Partida carregada com sucesso.\n";
                jogar(s, arquivoSave);
            }
            else
            {
                cout << "Nao foi possivel carregar a partida.\n";
                cout << "Verifique se o arquivo existe e se nao esta corrompido.\n";
            }
        }
        else
        {
            cout << "Opcao invalida.\n";
        }
    }
}

int main()
{
    menu();
    return 0;
}
