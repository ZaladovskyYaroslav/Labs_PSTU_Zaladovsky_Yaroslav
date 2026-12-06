#include <iostream>
#include <clocale>
using namespace std;

const int n = 8;
int a[n][n] = {};
int attempt = 0;

void show(){
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cout << (a[i][j] ? "! " : "# ");
        }
        cout << '\n';
    }
}

bool check(int row, int col){
    for(int i = 0; i < row; i++){
        if(a[i][col]) return false;
    }

    for(int i = 1; row - i >= 0 && col - i >= 0; i++){
        if(a[row - i][col - i]) return false;
    }

    for(int i = 1; row - i >= 0 && col + i < n; i++){
        if(a[row - i][col + i]) return false;
    }

    return true;
}

void game(int row){
    if(row == n){
        cout << "Размещение №" << ++attempt << '\n' << '\n';
        show();
        cout << '\n';
        return;
    }

    for(int col = 0; col < n; col++){
        if(check(row, col)){
            a[row][col] = 1;
            game(row + 1);
            a[row][col] = 0;
        }
    }
}


int main(){
    setlocale(LC_ALL, ".UTF8");

    game(0);
    return 0;
}