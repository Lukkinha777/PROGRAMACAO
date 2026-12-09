/*1 - Peça ao utilizador 2 números
2 - Crie uma função que receba esses números
3 - Nessa função crie uma Lista onde irá guardar nessa lista todos os números entre o número 1 e o número 2 dados pelo utilizador, por ex: se o utilizador der 3 e 6, irá colocar na lista: 3, 4, 5, 6
4 - Depois de colocar na lista, percorra a lista e apanhe os números intermitentes , ora sim, ora não, ou seja, --
4 - Continuando o exemplo em cima, irá olhar para o 3 e 5 , não olhando para o 4 e 6, de relembrar que coloquei 3 e 6 inicialmente. Com esses números vais somar e ter uma soma de todos os números intermitentes.
5 - Ainda na função, irá devolver/retornar a soma efetuada, e na main, mostra a Soma realizada.*/

#include <iostream>
#include <list>
using namespace std;


int guardar_numero (int n1, int n2){

    list <int> numeros;
    int resultado = 0;

    for (int i = n1; i <= n2; i++) {
      numeros.push_back(i);
      i+=1;
     resultado += (i-1);
     if (i < 0 ){
        //numero negativo
        cout << " ";
     }
    }
        
    for (int num : numeros) {
        cout << num << " ";
    } 
    cout << "\n";
       

    return resultado;
}
int main (){
     int n1, n2;

    cout << "me diga o primeiro numero: ";
    cin >> n1;

    cout << "me diga o segundo numero: ";
    cin >> n2;

  cout << guardar_numero(n1, n2) << endl;

    return 0;
}
