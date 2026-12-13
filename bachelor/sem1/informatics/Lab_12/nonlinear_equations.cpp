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

// Метод половинного деления
double half_division(double (*f)(double), double a, double b, double eps){
    while(abs(a - b) > eps){
        double c = (a + b) / 2.0;
        if(f(a) * f(c) > 0) a = c;
        else b = c;
    }
    return (a + b) / 2.0;
}

// Метод итераций
double iterations(double (*f)(double), double x0, double eps){
    double x = f(x0);
    double next = f(x);
    while(abs(next - x) > eps){
        x = next;
        next = f(x);
    }
    return next;
}

// Метод Ньютона
double Newton(double (*f)(double), double (*df)(double), double x0, double eps){
    double x = x0;
    double next = x - f(x) / df(x);

    while(abs(next - x) > eps){
        x = next;
        next = x - f(x) / df(x);
    }
    return next;
}


int main(){
    setlocale(LC_ALL, ".UTF8");

    double a = 0.0;
    double b = 1.0;
    double eps = 0.0001;

    double answer1 = half_division(uravn, a, b, eps);
    double answer2 = iterations(preob_uravn, b, eps);
    double answer3 = Newton(uravn, d_uravn, b, eps);

    cout << fixed << setprecision(4) << "При решении уравнения методом половинного деления корень равен: " << answer1 << '\n';
    cout << fixed << setprecision(4) << "При решении уравнения методом итераций корень равен: " << answer2 << '\n';
    cout << fixed << setprecision(4) << "При решении уравнения методом Ньютона корень равен: " << answer3;

    return 0;
}