#include <iostream>
using namespace std;

int main()
{
    int opcao;
    float num1, num2;

    do
    {
        cout << "\n MENU \n";
        cout << "1 - Soma\n";
        cout << "2 - Subtracao\n";
        cout << "3 - Divisao\n";
        cout << "4 - Multiplicacao\n";
        cout << "0 - Sair\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        if (opcao == 0)
        {
            cout << "Programa encerrado.\n";
            break;
        }

        if (opcao < 0 || opcao > 4)
        {
            cout << "Opcao invalida!\n";
            continue;
        }

        cout << "Digite o primeiro numero: ";
        cin >> num1;

        cout << "Digite o segundo numero: ";
        cin >> num2;

        switch (opcao)
        {
        case 1:
            cout << "Resultado da soma: " << num1 + num2 << endl;
            break;

        case 2:
            cout << "Resultado da subtracao: " << num1 - num2 << endl;
            break;

        case 3:
            if (num2 != 0)
                cout << "Resultado da divisao: " << num1 / num2 << endl;
            else
                cout << "Erro: divisao por zero!\n";
            break;

        case 4:
            cout << "Resultado da multiplicacao: " << num1 * num2 << endl;
            break;
        }

    } while (opcao != 0);

    return 0;
}
