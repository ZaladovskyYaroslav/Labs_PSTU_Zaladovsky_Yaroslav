#include <iostream>
#include <clocale>
using namespace std;

int main(){
    setlocale(LC_ALL, ".UTF8");

    char a;
    cout << "Введите символ: ";
    cin >> a;

    if(a >= '0' && a <= '9') cout << "Это цифра!" << endl;
    else if((a >= 'a' && a <= 'z') || (a >= 'A' && a <= 'Z')) cout << "Это буква!" << endl;
    else cout << "Это спецсимвол!" << endl;
    
    return 0;
}