#include <iostream>
#include <cmath>

// Исходное уравнение:
// 3*sin(sqrt(x)) + 0.35*x - 3.8 = 0

double f(double x) {
    return 3 * std::sin(std::sqrt(x)) + 0.35 * x - 3.8;
}

// Функция передаётся в метод через указатель.
double bisectionMethod(double (*func)(double), double a, double b, double eps) {
    double x;
    int n = 0;

    if (func(a) * func(b) > 0) {
        std::cout << "На концах отрезка функция имеет одинаковые знаки.\n";
        return -1;
    }

    while (b - a > eps) {
        n++;
        x = (a + b) / 2;

        std::cout << "Шаг " << n << ":\n";
        std::cout << "a = " << a << "   b = " << b << "\n";
        std::cout << "x = (a + b) / 2 = " << x << "\n";
        std::cout << "f(x) = " << func(x) << "\n";

        if (func(x) == 0) {
            return x;
        }

        if (func(a) * func(x) < 0) {
            b = x;
        } else {
            a = x;
        }

        std::cout << "Новый отрезок: [" << a << "; " << b << "]\n\n";
    }

    x = (a + b) / 2;
    std::cout << "Количество шагов: " << n << "\n";
    return x;
}

int main() {
    setlocale(LC_ALL, "ru");
    double a = 2;
    double b = 3;
    double eps = 0.00001;

    std::cout << "Метод половинного деления\n";
    std::cout << "Уравнение: 3*sin(sqrt(x)) + 0.35*x - 3.8 = 0\n";
    std::cout << "Начальный отрезок: [" << a << "; " << b << "]\n";
    std::cout << "Точность: " << eps << "\n\n";

    // Передаём функцию f в метод как указатель.
    double answer = bisectionMethod(f, a, b, eps);

    if (answer != -1) {
        std::cout << "\nРезультат:\n";
        std::cout << "Корень x = " << answer << "\n";
        std::cout << "f(x) = " << f(answer) << "\n";
        std::cout << "Справочное значение: 2.2985\n";
    }

    return 0;
}
