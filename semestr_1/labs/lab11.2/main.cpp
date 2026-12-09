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
		Node* next;
		T data;

		Node(T data = T(), Node* next = nullptr)
		{
			this->data = data;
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

	Node* newNode = new Node(value, current->next);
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
	this->head = new Node(value, this->head);

	if (this->size == 0)
	{
		this->tail = this->head;
	}

	this->size++;
}


template <typename T>
void list<T>::push_back(const T& value)
{
	Node* newNode = new Node(value);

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
		Node* newNode = new Node(array[i]);

		current->next = newNode;
		current = newNode;
	}

	current->next = restOfList;

	if (restOfList == nullptr)
		this->tail = current;

	this->size += count;
}


template <typename T>
void list<T>::erase(const size_t index, const size_t count)
{
	if (index >= this->size || count == 0 || index + count > this->size) return;

	Node* previous = nullptr;
	Node* current = this->head;

	if (index != 0)
	{
		previous = this->head;
		for (size_t i = 0; i < index - 1; i++)
			previous = previous->next;

		current = previous->next;
	}
	else
		current = this->head;

	Node* afterDeleted = current;
	for (size_t i = 0; i < count; i++)
		afterDeleted = afterDeleted->next;

	for (size_t i = 0; i < count; i++)
	{
		Node* temp = current->next;
		delete current;
		current = temp;
	}

	if (index == 0)
		this->head = afterDeleted;
	else
		previous->next = afterDeleted;

	if (afterDeleted == nullptr)
		this->tail = previous;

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

	Node* newNode = new Node(value, current->next);
	current->next = newNode;

	this->size++;
}


template <typename T>
void list<T>::insert_before_by_key(const T& key, const T& value)
{
	Node* previous = nullptr;
	Node* current = this->head;

	while (current != nullptr && current->data != key)
	{
		previous = current;
		current = current->next;
	}

	if (current == nullptr) return;

	if (current == this->head)
	{
		push_front(value);
		return;
	}

	Node* newNode = new Node(value, current);
	previous->next = newNode;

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
			sortedHead = current;
			if (sortedTail == nullptr) sortedTail = current;
		}

		else if ((!reversed && current->data >= sortedTail->data) ||
			(reversed && current->data <= sortedTail->data))
		{
			sortedTail->next = current;
			current->next = nullptr;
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
}