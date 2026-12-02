#include <iostream>
#include <list>
using namespace std;

int main() {

    list <int> numeros;
    int num;
    int resultado = 1;

    cout << "Digite um numero: ";
    cin >> num;
for (int i = 1; i <= num; i++) {
      numeros.push_back(i);
}
        
for (int numero : numeros) {
     resultado *= numero;
} 
    cout << "\nO resultado da:  " << resultado;

    return 0;
}

