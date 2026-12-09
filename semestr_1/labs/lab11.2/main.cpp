#include <iostream>

using namespace std;

template<typename T>
struct list
{
	struct Node;

public:
	list() : size(0), head(nullptr), tail(nullptr) {}
	~list() { clear(); }

	void push_front(const T& value);
	void push_back(const T& value);

	void insert(const size_t index, const T& value);

	void insert_few_elements(const size_t index, const T* array, const size_t& count);
	void erase(const size_t index, const size_t count);

	void insert_after_by_key(const T& key, const T& value);
	void insert_before_by_key(const T& key, const T& value);

	void print();

	void sort(bool reversed = false);
	void double_list();
	void clear();

	inline size_t get_size() const { return size; }
	inline bool empty() const { return head == nullptr; }

private:

	struct Node
	{
	public:
		Node* prev;
		Node* next;
		T data;

		Node(T data = T(), Node* next = nullptr, Node* prev = nullptr)
		{
			this->data = data;
			this->prev = prev;
			this->next = next;
		}
	};

	size_t size;
	Node* tail;
	Node* head;
};


template <typename T>
void list<T>::insert(size_t index, const T& value)
{
	if (index > this->size)
	{
		return;
	}
	else if (index == 0)
	{
		push_front(value);
		return;
	}
	else if (index == this->size)
	{
		push_back(value);
		return;
	}

	Node* current = this->head;

	for (size_t i = 0; i < index - 1; i++)
	{
		current = current->next;
	}

	Node* newNode = new Node(value, current->next, current);
	current->next->prev = newNode;
	current->next = newNode;

	size++;
}


template <typename T>
void list<T>::clear()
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
void list<T>::push_front(const T& value)
{
	Node* newNode = new Node(value, this->head, nullptr);

	if (this->head != nullptr)
		this->head->prev = newNode;

	this->head = newNode;
	if (this->size == 0)
	{
		this->tail = this->head;
	}

	this->size++;
}


template <typename T>
void list<T>::push_back(const T& value)
{
	Node* newNode = new Node(value, nullptr, this->tail);

	if (this->head == nullptr)
	{
		this->head = newNode;
		this->tail = newNode;
	}
	else
	{
		this->tail->next = newNode;
		this->tail = newNode;
	}

	this->size++;
}


template <typename T>
void list<T>::insert_few_elements(size_t index, const T* array, const size_t& count)
{
	if (index > this->size || count == 0) return;

	else if (index == 0)
	{
		for (size_t i = count; i > 0; i--)
			push_front(array[i - 1]);

		return;
	}

	Node* current = this->head;
	for (size_t i = 0; i < index - 1; i++)
		current = current->next;

	Node* restOfList = current->next;

	for (size_t i = 0; i < count; i++)
	{
		Node* newNode = new Node(array[i], nullptr, current);

		current->next = newNode;
		current = newNode;
	}

	current->next = restOfList;

	if (restOfList != nullptr)
		restOfList->prev = current;
	else
		this->tail = current;

	this->size += count;
}


template <typename T>
void list<T>::erase(const size_t index, const size_t count)
{
	if (index >= this->size || count == 0 || index + count > this->size) return;

	Node* prevNode = nullptr;
	Node* current = this->head;


	for (size_t i = 0; i < index; i++)
	{
		prevNode = current;
		current = current->next;
	}

	Node* afterDeleted = current;
	for (size_t i = 0; i < count; i++)
		afterDeleted = afterDeleted->next;

	for (size_t i = 0; i < count; i++)
	{
		Node* temp = current->next;
		delete current;
		current = temp;
	}

	if (prevNode == nullptr)
		this->head = afterDeleted;
	else
		prevNode->next = afterDeleted;

	if (afterDeleted == nullptr)
		this->tail = prevNode;
	else
		afterDeleted->prev = prevNode;

	this->size -= count;
}


template <typename T>
void list<T>::insert_after_by_key(const T& key, const T& value)
{
	Node* current = this->head;

	while (current != nullptr && current->data != key)
		current = current->next;

	if (current == nullptr) return;

	if (current == this->tail)
	{
		push_back(value);
		return;
	}

	Node* newNode = new Node(value, current->next, current);
	current->next = newNode;
	newNode->next->prev = newNode;

	this->size++;
}


template <typename T>
void list<T>::insert_before_by_key(const T& key, const T& value)
{
	Node* current = this->head;

	while (current != nullptr && current->data != key)
		current = current->next;

	if (current == nullptr) return;

	if (current == this->head)
	{
		push_front(value);
		return;
	}

	Node* newNode = new Node(value, current, current->prev);
	current->prev->next = newNode;
	current->prev = newNode;


	this->size++;
}


template <typename T>
void list<T>::print()
{
	Node* current = this->head;

	while (current != nullptr)
	{
		cout << current->data << ' ';
		current = current->next;
	}
	cout << '\n';
}


