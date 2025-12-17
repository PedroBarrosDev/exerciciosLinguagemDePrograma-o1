#include <iostream>
#include <string>
#include <memory>
#include <algorithm>
#include <random>
#include <ctime>
#include <limits>

using namespace std;

static int arredondaCimaPercentual(int total, double p)
{
    int v = (int)(total * p);
    if ((double)v < total * p)
        v++;
    return max(1, v);
}

static int lerIntFaixa(const string &msg, int a, int b)
{
    int x;
    while (true)
    {
        cout << msg;
        cin >> x;
        if (!cin.fail() && x >= a && x <= b)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Entrada invalida.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

static int randomInt(int a, int b)
{
    static mt19937 rng((unsigned)time(nullptr));
    uniform_int_distribution<int> dist(a, b);
    return dist(rng);
}

class Personagem
{
protected:
    string nomeClasse;
    int hpMax;
    int mpMax;
    int hp;
    int mp;

public:
    Personagem(string classe, int hpMax, int mpMax)
        : nomeClasse(classe), hpMax(hpMax), mpMax(mpMax), hp(hpMax), mp(mpMax) {}

    virtual ~Personagem() {}

    const string &getClasse() const { return nomeClasse; }
    int getHP() const { return hp; }
    int getMP() const { return mp; }
    int getHPMax() const { return hpMax; }
    int getMPMax() const { return mpMax; }

    bool estaVivo() const { return hp > 0; }

    void recuperarPorTurno()
    {
        int recHP = arredondaCimaPercentual(hpMax, 0.10);
        int recMP = arredondaCimaPercentual(mpMax, 0.10);
        hp = min(hpMax, hp + recHP);
        mp = min(mpMax, mp + recMP);
    }

    void receberDano(int dano)
    {
        hp -= max(0, dano);
    }

    int custoEspecial() const
    {
        return arredondaCimaPercentual(mpMax, 0.15);
    }

    bool podeEspecial() const
    {
        return mp >= custoEspecial();
    }

    void gastarMP(int valor)
    {
        mp = max(0, mp - max(0, valor));
    }

    virtual int ataqueSimples() const = 0;
    virtual int ataqueEspecial() const = 0;
};

class Guerreiro : public Personagem
{
public:
    Guerreiro() : Personagem("Guerreiro", 160, 60) {}

    int ataqueSimples() const override
    {
        return randomInt(18, 28);
    }

    int ataqueEspecial() const override
    {
        return randomInt(35, 50);
    }
};

class Mago : public Personagem
{
public:
    Mago() : Personagem("Mago", 110, 120) {}

    int ataqueSimples() const override
    {
        return randomInt(14, 30);
    }

    int ataqueEspecial() const override
    {
        return randomInt(45, 70);
    }
};

class Arqueiro : public Personagem
{
public:
    Arqueiro() : Personagem("Arqueiro", 130, 90) {}

    int ataqueSimples() const override
    {
        return randomInt(16, 26);
    }

    int ataqueEspecial() const override
    {
        int base = randomInt(28, 42);
        int crit = randomInt(1, 100);
        if (crit <= 25)
            base += randomInt(18, 30);
        return base;
    }
};

static unique_ptr<Personagem> criarPersonagem(int opcao)
{
    switch (opcao)
    {
    case 1:
        return make_unique<Guerreiro>();
    case 2:
        return make_unique<Mago>();
    case 3:
        return make_unique<Arqueiro>();
    default:
        return make_unique<Guerreiro>();
    }
}

static void mostrarStatus(const Personagem &p, const string &dono)
{
    cout << dono << " - Classe: " << p.getClasse()
         << " | HP: " << p.getHP() << "/" << p.getHPMax()
         << " | MP: " << p.getMP() << "/" << p.getMPMax()
         << "\n";
}

int main()
{
    cout << " JOGO \n";
    cout << "Escolha seu personagem:\n";
    cout << "1 - Guerreiro\n";
    cout << "2 - Mago\n";
    cout << "3 - Arqueiro\n";

    int escolha = lerIntFaixa("Opcao: ", 1, 3);
    auto jogador = criarPersonagem(escolha);

    int escolhaInimigo = randomInt(1, 3);
    auto inimigo = criarPersonagem(escolhaInimigo);

    cout << "\nVoce escolheu: " << jogador->getClasse() << "\n";
    cout << "Inimigo escolhido: " << inimigo->getClasse() << "\n";

    bool turnoJogador = true;

    while (jogador->estaVivo() && inimigo->estaVivo())
    {
        cout << "\n-----------------------------\n";
        mostrarStatus(*jogador, "Jogador");
        mostrarStatus(*inimigo, "Inimigo");
        cout << "-----------------------------\n";

        Personagem *atacante = turnoJogador ? jogador.get() : inimigo.get();
        Personagem *defensor = turnoJogador ? inimigo.get() : jogador.get();

        atacante->recuperarPorTurno();

        if (turnoJogador)
        {
            cout << "\nSeu turno (" << atacante->getClasse() << ")\n";
            cout << "1 - Ataque simples\n";
            cout << "2 - Ataque especial (custo MP: " << atacante->custoEspecial() << ")\n";
            int tipo = lerIntFaixa("Escolha o ataque: ", 1, 2);

            int dano = 0;
            if (tipo == 2)
            {
                if (!atacante->podeEspecial())
                {
                    cout << "MP insuficiente. Usando ataque simples.\n";
                    dano = atacante->ataqueSimples();
                }
                else
                {
                    atacante->gastarMP(atacante->custoEspecial());
                    dano = atacante->ataqueEspecial();
                }
            }
            else
            {
                dano = atacante->ataqueSimples();
            }

            defensor->receberDano(dano);
            cout << "Voce causou " << dano << " de dano.\n";
        }
        else
        {
            cout << "\nTurno do inimigo (" << atacante->getClasse() << ")\n";
            int escolhaIA = randomInt(1, 100);
            bool querEspecial = (escolhaIA <= 50);

            int dano = 0;
            if (querEspecial && atacante->podeEspecial())
            {
                atacante->gastarMP(atacante->custoEspecial());
                dano = atacante->ataqueEspecial();
                cout << "Inimigo usou ataque especial.\n";
            }
            else
            {
                dano = atacante->ataqueSimples();
                cout << "Inimigo usou ataque simples.\n";
            }

            defensor->receberDano(dano);
            cout << "Inimigo causou " << dano << " de dano.\n";
        }

        if (!defensor->estaVivo())
        {
            cout << "\n=============================\n";
            if (turnoJogador)
                cout << "Voce venceu!\n";
            else
                cout << "Voce perdeu!\n";
            cout << "=============================\n";
            break;
        }

        turnoJogador = !turnoJogador;
    }

    return 0;
}
