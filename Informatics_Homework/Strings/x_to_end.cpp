#include <iostream>
#include <clocale>
#include <string>
using namespace std;

int main(){
    setlocale(LC_ALL, ".UTF8");

    string a;
    cout << "Введите слово: ";
    cin >> a;

    if(size(a) > 5){
        a[0] = 'X';
    } else{
        a[size(a) - 1] = 'X';
    }

    cout << "Результат: ";
    for(int i = size(a) - 1; i >= 0; i--){
        cout << a[i];
    }

    return 0;
}