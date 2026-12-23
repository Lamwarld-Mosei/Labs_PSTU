#include <iostream>
#include <cmath>

// Исходное уравнение:
// 3*sin(sqrt(x)) + 0.35*x - 3.8 = 0

double f(double x) {
    return 3 * std::sin(std::sqrt(x)) + 0.35 * x - 3.8;
}

// Первая производная исходной функции.
double df(double x) {
    return 3 * std::cos(std::sqrt(x)) / (2 * std::sqrt(x)) + 0.35;
}

// Первый способ: x = phi(x).
double phi1(double x) {
    return (3.8 - 3 * std::sin(std::sqrt(x))) / 0.35;
}

double dphi1(double x) {
    return -3 * std::cos(std::sqrt(x)) / (0.7 * std::sqrt(x));
}

// Первый способ. Исходная функция и функция phi передаются указателями.
void iterationMethod1(double (*func)(double), double (*phi)(double),
                      double (*dphi)(double), double a, double b,
                      double x, double eps) {
    double da = std::fabs(dphi(a));
    double db = std::fabs(dphi(b));
    double L = da > db ? da : db;
    double xNext, delta;
    int n = 0;

    std::cout << "\nПервый способ: x(n+1) = phi(x(n))\n";
    std::cout << "|phi'(a)| = " << da << "   |phi'(b)| = " << db << "\n";
    std::cout << "L (по значениям на концах отрезка) = " << L << "\n";

    if (L >= 1) {
        std::cout << "Условие сходимости не подтверждено: L должно быть меньше 1.\n";
        return;
    }

    while (n < 1000) {
        xNext = phi(x);
        delta = std::fabs(xNext - x);
        n++;

        std::cout << "Шаг " << n << ": x_n = " << x;
        std::cout << "   x_(n+1) = " << xNext;
        std::cout << "   f(x_n) = " << func(x);
        std::cout << "   разность = " << delta << "\n";

        if (delta < eps) {
            std::cout << "Корень первого способа: " << xNext << "\n";
            return;
        }
        x = xNext;
    }

    std::cout << "Первый способ: достигнут предел числа шагов.\n";
}

// Второй способ: x(n+1) = x(n) - lambda*f(x(n)).
// Исходная функция передаётся указателем.
void iterationMethod2(double (*func)(double), double (*derivative)(double),
                      double a, double b, double x, double eps) {
    double lambda = 0.8 * (b - a) / (func(b) - func(a));
    double da = std::fabs(1 - lambda * derivative(a));
    double db = std::fabs(1 - lambda * derivative(b));
    double L = da > db ? da : db;
    double xNext, delta;
    int n = 0;

    std::cout << "\nВторой способ: x(n+1) = x_n - lambda*f(x_n)\n";
    std::cout << "lambda = " << lambda << "\n";
    std::cout << "|phi'(a)| = " << da << "   |phi'(b)| = " << db << "\n";
    std::cout << "L (по значениям на концах отрезка) = " << L << "\n";

    if (L >= 1) {
        std::cout << "Условие сходимости не подтверждено: L должно быть меньше 1.\n";
        return;
    }

    while (n < 1000) {
        xNext = x - lambda * func(x);
        delta = std::fabs(xNext - x);
        n++;

        std::cout << "Шаг " << n << ": x_n = " << x;
        std::cout << "   x_(n+1) = " << xNext;
        std::cout << "   f(x_n) = " << func(x);
        std::cout << "   разность = " << delta << "\n";

        if (delta < eps) {
            std::cout << "Корень второго способа: " << xNext << "\n";
            return;
        }
        x = xNext;
    }

    std::cout << "Второй способ: достигнут предел числа шагов.\n";
}

int main() {
    setlocale(LC_ALL, "ru");
    double a = 2;
    double b = 3;
    double eps = 0.00001;
    double x0 = (a + b) / 2;

    std::cout << "Метод итераций\n";
    std::cout << "Уравнение: 3*sin(sqrt(x)) + 0.35*x - 3.8 = 0\n";
    std::cout << "Начальный отрезок: [" << a << "; " << b << "]\n";
    std::cout << "Точность: " << eps << "\n";

    // В обоих способах передаём f в метод как указатель.
    iterationMethod1(f, phi1, dphi1, a, b, x0, eps);
    iterationMethod2(f, df, a, b, x0, eps);

    std::cout << "\nСправочное значение: 2.2985\n";
    return 0;
}
