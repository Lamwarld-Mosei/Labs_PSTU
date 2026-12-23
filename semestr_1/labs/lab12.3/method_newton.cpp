#include <iostream>
#include <cmath>

// Исходное уравнение:
// 3*sin(sqrt(x)) + 0.35*x - 3.8 = 0

double f(double x) {
    return 3 * std::sin(std::sqrt(x)) + 0.35 * x - 3.8;
}

// Первая производная.
double df(double x) {
    return 3 * std::cos(std::sqrt(x)) / (2 * std::sqrt(x)) + 0.35;
}

// Вторая производная.
double ddf(double x) {
    return -3 * std::cos(std::sqrt(x)) / (4 * x * std::sqrt(x))
           - 3 * std::sin(std::sqrt(x)) / (4 * x);
}

// Исходная функция и вторая производная передаются указателями.
double chooseX0(double (*func)(double), double (*secondDerivative)(double),
                double a, double b) {
    if (func(a) * secondDerivative(a) > 0) {
        return a;
    }
    if (func(b) * secondDerivative(b) > 0) {
        return b;
    }
    return (a + b) / 2;
}

// Первый способ: аналитическая производная.
void newtonMethod1(double (*func)(double), double (*derivative)(double),
                   double (*secondDerivative)(double), double a, double b,
                   double eps) {
    double x = chooseX0(func, secondDerivative, a, b);
    double xNext, delta;
    int n = 0;

    std::cout << "\nПервый способ: аналитическая производная\n";
    std::cout << "Начальное приближение x0 = " << x << "\n";
    std::cout << "f(x0)*f''(x0) = " << func(x) * secondDerivative(x) << "\n";

    while (n < 100) {
        if (std::fabs(derivative(x)) < 0.0000000001) {
            std::cout << "Производная слишком близка к нулю.\n";
            return;
        }

        xNext = x - func(x) / derivative(x);
        delta = std::fabs(xNext - x);
        n++;

        std::cout << "Шаг " << n << ": x_n = " << x;
        std::cout << "   f(x_n) = " << func(x);
        std::cout << "   f'(x_n) = " << derivative(x);
        std::cout << "   x_(n+1) = " << xNext;
        std::cout << "   разность = " << delta << "\n";

        if (delta < eps) {
            std::cout << "Корень первым способом: " << xNext << "\n";
            return;
        }
        x = xNext;
    }

    std::cout << "Первый способ: достигнут предел числа шагов.\n";
}

// Численная производная исходной функции (центральная разность).
double numericalDf(double (*func)(double), double x, double h) {
    return (func(x + h) - func(x - h)) / (2 * h);
}

// Второй способ: численное вычисление первой производной.
void newtonMethod2(double (*func)(double), double (*secondDerivative)(double),
                   double a, double b, double eps, double h) {
    double x = chooseX0(func, secondDerivative, a, b);
    double xNext, delta, derivative;
    int n = 0;

    std::cout << "\nВторой способ: численная производная\n";
    std::cout << "Шаг вычисления производной h = " << h << "\n";
    std::cout << "Начальное приближение x0 = " << x << "\n";

    while (n < 100) {
        derivative = numericalDf(func, x, h);

        if (std::fabs(derivative) < 0.0000000001) {
            std::cout << "Численная производная слишком близка к нулю.\n";
            return;
        }

        xNext = x - func(x) / derivative;
        delta = std::fabs(xNext - x);
        n++;

        std::cout << "Шаг " << n << ": x_n = " << x;
        std::cout << "   f(x_n) = " << func(x);
        std::cout << "   f'числ.(x_n) = " << derivative;
        std::cout << "   x_(n+1) = " << xNext;
        std::cout << "   разность = " << delta << "\n";

        if (delta < eps) {
            std::cout << "Корень вторым способом: " << xNext << "\n";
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
    double h = 0.000001;

    std::cout << "Метод Ньютона\n";
    std::cout << "Уравнение: 3*sin(sqrt(x)) + 0.35*x - 3.8 = 0\n";
    std::cout << "Начальный отрезок: [" << a << "; " << b << "]\n";
    std::cout << "Точность: " << eps << "\n";

    // В обоих способах исходная функция f передаётся указателем.
    newtonMethod1(f, df, ddf, a, b, eps);
    newtonMethod2(f, ddf, a, b, eps, h);

    std::cout << "\nСправочное значение: 2.2985\n";
    return 0;
}
