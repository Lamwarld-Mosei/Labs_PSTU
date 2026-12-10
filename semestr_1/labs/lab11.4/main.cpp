#include <iostream>

using namespace std;

template<typename T>
struct queue
{
	struct Node;

public:
	queue() : size(0), head(nullptr), tail(nullptr) {}
	~queue() { clear(); }

	// Основные методы
	void push(const T& value);
	void pop();

	T& front();
	T& back();

	bool empty() const { return this->head == nullptr; }
	size_t get_size() const { return this->size; }

	// Добавление элементов
	void push_front(const T& value);
	void insert(const size_t index, const T& value);

	void insert_before_by_key(const T& key, const T& value);
	void insert_after_by_key(const T& key, const T& value);

	void insert_range(const size_t index, const T* array, const size_t count);

	// Удаление элементов
	void erase(const size_t index, const size_t count);

	// Сортировка
	void sort(const bool reversed = false);

	void print();
	void clear();


private:

	struct Node
	{
	public:
		Node* prev;
		Node* next;
		T data;

		Node(T data = T(), Node* prev = nullptr, Node* next = nullptr)
		{
			this->data = data;
			this->prev = prev;
			this->next = next;
		}
	};

	size_t size;
	Node* head;
	Node* tail;
};

template <typename T>
void queue<T>::push(const T& value)
{
	Node* newNode = new Node(value, this->tail, nullptr);

	if (this->tail != nullptr)
		this->tail->next = newNode;
	else
		this->head = newNode;

	this->tail = newNode;
	++this->size;
}


template <typename T>
void queue<T>::pop()
{
	if (this->empty()) return;

	Node* temp = this->head;
	this->head = this->head->next;

	if (this->head != nullptr)
		this->head->prev = nullptr;
	else
		this->tail = nullptr;

	delete temp;
	--this->size;
}


template <typename T>
T& queue<T>::front()
{
	if (this->empty())
	{
		static T dummy = T();
		return dummy;
	}

	return this->head->data;
}


template <typename T>
T& queue<T>::back()
{
	if (this->empty())
	{
		static T dummy = T();
		return dummy;
	}

	return this->tail->data;
}


template <typename T>
void queue<T>::push_front(const T& value)
{
	if (this->empty())
	{
		push(value);
		return;
	}

	queue supportive;
	size_t original_size = this->size;

	for (size_t i = 0; i < original_size; i++)
	{
		supportive.push(this->front());
		this->pop();
	}

	this->push(value);

	for (size_t i = 0; i < original_size; i++)
	{
		this->push(supportive.front());
		supportive.pop();
	}
}


template <typename T>
void queue<T>::insert(const size_t index, const T& value)
{
	if (index > this->size) return;

	if (index == 0)
	{
		push_front(value);
		return;
	}

	for (size_t i = 0; i < index; i++)
	{
		this->push(this->front());
		this->pop();
	}

	queue supportive;
	size_t original_size = this->size;

	for (size_t i = 0; i < original_size - index; i++)
	{
		supportive.push(this->front());
		this->pop();
	}

	this->push(value);

	for (size_t i = 0; i < original_size - index; i++)
	{
		this->push(supportive.front());
		supportive.pop();
	}
}


template <typename T>
void queue<T>::insert_before_by_key(const T& key, const T& value)
{
	if (this->empty()) return;

	size_t original_size = this->size;
	size_t count = 0;

	while (this->head->data != key && count != original_size)
	{
		this->push(this->front());
		this->pop();
		++count;
	}

	if (count == original_size)
		return;

	this->push(value);

	for (size_t i = 0; i < original_size - count; i++)
	{
		this->push(this->front());
		this->pop();
	}
}


template <typename T>
void queue<T>::insert_after_by_key(const T& key, const T& value)
{
	if (this->empty()) return;

	size_t original_size = this->size;
	size_t count = 0;

	while (this->tail->data != key && count != original_size)
	{
		this->push(this->front());
		this->pop();
		++count;
	}

	if (count == original_size)
		return;

	this->push(value);

	if (count == 0)
		return;

	for (size_t i = 0; i < original_size - count; i++)
	{
		this->push(this->front());
		this->pop();
	}
}


template <typename T>
void queue<T>::insert_range(const size_t index, const T* array, const size_t count)
{
	if (index > this->size || count == 0) return;

	size_t original_size = this->size;

	for (size_t i = 0; i < index; i++)
	{
		this->push(this->front());
		this->pop();
	}

	for (size_t i = 0; i < count; i++)
	{
		this->push(array[i]);
	}

	for (size_t i = 0; i < original_size - index; i++)
	{
		this->push(this->front());
		this->pop();
	}
}


template <typename T>
void queue<T>::erase(const size_t index, const size_t count)
{
	if (index > this->size || index + count > this->size || count == 0) return;

	size_t original_size = this->size;

	for (size_t i = 0; i < index; i++)
	{
		this->push(this->front());
		this->pop();
	}

	for (size_t i = 0; i < count; i++)
		this->pop();

	for (size_t i = 0; i < original_size - index - count; i++)
	{
		this->push(this->front());
		this->pop();
	}
}


template <typename T>
void queue<T>::print()
{
	T element;

	for (size_t i = 0; i < this->size; i++)
	{
		element = this->front();
		this->push(element);
		this->pop();

		cout << element << ' ';
	}
	cout << '\n';
}


