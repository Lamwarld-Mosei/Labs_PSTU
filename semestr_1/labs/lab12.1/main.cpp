#include <iostream>
#include <cmath>


inline double f(double x) {
	using std::sin;
	using std::sqrt;
	return 3 * sin(sqrt(x)) + 0.35f * x - 3.8f;
}


double bisection_method(double a, double b, double eps) {
	double fa = f(a);
	double fb = f(b);

	if (fa == 0)
		return a;
	if (fb == 0)
		return b;
	if (fa * fb > 0)
		return -1;

	while (fabs(b - a) > eps) {
		double m = (b + a) / 2;

		if (f(a) * f(m) < 0)
			b = m;
		else
			a = m;
	}

	return (a + b) / 2;
}


int main() {
	double a = 2;
	double b = 3;
	double eps = 0.0000f;

	double answer = bisection_method(a, b, eps);
	std::cout << "The root x is approximately equal to: " << answer;

	return 0;
}