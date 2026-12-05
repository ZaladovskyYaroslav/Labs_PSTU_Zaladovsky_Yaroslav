#include <iostream>
#include <clocale>
#include <iomanip>
using namespace std;

int main(){ 
    setlocale(LC_ALL, ".UTF8");
    srand(time(NULL));
    int n;
    cout << "Введите размер матрицы: ";
    cin >> n;
    while(n <= 0 || n % 2 == 0){
        cout << "n должно быть нечётным положительным\n";
        cin >> n;
    }

    int a[n][n] = {};

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            a[i][j] = rand() % 101;
        } 
    }

    cout << '\n';

    cout << "Исходная матрица: " << '\n';
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cout << right << setw(3) << a[i][j] << " ";
        }
        cout << '\n';
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            a[i][j] = 0;
        }
    }

    int k = n / 2;
    int t = n - 2;

    for(int i = 0; i < n; i++){
        if(i <= k){
            a[i][k - i] = 1;
            a[i][k + i] = 1;
        } 
        else{
            a[i][i - k] = 1;
            a[i][t] = 1;
            t--;
        }
    }

    cout << "Изменённая матрица: " << endl;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cout << right << setw(3) << a[i][j] << " ";
        }
        cout << '\n';
    }

    return 0;
}