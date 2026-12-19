#include <iostream>
#include <stack>
#include <string>


bool is_valid_brackets(std::string sequence) {
	std::stack<char> my_stack;

	for (char ch : sequence) {
		if (ch == '(' || ch == '[' || ch == '{')
			my_stack.push(ch);

		else if (ch == ')' || ch == ']' || ch == '}') {
			if (my_stack.empty()) return false;

			if ((ch == ')' && my_stack.top() != '(') ||
				(ch == ']' && my_stack.top() != '[') ||
				(ch == '}' && my_stack.top() != '{'))
				return false;

			my_stack.pop();
		}
	}

	return my_stack.empty();
}


int main() {
	std::cout << std::boolalpha;

	std::cout << is_valid_brackets("({[]})") << '\n';      // true
	std::cout << is_valid_brackets("a + (b * c)") << '\n'; // true
	std::cout << is_valid_brackets("([)]") << '\n';        // false
	std::cout << is_valid_brackets("(((") << '\n';         // false

	return 0;
}