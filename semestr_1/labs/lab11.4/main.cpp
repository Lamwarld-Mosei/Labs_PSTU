#include <iostream>
#include <clocale>

using namespace std;

// Запись для индивидуального задания.
struct Record
{
  int key;
};

// Получение ключа для обычного числа и записи.
int get_key(const int& value)
{
  return value;
}

int get_key(const Record& value)
{
  return value.key;
}

// Вывод значения без перегрузки операторов.
void print_value(const int& value)
{
  cout << value;
}

void print_value(const Record& value)
{
  cout << value.key;
}


// ==================================================
// ОДНОСВЯЗНАЯ ОЧЕРЕДЬ
// ==================================================

template<typename T>
struct queue
{
public:
  queue() : size(0), head(nullptr), tail(nullptr) {}
  ~queue() { clear(); }

  // Основные методы очереди.
  void push(const T& value);
  void pop();

  T& front();
  T& back();

  bool empty() const { return head == nullptr; }
  size_t get_size() const { return size; }

  // Дополнительные операции.
  void push_front(const T& value);
  void insert(size_t index, const T& value);

  void insert_before_by_key(int key, const T& value);
  void insert_after_by_key(int key, const T& value);

  void insert_range(size_t index, const T* array, size_t count);
  void erase(size_t index, size_t count);

  void sort(bool reversed = false);
  void print();
  void clear();

private:
  struct Node
  {
    Node* next;
    T data;

    Node(const T& value, Node* next = nullptr)
    {
      this->data = value;
      this->next = next;
    }
  };

  size_t size;
  Node* head;
  Node* tail;
};


template<typename T>
void queue<T>::push(const T& value)
{
  Node* newNode = new Node(value);

  if (tail == nullptr)
    head = newNode;
  else
    tail->next = newNode;

  tail = newNode;
  size++;
}


template<typename T>
void queue<T>::pop()
{
  if (empty())
    return;

  Node* temp = head;
  head = head->next;

  if (head == nullptr)
    tail = nullptr;

  delete temp;
  size--;
}


template<typename T>
T& queue<T>::front()
{
  if (empty())
  {
    static T dummy = T();
    return dummy;
  }

  return head->data;
}


template<typename T>
T& queue<T>::back()
{
  if (empty())
  {
    static T dummy = T();
    return dummy;
  }

  return tail->data;
}


template<typename T>
void queue<T>::push_front(const T& value)
{
  Node* newNode = new Node(value, head);
  head = newNode;

  if (size == 0)
    tail = head;

  size++;
}


template<typename T>
void queue<T>::insert(size_t index, const T& value)
{
  if (index > size)
    return;

  if (index == 0)
  {
    push_front(value);
    return;
  }

  if (index == size)
  {
    push(value);
    return;
  }

  Node* current = head;

  for (size_t i = 0; i < index - 1; i++)
    current = current->next;

  Node* newNode = new Node(value, current->next);
  current->next = newNode;
  size++;
}


template<typename T>
void queue<T>::insert_before_by_key(int key, const T& value)
{
  Node* previous = nullptr;
  Node* current = head;

  while (current != nullptr && get_key(current->data) != key)
  {
    previous = current;
    current = current->next;
  }

  if (current == nullptr)
    return;

  Node* newNode = new Node(value, current);

  if (previous == nullptr)
    head = newNode;
  else
    previous->next = newNode;

  size++;
}


template<typename T>
void queue<T>::insert_after_by_key(int key, const T& value)
{
  Node* current = head;

  while (current != nullptr && get_key(current->data) != key)
    current = current->next;

  if (current == nullptr)
    return;

  Node* newNode = new Node(value, current->next);
  current->next = newNode;

  if (current == tail)
    tail = newNode;

  size++;
}


template<typename T>
void queue<T>::insert_range(size_t index, const T* array, size_t count)
{
  if (index > size || count == 0 || array == nullptr)
    return;

  for (size_t i = 0; i < count; i++)
    insert(index + i, array[i]);
}


