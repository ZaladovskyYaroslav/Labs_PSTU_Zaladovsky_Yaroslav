#include <iostream>
#include <clocale>
#include <cmath>
#include <iomanip>
using namespace std;

// Функция
double uravn(double x){
    return exp(x) - exp(-x) - 2;
}

// Метод половинного деления
double half_division(double (*f)(double), double a, double b, double eps){
    cout << "Метод половинного деления:" << '\n';
    double c = (a + b) / 2.0;
    while(abs(a - b) > eps){
        cout << "x = " << c << "; F(x) = " << f(c) << '\n';
        if(f(a) * f(c) > 0) a = c;
        else b = c;
        c = (a + b) / 2.0;
    }
    cout << "x = " << c << "; F(x) = " << f(c) << '\n';
    cout << '\n';
    return c;
}

int main(){
    setlocale(LC_ALL, ".UTF8");
    cout << fixed << setprecision(6);

    double a = 0.0;
    double b = 1.0;
    double eps = 0.0001;

    double answer = half_division(uravn, a, b, eps);

    cout << "Результаты:" << '\n';
    cout << "Значение найденного корня: " << answer << '\n';
    cout << "Точное значение корня: " << 0.881400 << '\n';

    return 0;
}