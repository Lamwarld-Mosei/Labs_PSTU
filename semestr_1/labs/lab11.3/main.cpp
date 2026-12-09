#include <iostream>

using namespace std;

template<typename T>
struct stack
{
	struct Node;

public:
	stack() : size(0), head(nullptr) {}
	~stack() { clear(); }

	// Основные методы стека
	void push(const T& value);
	void pop();
	T& top();
	bool empty() const { return head == nullptr; }
	size_t get_size() const { return this->size; }

	// Дополнительные операции
	void push_bottom(const T& value);
	void insert(size_t index, const T& value);

	void insert_before_by_key(const T& key, const T& value);
	void insert_after_by_key(const T& key, const T& value);

	void insert_few_elements(size_t index, const T* array, size_t count);

	void erase(size_t index, size_t count);

	void sort(bool reversed = false);

	void print();
	void clear();

private:

	struct Node
	{
	public:
		Node* next;
		T data;

		Node(T data = T(), Node* next = nullptr)
		{
			this->data = data;
			this->next = next;
		}
	};

	size_t size;
	Node* head;
};

template <typename T>
void stack<T>::push(const T& value)
{
	this->head = new Node(value, this->head);

	this->size++;
}


template <typename T>
void stack<T>::pop()
{
	if (this->empty())
		return;

	Node* temp = this->head;
	this->head = this->head->next;
	delete temp;

	this->size--;
}


template <typename T>
T& stack<T>::top()
{
	if (this->empty())
	{
		static T dummy = T();
		return dummy;
	}

	return this->head->data;
}


template <typename T>
void stack<T>::push_bottom(const T& value)
{
	this->insert(this->size, value);
}


template <typename T>
void stack<T>::insert(size_t index, const T& value)
{
	if (index > this->size)
		return;

	if (index == 0)
	{
		push(value);
		return;
	}

	stack supportive;
	for (size_t i = 0; i < index; i++)
	{
		supportive.push(this->top());
		this->pop();
	}

	this->push(value);

	for (size_t i = 0; i < index; i++)
	{
		this->push(supportive.top());
		supportive.pop();
	}
}


template <typename T>
void stack<T>::insert_before_by_key(const T& key, const T& value)
{
	Node* current = this->head;
	size_t i = 0;
	while (current != nullptr && current->data != key)
	{
		current = current->next;
		i++;
	}

	if (current == nullptr) return;

	insert(i, value);
}


template <typename T>
void stack<T>::insert_after_by_key(const T& key, const T& value)
{
	Node* current = this->head;
	size_t i = 0;
	while (current != nullptr && current->data != key)
	{
		current = current->next;
		i++;
	}

	if (current == nullptr) return;

	insert(i + 1, value);
}


template <typename T>
void stack<T>::insert_few_elements(size_t index, const T* array, size_t count)
{
	if (index > this->size || count == 0 || array == nullptr) return;

	stack supportive;
	for (size_t i = 0; i < index; i++)
	{
		supportive.push(this->top());
		this->pop();
	}

	for (size_t i = count; i > 0; i--)
	{
		this->push(array[i - 1]);
	}

	for (size_t i = 0; i < index; i++)
	{
		this->push(supportive.top());
		supportive.pop();
	}
}

template <typename T>
void stack<T>::erase(size_t index, size_t count)
{
	if (index >= this->size || count == 0 || index + count > this->size) return;

	stack supportive;
	for (size_t i = 0; i < index; i++)
	{
		supportive.push(this->top());
		this->pop();
	}

	for (size_t i = 0; i < count; i++)
	{
		this->pop();
	}

	for (size_t i = 0; i < index; i++)
	{
		this->push(supportive.top());
		supportive.pop();
	}
}


template <typename T>
void stack<T>::sort(bool reversed)
{
	if (this->size <= 1) return;

	stack supportive;

	while (!this->empty())
	{
		T temp = this->top();
		this->pop();

		while (!supportive.empty() &&
			((!reversed && supportive.top() >= temp) ||
				(reversed && supportive.top() <= temp)))
		{
			this->push(supportive.top());
			supportive.pop();
		}
		supportive.push(temp);
	}

	while (!supportive.empty())
	{
		this->push(supportive.top());
		supportive.pop();
	}
}


template <typename T>
void stack<T>::print()
{
	stack supportive;
	T temp;
	size_t original_size = this->size;

	for (size_t i = 0; i < original_size; i++)
	{
		temp = this->top();
		cout << temp << " ";
		supportive.push(temp);
		this->pop();
	}
	cout << '\n';

	for (size_t i = 0; i < original_size; i++)
	{
		this->push(supportive.top());
		supportive.pop();
	}
}