template<typename T>
void queue<T>::erase(size_t index, size_t count)
{
  if (index >= size || count == 0 || count > size - index)
    return;

  Node* previous = nullptr;
  Node* current = head;

  for (size_t i = 0; i < index; i++)
  {
    previous = current;
    current = current->next;
  }

  for (size_t i = 0; i < count; i++)
  {
    Node* temp = current->next;
    delete current;
    current = temp;
  }

  if (previous == nullptr)
    head = current;
  else
    previous->next = current;

  if (current == nullptr)
    tail = previous;

  size -= count;
}


template<typename T>
void queue<T>::sort(bool reversed)
{
  if (size <= 1)
    return;

  Node* sortedHead = nullptr;
  Node* sortedTail = nullptr;
  Node* current = head;
  size_t step = 0;

  cout << (reversed
    ? "Пошаговая сортировка по убыванию:\n"
    : "Пошаговая сортировка по возрастанию:\n");

  while (current != nullptr)
  {
    Node* nextNode = current->next;
    current->next = nullptr;

    if (sortedHead == nullptr ||
      (!reversed && get_key(current->data) < get_key(sortedHead->data)) ||
      (reversed && get_key(current->data) > get_key(sortedHead->data)))
    {
      current->next = sortedHead;
      sortedHead = current;

      if (sortedTail == nullptr)
        sortedTail = current;
    }
    else
    {
      Node* search = sortedHead;

      while (search->next != nullptr &&
        ((!reversed && get_key(search->next->data) <= get_key(current->data)) ||
          (reversed && get_key(search->next->data) >= get_key(current->data))))
      {
        search = search->next;
      }

      current->next = search->next;
      search->next = current;

      if (current->next == nullptr)
        sortedTail = current;
    }

    current = nextNode;
    step++;

    cout << "Шаг " << step << ":\n";
    cout << "  Отсортированная часть: ";

    for (Node* temp = sortedHead; temp != nullptr; temp = temp->next)
    {
      print_value(temp->data);
      cout << ' ';
    }

    cout << "\n  Необработанная часть: ";

    for (Node* temp = current; temp != nullptr; temp = temp->next)
    {
      print_value(temp->data);
      cout << ' ';
    }

    cout << "\n\n";
  }

  head = sortedHead;
  tail = sortedTail;
}


template<typename T>
void queue<T>::print()
{
  Node* current = head;

  while (current != nullptr)
  {
    print_value(current->data);
    cout << ' ';
    current = current->next;
  }

  cout << '\n';
}


template<typename T>
void queue<T>::clear()
{
  while (head != nullptr)
  {
    Node* temp = head;
    head = head->next;
    delete temp;
  }

  tail = nullptr;
  size = 0;
}


// ==================================================
// ДВУСВЯЗНАЯ ОЧЕРЕДЬ
// ==================================================

template<typename T>
struct doubly_queue
{
public:
  doubly_queue() : size(0), head(nullptr), tail(nullptr) {}
  ~doubly_queue() { clear(); }

  // Основные методы очереди.
  void push(const T& value);
  void pop();

  T& front();
  T& back();

  bool empty() const { return head == nullptr; }
  size_t get_size() const { return size; }

  // Дополнительные операции.
  void push_front(const T& value);
  void insert(size_t index, const T& value);

  void insert_before_by_key(int key, const T& value);
  void insert_after_by_key(int key, const T& value);

  void insert_range(size_t index, const T* array, size_t count);
  void erase(size_t index, size_t count);

  void sort(bool reversed = false);
  void print();
  void clear();

private:
  struct Node
  {
    Node* prev;
    Node* next;
    T data;

    Node(const T& value, Node* prev = nullptr, Node* next = nullptr)
    {
      this->data = value;
      this->prev = prev;
      this->next = next;
    }
  };

  size_t size;
  Node* head;
  Node* tail;
};


template<typename T>
void doubly_queue<T>::push(const T& value)
{
  Node* newNode = new Node(value, tail, nullptr);

  if (tail != nullptr)
    tail->next = newNode;
  else
    head = newNode;

  tail = newNode;
  size++;
}


template<typename T>
void doubly_queue<T>::pop()
{
  if (empty())
    return;

  Node* temp = head;
  head = head->next;

  if (head != nullptr)
    head->prev = nullptr;
  else
    tail = nullptr;

  delete temp;
  size--;
}


template<typename T>
T& doubly_queue<T>::front()
{
  if (empty())
  {
    static T dummy = T();
    return dummy;
  }

  return head->data;
}


