#include <iostream>
using namespace std;

int fibonacci(int n)
{
    if (n == 0)
        return 0;
    else if (n == 1)
        return 1;
    else
        return fibonacci(n - 1) + fibonacci(n - 2);
}

int main()
{
    int n;

    cout << "Digite o valor de n: ";
    cin >> n;

    if (n < 0)
    {
        cout << "Erro: n deve ser maior ou igual a 0.\n";
        return 0;
    }

    int resultado = fibonacci(n);

    cout << "O " << n << " numero da sequencia de Fibonacci = "
         << resultado << endl;

    return 0;
}
