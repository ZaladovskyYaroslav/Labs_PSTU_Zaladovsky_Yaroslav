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

// Метод итераций
double iterations(double (*phi)(double), double (*f)(double), double x0, double eps){
    cout << "Метод итераций:" << '\n';
    double x = x0;
    cout << "x = " << x << "; F(x) = " << phi(x) << '\n';
    double next = phi(phi(x));
    cout << "x = " << next << "; F(x) = " << f(next) << '\n';
    while(abs(next - x) > eps){
        x = next;
        next = phi(x);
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

    double answer = iterations(preob_uravn, uravn, b, eps);

    cout << "Результаты:" << '\n';
    cout << "Значение найденного корня: " << answer << '\n';
    cout << "Точное значение корня: " << 0.881400 << '\n';

    return 0;
}