template<typename T>
T& doubly_queue<T>::back()
{
  if (empty())
  {
    static T dummy = T();
    return dummy;
  }

  return tail->data;
}


template<typename T>
void doubly_queue<T>::push_front(const T& value)
{
  Node* newNode = new Node(value, nullptr, head);

  if (head != nullptr)
    head->prev = newNode;
  else
    tail = newNode;

  head = newNode;
  size++;
}


template<typename T>
void doubly_queue<T>::insert(size_t index, const T& value)
{
  if (index > size)
    return;

  if (index == 0)
  {
    push_front(value);
    return;
  }

  if (index == size)
  {
    push(value);
    return;
  }

  Node* current = head;

  for (size_t i = 0; i < index; i++)
    current = current->next;

  Node* newNode = new Node(value, current->prev, current);
  current->prev->next = newNode;
  current->prev = newNode;
  size++;
}


template<typename T>
void doubly_queue<T>::insert_before_by_key(int key, const T& value)
{
  Node* current = head;

  while (current != nullptr && get_key(current->data) != key)
    current = current->next;

  if (current == nullptr)
    return;

  if (current == head)
  {
    push_front(value);
    return;
  }

  Node* newNode = new Node(value, current->prev, current);
  current->prev->next = newNode;
  current->prev = newNode;
  size++;
}


template<typename T>
void doubly_queue<T>::insert_after_by_key(int key, const T& value)
{
  Node* current = head;

  while (current != nullptr && get_key(current->data) != key)
    current = current->next;

  if (current == nullptr)
    return;

  if (current == tail)
  {
    push(value);
    return;
  }

  Node* newNode = new Node(value, current, current->next);
  current->next->prev = newNode;
  current->next = newNode;
  size++;
}


template<typename T>
void doubly_queue<T>::insert_range(size_t index, const T* array, size_t count)
{
  if (index > size || count == 0 || array == nullptr)
    return;

  for (size_t i = 0; i < count; i++)
    insert(index + i, array[i]);
}


template<typename T>
void doubly_queue<T>::erase(size_t index, size_t count)
{
  if (index >= size || count == 0 || count > size - index)
    return;

  Node* current = head;

  for (size_t i = 0; i < index; i++)
    current = current->next;

  Node* previous = current->prev;

  for (size_t i = 0; i < count; i++)
  {
    Node* temp = current->next;
    delete current;
    current = temp;
  }

  if (previous == nullptr)
    head = current;
  else
    previous->next = current;

  if (current != nullptr)
    current->prev = previous;
  else
    tail = previous;

  size -= count;
}


template<typename T>
void doubly_queue<T>::sort(bool reversed)
{
  if (size <= 1)
    return;

  Node* sortedHead = nullptr;
  Node* sortedTail = nullptr;
  Node* current = head;
  size_t step = 0;

  cout << (reversed
    ? "Пошаговая сортировка по убыванию:\n"
    : "Пошаговая сортировка по возрастанию:\n");

  while (current != nullptr)
  {
    Node* nextNode = current->next;

    if (nextNode != nullptr)
      nextNode->prev = nullptr;

    current->prev = nullptr;
    current->next = nullptr;

    if (sortedHead == nullptr ||
      (!reversed && get_key(current->data) < get_key(sortedHead->data)) ||
      (reversed && get_key(current->data) > get_key(sortedHead->data)))
    {
      current->next = sortedHead;

      if (sortedHead != nullptr)
        sortedHead->prev = current;
      else
        sortedTail = current;

      sortedHead = current;
    }
    else
    {
      Node* search = sortedHead;

      while (search->next != nullptr &&
        ((!reversed && get_key(search->next->data) <= get_key(current->data)) ||
          (reversed && get_key(search->next->data) >= get_key(current->data))))
      {
        search = search->next;
      }

      current->next = search->next;
      current->prev = search;

      if (search->next != nullptr)
        search->next->prev = current;
      else
        sortedTail = current;

      search->next = current;
    }

    current = nextNode;
    step++;

    cout << "Шаг " << step << ":\n";
    cout << "  Отсортированная часть: ";

    for (Node* temp = sortedHead; temp != nullptr; temp = temp->next)
    {
      print_value(temp->data);
      cout << ' ';
    }

    cout << "\n  Необработанная часть: ";

    for (Node* temp = current; temp != nullptr; temp = temp->next)
    {
      print_value(temp->data);
      cout << ' ';
    }

    cout << "\n\n";
  }

  head = sortedHead;
  tail = sortedTail;
}


