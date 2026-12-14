#include <iostream>
#include <clocale>
#include <cmath>
#include <iomanip>
using namespace std;

// Функция
double uravn(double x){
    return exp(x) - exp(-x) - 2;
}

// Производная функции
double d_uravn(double x){
    return exp(x) + exp(-x);
}

// Метод Ньютона
double Newton(double (*f)(double), double (*df)(double), double x0, double eps){
    cout << "Метод Ньютона:" << '\n';
    double x = x0;
    double next = x - f(x) / df(x);
    cout << "x = " << next << "; F(x) = " << f(next) << '\n';
    while(abs(next - x) > eps){
        x = next;
        next = x - f(x) / df(x);
        cout << "x = " << next << "; F(x) = " << f(next) << '\n';
    }
    cout << '\n';
    return next;
}


int main(){
    setlocale(LC_ALL, ".UTF8");
    cout << fixed << setprecision(6);

    double a = 0.0;
    double b = 1.0;
    double eps = 0.0001;

    double answer = Newton(uravn, d_uravn, b, eps);

    cout << "Результаты:" << '\n';
    cout << "Значение найденного корня: " << answer << '\n';
    cout << "Точное значение корня: " << 0.881400 << '\n';

    return 0;
}