template <typename T>
void queue<T>::clear()
{
	while (this->head != nullptr)
	{
		Node* temp = this->head;

		this->head = this->head->next;

		delete temp;
	}

	this->size = 0;
	this->tail = nullptr;
}


template <typename T>
void queue<T>::sort(bool reversed)
{
	if (this->size <= 1) return;

	T current;
	size_t k;
	size_t original_size = this->size;

	for (size_t i = 1; i < original_size; ++i)
	{
		for (size_t j = 0; j < i; ++j)
		{
			this->push(this->front());
			this->pop();
		}

		current = this->front();
		this->pop();

		for (size_t j = 0; j < original_size - i - 1; j++)
		{
			this->push(this->front());
			this->pop();
		}

		k = 0;
		while (k < i)
		{
			T front_val = this->front();

			if ((!reversed && current <= front_val) || (reversed && current >= front_val))
				break;

			this->push(front_val);
			this->pop();
			++k;
		}

		this->push(current);

		for (size_t j = 0; j < i - k; j++)
		{
			this->push(this->front());
			this->pop();
		}

		for (size_t j = 0; j < original_size - i - 1; ++j)
		{
			this->push(this->front());
			this->pop();
		}
	}
}


int main()
{
	setlocale(LC_ALL, "ru");

	queue<int> q;

	// Функция для красивого вывода результатов
	auto show = [&q](const char* operation)
		{
			cout << "\n" << operation << '\n';
			cout << "Очередь (от начала к концу): ";

			if (q.empty())
				cout << "(пусто)\n";
			else
				q.print();

			cout << "Количество элементов: "
				<< q.get_size() << '\n';
		};


	// ==================================================
	// 1. ДОБАВЛЕНИЕ ЭЛЕМЕНТОВ В КОНЕЦ ОЧЕРЕДИ
	// ==================================================

	cout << "\n========== PUSH ==========\n";

	q.push(10);
	show("Добавление 10:");

	q.push(20);
	show("Добавление 20:");

	q.push(30);
	show("Добавление 30:");

	q.push(40);
	show("Добавление 40:");


	// ==================================================
	// 2. ПОЛУЧЕНИЕ ПЕРВОГО И ПОСЛЕДНЕГО ЭЛЕМЕНТОВ
	// ==================================================

	cout << "\n========== FRONT / BACK ==========\n";

	cout << "Первый элемент очереди: " << q.front() << '\n';
	cout << "Последний элемент очереди: " << q.back() << '\n';

	show("После получения элементов:");


	// ==================================================
	// 3. УДАЛЕНИЕ ПЕРВОГО ЭЛЕМЕНТА
	// ==================================================

	cout << "\n========== POP ==========\n";

	q.pop();
	show("После удаления первого элемента:");

	q.push(50);
	show("После добавления 50 в конец:");


	// ==================================================
	// 4. ДОБАВЛЕНИЕ ЭЛЕМЕНТА В НАЧАЛО ОЧЕРЕДИ
	// ==================================================

	cout << "\n========== PUSH FRONT ==========\n";

	q.push_front(5);
	show("Добавление 5 в начало очереди:");


	// ==================================================
	// 5. ДОБАВЛЕНИЕ ЭЛЕМЕНТА ПО ИНДЕКСУ
	// ==================================================

	cout << "\n========== INSERT ==========\n";

	q.insert(2, 25);
	show("Добавление 25 по индексу 2:");


	// ==================================================
	// 6. ДОБАВЛЕНИЕ ПЕРЕД И ПОСЛЕ ЗАДАННОГО ЭЛЕМЕНТА
	// ==================================================

	cout << "\n========== ДОБАВЛЕНИЕ ПО КЛЮЧУ ==========\n";

	q.insert_before_by_key(30, 27);
	show("Добавление 27 перед элементом 30:");

	q.insert_after_by_key(30, 35);
	show("Добавление 35 после элемента 30:");


	// ==================================================
	// 7. ДОБАВЛЕНИЕ K ЭЛЕМЕНТОВ С ЗАДАННОГО ИНДЕКСА
	// ==================================================

	cout << "\n========== INSERT RANGE ==========\n";

	const int elements[] = { 11, 12, 13 };

	const size_t count =
		sizeof(elements) / sizeof(elements[0]);

	q.insert_range(2, elements, count);

	show("Добавление трех элементов начиная с индекса 2:");


	// ==================================================
	// 8. УДАЛЕНИЕ K ЭЛЕМЕНТОВ С ЗАДАННОГО ИНДЕКСА
	// ==================================================

	cout << "\n========== ERASE ==========\n";

	q.erase(4, 2);

	show("Удаление двух элементов начиная с индекса 4:");


	// ==================================================
	// 9. СОРТИРОВКА ПО ВОЗРАСТАНИЮ
	// ==================================================

	cout << "\n========== SORT ASCENDING ==========\n";

	q.sort();

	show("Сортировка по возрастанию:");


	// ==================================================
	// 10. СОРТИРОВКА ПО УБЫВАНИЮ
	// ==================================================

	cout << "\n========== SORT DESCENDING ==========\n";

	q.sort(true);

	show("Сортировка по убыванию:");


	// ==================================================
	// 11. УДАЛЕНИЕ ВСЕХ ЭЛЕМЕНТОВ ОЧЕРЕДИ
	// ==================================================

	cout << "\n========== CLEAR ==========\n";

	q.clear();

	show("После уничтожения очереди:");


	cout << "\nПрограмма завершена!\n";

	return 0;
}