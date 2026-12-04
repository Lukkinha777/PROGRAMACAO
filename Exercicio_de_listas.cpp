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
        
    for (int num : numeros) {
        resultado *= num;
    } 
    if (num == 0) {
        resultado = 0;
    }
    if (num < 0 ){
        resultado *= num;
}


    cout << "\nO resultado da: " << resultado << endl;

    return 0;
}