template <typename T>
void stack<T>::clear()
{
	while (this->head != nullptr)
	{
		Node* temp = this->head;
		this->head = this->head->next;
		delete temp;
	}

	this->size = 0;
}


int main()
{
	setlocale(LC_ALL, "ru");

	stack<int> s;

	// Функция для красивого вывода результатов
	auto show = [&s](const char* operation)
		{
			cout << "\n" << operation << '\n';
			cout << "Стек (сверху вниз): ";

			if (s.empty())
				cout << "(пусто)\n";
			else
				s.print();

			cout << "Количество элементов: "
				<< s.get_size() << '\n';
		};


	// ==================================================
	// 1. ДОБАВЛЕНИЕ ЭЛЕМЕНТОВ В ВЕРШИНУ СТЕКА
	// ==================================================

	cout << "\n========== PUSH ==========\n";

	s.push(40);
	show("Добавление 40:");

	s.push(30);
	show("Добавление 30:");

	s.push(20);
	show("Добавление 20:");

	s.push(10);
	show("Добавление 10:");


	// ==================================================
	// 2. ПОЛУЧЕНИЕ ВЕРШИНЫ СТЕКА
	// ==================================================

	cout << "\n========== TOP ==========\n";

	cout << "Верхний элемент стека: " << s.top() << '\n';
	show("После получения верхнего элемента:");


	// ==================================================
	// 3. УДАЛЕНИЕ ЭЛЕМЕНТА ИЗ ВЕРШИНЫ СТЕКА
	// ==================================================

	cout << "\n========== POP ==========\n";

	s.pop();
	show("После удаления верхнего элемента:");


	// Восстановление исходного набора элементов
	s.push(10);
	show("После повторного добавления 10:");


	// ==================================================
	// 4. ДОБАВЛЕНИЕ ЭЛЕМЕНТА В КОНЕЦ СТЕКА
	// ==================================================

	cout << "\n========== PUSH BOTTOM ==========\n";

	s.push_bottom(50);
	show("Добавление 50 в конец стека:");


	// ==================================================
	// 5. ДОБАВЛЕНИЕ ЭЛЕМЕНТА ПО ИНДЕКСУ
	// ==================================================

	cout << "\n========== INSERT ==========\n";

	s.insert(2, 25);
	show("Добавление 25 по индексу 2:");


	// ==================================================
	// 6. ДОБАВЛЕНИЕ ПЕРЕД И ПОСЛЕ ЗАДАННОГО ЭЛЕМЕНТА
	// ==================================================

	cout << "\n========== ДОБАВЛЕНИЕ ПО КЛЮЧУ ==========\n";

	s.insert_before_by_key(30, 27);
	show("Добавление 27 перед элементом 30:");

	s.insert_after_by_key(30, 35);
	show("Добавление 35 после элемента 30:");


	// ==================================================
	// 7. ДОБАВЛЕНИЕ K ЭЛЕМЕНТОВ С ЗАДАННОГО ИНДЕКСА
	// ==================================================

	cout << "\n========== INSERT FEW ELEMENTS ==========\n";

	const int elements[] = { 11, 12, 13 };
	const size_t count = sizeof(elements) / sizeof(elements[0]);

	s.insert_few_elements(2, elements, count);
	show("Добавление трех элементов начиная с индекса 2:");


	// ==================================================
	// 8. УДАЛЕНИЕ K ЭЛЕМЕНТОВ С ЗАДАННОГО ИНДЕКСА
	// ==================================================

	cout << "\n========== ERASE ==========\n";

	s.erase(4, 2);
	show("Удаление двух элементов начиная с индекса 4:");


	// ==================================================
	// 9. СОРТИРОВКА ПО ВОЗРАСТАНИЮ
	// ==================================================

	cout << "\n========== SORT ASCENDING ==========\n";

	s.sort();
	show("Сортировка по возрастанию:");


	// ==================================================
	// 10. СОРТИРОВКА ПО УБЫВАНИЮ
	// ==================================================

	cout << "\n========== SORT DESCENDING ==========\n";

	s.sort(true);
	show("Сортировка по убыванию:");


	// ==================================================
	// 11. УДАЛЕНИЕ ВСЕХ ЭЛЕМЕНТОВ СТЕКА
	// ==================================================

	cout << "\n========== CLEAR ==========\n";

	s.clear();
	show("После уничтожения стека:");


	cout << "\nПрограмма завершена!\n";

	return 0;
}