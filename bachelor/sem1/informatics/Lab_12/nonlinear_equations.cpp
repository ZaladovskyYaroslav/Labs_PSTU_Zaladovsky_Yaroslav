#include <iostream>
#include <clocale>
#include <cmath>
#include <iomanip>
using namespace std;

// Функция
double uravn(double x){
    return exp(x) - exp(-x) - 2;
}

// Преобразованная функция ф(х)
double preob_uravn(double x){
    return log(exp(-x) + 2);
}

// Производная функции
double d_uravn(double x){
    return exp(x) + exp(-x);
}

// Метод итераций
double iterations(double (*phi)(double), double (*f)(double), double x0, double eps){
    cout << "Метод итераций:" << '\n';
    double x = phi(x0);
    double next = phi(x);
    cout << "x = " << next << "; F(x) = " << f(next) << '\n';
    while(abs(next - x) > eps){
        x = next;
        next = phi(x);
        cout << "x = " << next << "; F(x) = " << f(next) << '\n';
    }
    cout << '\n';
    return next;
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

// Метод половинного деления
double half_division(double (*f)(double), double a, double b, double eps){
    cout << "Метод половинного деления:" << '\n';
    while(abs(a - b) > eps){
        double c = (a + b) / 2.0;
        cout << "x = " << c << "; F(x) = " << f(c) << '\n';
        if(f(a) * f(c) > 0) a = c;
        else b = c;
    }
    cout << '\n';
    return (a + b) / 2.0;
}

int main(){
    setlocale(LC_ALL, ".UTF8");
    cout << fixed << setprecision(6);

    double a = 0.0;
    double b = 1.0;
    double eps = 0.0001;

    double answer1 = half_division(uravn, a, b, eps);
    double answer2 = iterations(preob_uravn, uravn, b, eps);
    double answer3 = Newton(uravn, d_uravn, b, eps);

    cout << "Результаты:" << '\n';
    cout << "Метод половинного деления: " << answer1 << '\n';
    cout << "Метод итераций: " << answer2 << '\n';
    cout << "Метод Ньютона: " << answer3 << '\n';
    cout << "Точное значение корня: " << 0.881400 << '\n';

    return 0;
}