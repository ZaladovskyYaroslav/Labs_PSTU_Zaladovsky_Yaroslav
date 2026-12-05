#include <iostream>
#include <iomanip>
#include <clocale>
using namespace std;

int main(){
    setlocale(LC_ALL, ".UTF8");
    srand(time(NULL));
    int n;
    cout << "Введите размер матрицы: ";
    cin >> n;
    while(n <= 0){
        cout << "n должно быть положительным\n";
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
            a[i][j] = 1;
        }
    }

    int r = n - 2;

    for(int i = 0; i < n / 2; i++){
        for(int k = i + 1; k <= r; k++){
            a[i][k] = 0;
        }
        r -= 1;
    }

    cout << '\n';

    cout << "Изменённая матрица: \n";
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cout << right << setw(3) << a[i][j] << " ";
        }
        cout << '\n';
    }

    return 0;
}