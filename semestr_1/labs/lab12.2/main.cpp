#include <iostream>
#include <cmath>


inline double f(double x) {
	using std::sin;
	using std::sqrt;
	return 3 * sin(sqrt(x)) + 0.35 * x - 3.8;
}


inline double df(double x, double eps) {
	return (f(x + eps) - f(x - eps)) / (2 * eps);
}


double newton_method(double& a, double& b, double& eps) {
	double x0 = (a + b) / 2;
	double x = x0 - f(x0) / df(x0, eps / 2);

	while (std::abs(x0 - x) >= eps) {
		x0 = x;
		x = x0 - f(x0) / df(x0, eps / 2);
	}

	return x;
}


int main() {
	double a = 2;
	double b = 3;
	double eps = 0.00001;

	double answer = newton_method(a, b, eps);
	std::cout << "The root x is approximately equal to: " << answer;

	return 0;
}