#include <iostream>

int fib(int value) {
	if (value <= 0)
		return 0;

	if (value == 1)
		return 1;

	return fib(value - 1) + fib(value - 2);
}

int main() {
	size_t example;
	std::cout << "Enter a number: ";
	std::cin >> example;

	for (size_t i = 0; i <= example; ++i)
		std::cout << "Fibonacci result for " << i << ": " << fib(static_cast<int>(i)) << '\n';

	return 0;
}