template<typename T>
void doubly_queue<T>::print()
{
  Node* current = head;

  while (current != nullptr)
  {
    print_value(current->data);
    cout << ' ';
    current = current->next;
  }

  cout << '\n';
}


template<typename T>
void doubly_queue<T>::clear()
{
  while (head != nullptr)
  {
    Node* temp = head;
    head = head->next;
    delete temp;
  }

  tail = nullptr;
  size = 0;
}


// ==================================================
// ВСПОМОГАТЕЛЬНЫЙ ВЫВОД
// ==================================================

template<typename T>
void show_singly_queue(queue<T>& q, const char* operation)
{
  cout << "\n" << operation << '\n';
  cout << "Очередь (от начала к концу): ";

  if (q.empty())
    cout << "(пусто)\n";
  else
    q.print();

  cout << "Количество элементов: " << q.get_size() << '\n';
}


template<typename T>
void show_doubly_queue(doubly_queue<T>& q, const char* operation)
{
  cout << "\n" << operation << '\n';
  cout << "Очередь (от начала к концу): ";

  if (q.empty())
    cout << "(пусто)\n";
  else
    q.print();

  cout << "Количество элементов: " << q.get_size() << '\n';
}


// ==================================================
// ДЕМОНСТРАЦИЯ ОДНОСВЯЗНОЙ ОЧЕРЕДИ
// ==================================================

void demonstrate_singly_queue()
{
  cout << "\n========================================\n";
  cout << "          ОДНОСВЯЗНАЯ ОЧЕРЕДЬ\n";
  cout << "========================================\n";

  queue<int> q;

  cout << "\n========== PUSH ==========\n";
  q.push(10);
  show_singly_queue(q, "Добавление 10:");
  q.push(20);
  show_singly_queue(q, "Добавление 20:");
  q.push(30);
  show_singly_queue(q, "Добавление 30:");
  q.push(40);
  show_singly_queue(q, "Добавление 40:");

  cout << "\n========== FRONT / BACK ==========\n";
  cout << "Первый элемент очереди: " << q.front() << '\n';
  cout << "Последний элемент очереди: " << q.back() << '\n';

  cout << "\n========== POP ==========\n";
  q.pop();
  show_singly_queue(q, "После удаления первого элемента:");
  q.push(50);
  show_singly_queue(q, "После добавления 50 в конец:");

  cout << "\n========== PUSH FRONT ==========\n";
  q.push_front(5);
  show_singly_queue(q, "Добавление 5 в начало очереди:");

  cout << "\n========== INSERT ==========\n";
  q.insert(2, 25);
  show_singly_queue(q, "Добавление 25 по индексу 2:");

  cout << "\n========== ДОБАВЛЕНИЕ ПО КЛЮЧУ ==========\n";
  q.insert_before_by_key(30, 27);
  show_singly_queue(q, "Добавление 27 перед элементом 30:");
  q.insert_after_by_key(30, 35);
  show_singly_queue(q, "Добавление 35 после элемента 30:");

  cout << "\n========== INSERT RANGE ==========\n";
  const int elements[] = { 11, 12, 13 };
  const size_t count = sizeof(elements) / sizeof(elements[0]);
  q.insert_range(2, elements, count);
  show_singly_queue(q, "Добавление трех элементов начиная с индекса 2:");

  cout << "\n========== ERASE ==========\n";
  q.erase(4, 2);
  show_singly_queue(q, "Удаление двух элементов начиная с индекса 4:");

  cout << "\n========== SORT ASCENDING ==========\n";
  q.sort();
  show_singly_queue(q, "Итоговая сортировка по возрастанию:");

  cout << "\n========== SORT DESCENDING ==========\n";
  q.sort(true);
  show_singly_queue(q, "Итоговая сортировка по убыванию:");

  cout << "\n========== CLEAR ==========\n";
  q.clear();
  show_singly_queue(q, "После уничтожения очереди:");

  cout << "\n========== ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ ==========\n";
  queue<Record> records;
  records.push({ 10 });
  records.push({ 20 });
  records.push({ 30 });
  records.push({ 40 });

  cout << "Исходные ключи: ";
  records.print();

  const size_t startNumber = 2;
  const size_t deleteCount = 2;
  records.erase(startNumber - 1, deleteCount);

  cout << "После удаления " << deleteCount
    << " записей, начиная с номера " << startNumber << ": ";
  records.print();

  records.insert_before_by_key(40, Record{ 35 });
  cout << "После вставки ключа 35 перед ключом 40: ";
  records.print();

  records.clear();
}


