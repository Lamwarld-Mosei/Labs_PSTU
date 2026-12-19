#include <iostream>
#include <cmath>


inline double f(double x) {
	using std::sin;
	using std::sqrt;
	return 3 * sin(sqrt(x)) + 0.35 * x - 3.8;
}


inline double df(double x) {
	const double eps = 1e-6;
	return (f(x + eps) - f(x - eps)) / (2 * eps);
}


double iteration_method(double& a, double& b, double& eps) {
	double x0 = (a + b) / 2;
	double lambda = 0.8 * (b - a) / (f(b) - f(a));

	double x = x0 - lambda * f(x0);

	while (std::abs(x - x0) >= eps) {
		x0 = x;
		x = x0 - lambda * f(x0);
	}

	return x;
}


int main() {
	double a = 2;
	double b = 3;
	double eps = 0.00001;

	double answer = iteration_method(a, b, eps);
	std::cout << "The root x is approximately equal to: " << answer;

	return 0;
}