template <typename T>
void list<T>::sort(bool reversed)
{
	if (this->size <= 1) return;

	Node* sortedHead = nullptr;
	Node* sortedTail = nullptr;
	Node* current = this->head;

	while (current != nullptr)
	{
		Node* nextNode = current->next;

		if (sortedHead == nullptr ||
			(!reversed && current->data <= sortedHead->data) ||
			(reversed && current->data >= sortedHead->data))
		{
			current->next = sortedHead;
			current->prev = nullptr;

			if (sortedHead != nullptr)
				sortedHead->prev = current;

			sortedHead = current;
			if (sortedTail == nullptr) sortedTail = current;
		}

		else if ((!reversed && current->data >= sortedTail->data) ||
			(reversed && current->data <= sortedTail->data))
		{
			sortedTail->next = current;
			current->next = nullptr;
			current->prev = sortedTail;
			sortedTail = current;
		}

		else
		{
			Node* search = sortedHead;
			while (search->next != nullptr &&
				((!reversed && current->data >= search->next->data) ||
					(reversed && current->data <= search->next->data)))
			{
				search = search->next;
			}

			current->next = search->next;
			current->prev = search;
			if (search->next != nullptr)
				search->next->prev = current;
			search->next = current;
		}

		current = nextNode;
	}

	this->head = sortedHead;
	this->tail = sortedTail;

}


template <typename T>
void list<T>::double_list()
{
	size_t original_size = this->size;
	Node* current = this->head;

	for (size_t i = 0; i < original_size; i++)
	{
		push_back(current->data);
		current = current->next;
	}
}


int main()
{
	setlocale(LC_ALL, "ru");

	list<int> myList;

	// Функция для красивого вывода результатов
	auto show = [&myList](const char* operation)
		{
			cout << "\n" << operation << '\n';
			cout << "Список: ";

			if (myList.empty())
				cout << "(пусто)\n";
			else
				myList.print();

			cout << "Количество элементов: "
				<< myList.get_size() << '\n';
		};


	// ==================================================
	// 1. ДОБАВЛЕНИЕ ЭЛЕМЕНТОВ В НАЧАЛО И КОНЕЦ
	// ==================================================

	cout << "\n========== ДОБАВЛЕНИЕ ЭЛЕМЕНТОВ ==========\n";

	myList.push_front(30);
	show("Добавление 30 в начало:");

	myList.push_front(10);
	show("Добавление 10 в начало:");

	myList.push_back(50);
	show("Добавление 50 в конец:");

	myList.push_back(20);
	show("Добавление 20 в конец:");


	// ==================================================
	// 2. ДОБАВЛЕНИЕ ЭЛЕМЕНТА ПО ИНДЕКСУ
	// ==================================================

	cout << "\n========== ДОБАВЛЕНИЕ ПО ИНДЕКСУ ==========\n";

	myList.insert(2, 40);
	show("Добавление 40 по индексу 2:");


	// ==================================================
	// 3. ДОБАВЛЕНИЕ ПЕРЕД И ПОСЛЕ ЗАДАННОГО ЭЛЕМЕНТА
	// ==================================================

	cout << "\n========== ДОБАВЛЕНИЕ ПО КЛЮЧУ ==========\n";

	myList.insert_before_by_key(40, 35);
	show("Добавление 35 перед элементом 40:");

	myList.insert_after_by_key(40, 45);
	show("Добавление 45 после элемента 40:");


	// ==================================================
	// 4. ДОБАВЛЕНИЕ K ЭЛЕМЕНТОВ С ЗАДАННОГО ИНДЕКСА
	// ==================================================

	cout << "\n========== ДОБАВЛЕНИЕ K ЭЛЕМЕНТОВ ==========\n";

	const int elements[] = { 12, 15, 18 };
	const size_t count = sizeof(elements) / sizeof(elements[0]);

	myList.insert_few_elements(2, elements, count);
	show("Добавление трех элементов начиная с индекса 2:");


	// ==================================================
	// 5. УДАЛЕНИЕ K ЭЛЕМЕНТОВ С ЗАДАННОГО ИНДЕКСА
	// ==================================================

	cout << "\n========== УДАЛЕНИЕ K ЭЛЕМЕНТОВ ==========\n";

	myList.erase(4, 2);
	show("Удаление двух элементов начиная с индекса 4:");


	// ==================================================
	// 6. СОРТИРОВКА ПО ВОЗРАСТАНИЮ
	// ==================================================

	cout << "\n========== СОРТИРОВКА ==========\n";

	myList.sort();
	show("Сортировка по возрастанию:");


	// ==================================================
	// 7. СОРТИРОВКА ПО УБЫВАНИЮ
	// ==================================================

	myList.sort(true);
	show("Сортировка по убыванию:");


	// ==================================================
	// 8. УДВОЕНИЕ СПИСКА
	// ==================================================

	cout << "\n========== УДВОЕНИЕ СПИСКА ==========\n";

	myList.double_list();
	show("После удвоения списка:");


	// ==================================================
	// 9. УНИЧТОЖЕНИЕ СПИСКА
	// ==================================================

	cout << "\n========== УНИЧТОЖЕНИЕ СПИСКА ==========\n";

	myList.clear();
	show("После уничтожения списка:");

	cout << "\nПрограмма завершена!\n";

	return 0;
}