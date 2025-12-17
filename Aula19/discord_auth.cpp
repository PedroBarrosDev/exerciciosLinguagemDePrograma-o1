#include <iostream>
#include <string>
#include <memory>
#include <limits>

using namespace std;

class Autenticacao
{
public:
    virtual ~Autenticacao() {}

    void autenticar()
    {
        coletarDados();

        if (validarDados())
        {
            iniciarSessao();
        }
        else
        {
            cout << "Autenticacao falhou.\n";
        }
    }

protected:
    virtual void coletarDados() = 0;
    virtual bool validarDados() = 0;

    virtual void iniciarSessao()
    {
        cout << "Sessao iniciada com sucesso.\n";
    }
};

class LoginSenha : public Autenticacao
{
private:
    string login;
    string senha;

protected:
    void coletarDados() override
    {
        cout << "\n--- Login e senha ---\n";
        cout << "Digite o login: ";
        getline(cin, login);

        cout << "Digite a senha: ";
        getline(cin, senha);
    }

    bool validarDados() override
    {
        bool okLogin = (int)login.size() > 4;
        bool okSenha = (int)senha.size() > 8;

        if (!okLogin)
        {
            cout << "Erro: login deve ter mais de 4 letras.\n";
        }
        if (!okSenha)
        {
            cout << "Erro: senha deve ter mais de 8 digitos.\n";
        }
        return okLogin && okSenha;
    }
};

class GoogleAuth : public Autenticacao
{
private:
    string email;

    static bool terminaCom(const string &s, const string &sufixo)
    {
        if (s.size() < sufixo.size())
            return false;
        return s.compare(s.size() - sufixo.size(), sufixo.size(), sufixo) == 0;
    }

protected:
    void coletarDados() override
    {
        cout << "\n--- Google Auth ---\n";
        cout << "Digite o email: ";
        getline(cin, email);
    }

    bool validarDados() override
    {
        if (!terminaCom(email, "@gmail.com"))
        {
            cout << "Erro: email deve terminar com @gmail.com.\n";
            return false;
        }
        return true;
    }
};

class QRCodeAuth : public Autenticacao
{
private:
    string codigo;

protected:
    void coletarDados() override
    {
        cout << "\n--- QR Code Auth ---\n";
        cout << "Digite o codigo QR: ";
        getline(cin, codigo);
    }

    bool validarDados() override
    {
        if (codigo != "QR12345")
        {
            cout << "Erro: codigo QR invalido.\n";
            return false;
        }
        return true;
    }
};

static void limparEntrada()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static int lerOpcao()
{
    int op;
    while (true)
    {
        cout << "\n AUTENTICACAO DISCORD \n";
        cout << "1 - Login e senha\n";
        cout << "2 - Google\n";
        cout << "3 - QR code\n";
        cout << "0 - Sair\n";
        cout << "Escolha uma opcao: ";
        cin >> op;

        if (!cin.fail())
        {
            limparEntrada();
            return op;
        }

        cout << "Opcao invalida.\n";
        limparEntrada();
    }
}

int main()
{
    int opcao;

    do
    {
        opcao = lerOpcao();

        unique_ptr<Autenticacao> auth;

        switch (opcao)
        {
        case 1:
            auth = make_unique<LoginSenha>();
            break;
        case 2:
            auth = make_unique<GoogleAuth>();
            break;
        case 3:
            auth = make_unique<QRCodeAuth>();
            break;
        case 0:
            cout << "Encerrando...\n";
            break;
        default:
            cout << "Opcao invalida.\n";
            break;
        }

        if (auth)
        {
            auth->autenticar();
        }

    } while (opcao != 0);

    return 0;
}