// ==================================================
// ДЕМОНСТРАЦИЯ ДВУСВЯЗНОЙ ОЧЕРЕДИ
// ==================================================

void demonstrate_doubly_queue()
{
  cout << "\n========================================\n";
  cout << "          ДВУСВЯЗНАЯ ОЧЕРЕДЬ\n";
  cout << "========================================\n";

  doubly_queue<int> q;

  cout << "\n========== PUSH ==========\n";
  q.push(10);
  show_doubly_queue(q, "Добавление 10:");
  q.push(20);
  show_doubly_queue(q, "Добавление 20:");
  q.push(30);
  show_doubly_queue(q, "Добавление 30:");
  q.push(40);
  show_doubly_queue(q, "Добавление 40:");

  cout << "\n========== FRONT / BACK ==========\n";
  cout << "Первый элемент очереди: " << q.front() << '\n';
  cout << "Последний элемент очереди: " << q.back() << '\n';

  cout << "\n========== POP ==========\n";
  q.pop();
  show_doubly_queue(q, "После удаления первого элемента:");
  q.push(50);
  show_doubly_queue(q, "После добавления 50 в конец:");

  cout << "\n========== PUSH FRONT ==========\n";
  q.push_front(5);
  show_doubly_queue(q, "Добавление 5 в начало очереди:");

  cout << "\n========== INSERT ==========\n";
  q.insert(2, 25);
  show_doubly_queue(q, "Добавление 25 по индексу 2:");

  cout << "\n========== ДОБАВЛЕНИЕ ПО КЛЮЧУ ==========\n";
  q.insert_before_by_key(30, 27);
  show_doubly_queue(q, "Добавление 27 перед элементом 30:");
  q.insert_after_by_key(30, 35);
  show_doubly_queue(q, "Добавление 35 после элемента 30:");

  cout << "\n========== INSERT RANGE ==========\n";
  const int elements[] = { 11, 12, 13 };
  const size_t count = sizeof(elements) / sizeof(elements[0]);
  q.insert_range(2, elements, count);
  show_doubly_queue(q, "Добавление трех элементов начиная с индекса 2:");

  cout << "\n========== ERASE ==========\n";
  q.erase(4, 2);
  show_doubly_queue(q, "Удаление двух элементов начиная с индекса 4:");

  cout << "\n========== SORT ASCENDING ==========\n";
  q.sort();
  show_doubly_queue(q, "Итоговая сортировка по возрастанию:");

  cout << "\n========== SORT DESCENDING ==========\n";
  q.sort(true);
  show_doubly_queue(q, "Итоговая сортировка по убыванию:");

  cout << "\n========== CLEAR ==========\n";
  q.clear();
  show_doubly_queue(q, "После уничтожения очереди:");

  cout << "\n========== ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ ==========\n";
  doubly_queue<Record> records;
  records.push({ 10 });
  records.push({ 20 });
  records.push({ 30 });
  records.push({ 40 });

  cout << "Исходные ключи: ";
  records.print();

  const size_t startNumber = 2;
  const size_t deleteCount = 2;
  records.erase(startNumber - 1, deleteCount);

  cout << "После удаления " << deleteCount
    << " записей, начиная с номера " << startNumber << ": ";
  records.print();

  records.insert_before_by_key(40, Record{ 35 });
  cout << "После вставки ключа 35 перед ключом 40: ";
  records.print();

  records.clear();
}


int main()
{
  setlocale(LC_ALL, "ru");

  demonstrate_singly_queue();
  demonstrate_doubly_queue();

  cout << "\nПрограмма завершена!\n";
  return 0;
}
