#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

namespace RH
{

    struct Funcionario
    {
        int id;
        string nome;
        string setor;
    };

    vector<Funcionario> funcionarios;
    int proximoId = 1;

    void cadastrarFuncionario()
    {
        Funcionario f;
        f.id = proximoId++;

        cout << "\n Cadastro de Funcionario \n";
        cout << "Nome: ";
        getline(cin, f.nome);

        cout << "Setor: ";
        getline(cin, f.setor);

        funcionarios.push_back(f);
        cout << "Funcionario cadastrado com sucesso! (ID: " << f.id << ")\n";
    }

    int totalFuncionarios()
    {
        return (int)funcionarios.size();
    }

    void listarFuncionarios()
    {
        cout << "\n Lista de Funcionarios \n";
        if (funcionarios.empty())
        {
            cout << "Nenhum funcionario cadastrado.\n";
            return;
        }

        for (const auto &f : funcionarios)
        {
            cout << "ID: " << f.id << " | Nome: " << f.nome << " | Setor: " << f.setor << "\n";
        }
    }
}

namespace Financas
{

    vector<double> vendas;

    void cadastrarVenda()
    {
        double valor;

        cout << "\n Cadastro de Venda \n";
        cout << "Digite o valor da venda: ";
        cin >> valor;

        while (cin.fail() || valor < 0)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Valor invalido. Digite um valor >= 0: ";
            cin >> valor;
        }

        vendas.push_back(valor);
        cout << "Venda cadastrada com sucesso!\n";
    }

    double totalVendas()
    {
        double soma = 0.0;
        for (double v : vendas)
            soma += v;
        return soma;
    }

    int totalRegistrosVendas()
    {
        return (int)vendas.size();
    }
}

namespace Gestao
{

    void limparEntradaLinha()
    {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void mostrarMenu()
    {
        cout << "\n SISTEMA EMPRESARIAL \n";
        cout << "1 - Cadastrar Funcionario (RH)\n";
        cout << "2 - Listar Funcionarios (RH)\n";
        cout << "3 - Cadastrar Venda (Finanças)\n";
        cout << "4 - Relatorio: Total de Funcionarios\n";
        cout << "5 - Relatorio: Total de Vendas\n";
        cout << "0 - Sair\n";
        cout << "Escolha uma opcao: ";
    }

    void relatorioFuncionarios()
    {
        cout << "\n Relatorio de Funcionarios \n";
        cout << "Total de funcionarios cadastrados: " << RH::totalFuncionarios() << "\n";
    }

    void relatorioVendas()
    {
        cout << "\n Relatorio de Vendas \n";
        cout << "Quantidade de vendas registradas: " << Financas::totalRegistrosVendas() << "\n";
        cout << "Total de vendas (R$): " << Financas::totalVendas() << "\n";
    }

    void executar()
    {
        int opcao;

        do
        {
            mostrarMenu();
            cin >> opcao;

            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Opcao invalida!\n";
                continue;
            }

            switch (opcao)
            {
            case 1:
                limparEntradaLinha();
                RH::cadastrarFuncionario();
                break;

            case 2:
                RH::listarFuncionarios();
                break;

            case 3:
                Financas::cadastrarVenda();
                break;

            case 4:
                relatorioFuncionarios();
                break;

            case 5:
                relatorioVendas();
                break;

            case 0:
                cout << "Encerrando o sistema...\n";
                break;

            default:
                cout << "Opcao invalida!\n";
                break;
            }

        } while (opcao != 0);
    }
}

int main()
{
    Gestao::executar();
    return 0;
}
