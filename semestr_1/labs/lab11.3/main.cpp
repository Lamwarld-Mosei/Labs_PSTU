#include <iostream>
#include <clocale>
#include <cstddef>

using namespace std;

// Запись для индивидуального задания.
struct Record
{
  int key;
};

// ============================================================================
// 1. ОДНОСВЯЗНЫЙ СТЕК
// ============================================================================

template<typename T>
struct stack
{
public:
  stack() : size(0), head(nullptr) {}
  ~stack() { clear(); }

  // Основные методы стека.
  void push(const T& value);
  void pop();
  T& top();
  bool empty() const { return head == nullptr; }
  size_t get_size() const { return size; }

  // Дополнительные операции.
  void push_bottom(const T& value);
  void insert(size_t index, const T& value);
  void insert_before_by_key(const T& key, const T& value);
  void insert_after_by_key(const T& key, const T& value);
  void insert_few_elements(size_t index, const T* array, size_t count);
  void erase(size_t index, size_t count);
  void sort(bool reversed = false);

  // Методы для индивидуального задания с записями Record.
  void insert_before_record_key(int key, const T& value);
  void print_record_keys();

  void print();
  void clear();

private:
  struct Node
  {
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


template<typename T>
void stack<T>::push(const T& value)
{
  head = new Node(value, head);
  size++;
}


template<typename T>
void stack<T>::pop()
{
  if (empty())
    return;

  Node* temp = head;
  head = head->next;
  delete temp;
  size--;
}


template<typename T>
T& stack<T>::top()
{
  if (empty())
  {
    static T dummy = T();
    return dummy;
  }

  return head->data;
}


template<typename T>
void stack<T>::push_bottom(const T& value)
{
  insert(size, value);
}


template<typename T>
void stack<T>::insert(size_t index, const T& value)
{
  if (index > size)
    return;

  if (index == 0)
  {
    push(value);
    return;
  }

  stack<T> supportive;

  for (size_t i = 0; i < index; i++)
  {
    supportive.push(top());
    pop();
  }

  push(value);

  for (size_t i = 0; i < index; i++)
  {
    push(supportive.top());
    supportive.pop();
  }
}


template<typename T>
void stack<T>::insert_before_by_key(const T& key, const T& value)
{
  Node* current = head;
  size_t index = 0;

  while (current != nullptr && current->data != key)
  {
    current = current->next;
    index++;
  }

  if (current != nullptr)
    insert(index, value);
}


template<typename T>
void stack<T>::insert_after_by_key(const T& key, const T& value)
{
  Node* current = head;
  size_t index = 0;

  while (current != nullptr && current->data != key)
  {
    current = current->next;
    index++;
  }

  if (current != nullptr)
    insert(index + 1, value);
}


template<typename T>
void stack<T>::insert_few_elements(size_t index, const T* array, size_t count)
{
  if (index > size || count == 0 || array == nullptr)
    return;

  stack<T> supportive;

  for (size_t i = 0; i < index; i++)
  {
    supportive.push(top());
    pop();
  }

  for (size_t i = count; i > 0; i--)
    push(array[i - 1]);

  for (size_t i = 0; i < index; i++)
  {
    push(supportive.top());
    supportive.pop();
  }
}


template<typename T>
void stack<T>::erase(size_t index, size_t count)
{
  if (index >= size || count == 0 || count > size - index)
    return;

  stack<T> supportive;

  for (size_t i = 0; i < index; i++)
  {
    supportive.push(top());
    pop();
  }

  for (size_t i = 0; i < count; i++)
    pop();

  for (size_t i = 0; i < index; i++)
  {
    push(supportive.top());
    supportive.pop();
  }
}


template<typename T>
void stack<T>::sort(bool reversed)
{
  if (size <= 1)
  {
    cout << "Сортировка не требуется: в стеке меньше двух элементов.\n";
    return;
  }

  stack<T> supportive;
  size_t step = 1;

  cout << "Сортировка методом вставок:\n";

  while (!empty())
  {
    T value = top();
    pop();

    while (!supportive.empty() &&
      ((!reversed && supportive.top() >= value) ||
        (reversed && supportive.top() <= value)))
    {
      push(supportive.top());
      supportive.pop();
    }

    supportive.push(value);

    cout << "Шаг " << step << ":\n";
    cout << "  Отсортированная часть (снизу вверх): ";

    // Временный стек нужен только для вывода в обратном порядке.
    stack<T> reversed_part;
    Node* current = supportive.head;

    while (current != nullptr)
    {
      reversed_part.push(current->data);
      current = current->next;
    }

    reversed_part.print();

    cout << "  Остаток стека (сверху вниз): ";
    if (empty())
      cout << "(нет)\n";
    else
      print();

    step++;
  }

  while (!supportive.empty())
  {
    push(supportive.top());
    supportive.pop();
  }
}


template<typename T>
void stack<T>::insert_before_record_key(int key, const T& value)
{
  Node* current = head;
  size_t index = 0;

  // Этот метод используется со stack<Record>.
  while (current != nullptr && current->data.key != key)
  {
    current = current->next;
    index++;
  }

  if (current != nullptr)
    insert(index, value);
}


template<typename T>
void stack<T>::print_record_keys()
{
  Node* current = head;

  while (current != nullptr)
  {
    cout << current->data.key << ' ';
    current = current->next;
  }

  cout << '\n';
}


template<typename T>
void stack<T>::print()
{
  Node* current = head;

  while (current != nullptr)
  {
    cout << current->data << ' ';
    current = current->next;
  }

  cout << '\n';
}


template<typename T>
void stack<T>::clear()
{
  while (head != nullptr)
  {
    Node* temp = head;
    head = head->next;
    delete temp;
  }

  size = 0;
}


// ============================================================================
// 2. ДВУСВЯЗНЫЙ СТЕК
// ============================================================================

template<typename T>
struct doubly_stack
{
public:
  doubly_stack() : size(0), head(nullptr), tail(nullptr) {}
  ~doubly_stack() { clear(); }

  // Основные методы стека.
  void push(const T& value);
  void pop();
  T& top();
  bool empty() const { return head == nullptr; }
  size_t get_size() const { return size; }

  // Дополнительные операции.
  void push_bottom(const T& value);
  void insert(size_t index, const T& value);
  void insert_before_by_key(const T& key, const T& value);
  void insert_after_by_key(const T& key, const T& value);
  void insert_few_elements(size_t index, const T* array, size_t count);
  void erase(size_t index, size_t count);
  void sort(bool reversed = false);

  // Методы для индивидуального задания с записями Record.
  void insert_before_record_key(int key, const T& value);
  void print_record_keys();

  void print();
  void clear();

private:
  struct Node
  {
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
  Node* head;
  Node* tail;
};


template<typename T>
void doubly_stack<T>::push(const T& value)
{
  Node* newNode = new Node(value, head, nullptr);

  if (head != nullptr)
    head->prev = newNode;
  else
    tail = newNode;

  head = newNode;
  size++;
}


template<typename T>
void doubly_stack<T>::pop()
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
T& doubly_stack<T>::top()
{
  if (empty())
  {
    static T dummy = T();
    return dummy;
  }

  return head->data;
}


template<typename T>
void doubly_stack<T>::push_bottom(const T& value)
{
  Node* newNode = new Node(value, nullptr, tail);

  if (tail != nullptr)
    tail->next = newNode;
  else
    head = newNode;

  tail = newNode;
  size++;
}


template<typename T>
void doubly_stack<T>::insert(size_t index, const T& value)
{
  if (index > size)
    return;

  if (index == 0)
  {
    push(value);
    return;
  }

  if (index == size)
  {
    push_bottom(value);
    return;
  }

  Node* current = head;

  for (size_t i = 0; i < index; i++)
    current = current->next;

  Node* previous = current->prev;
  Node* newNode = new Node(value, current, previous);

  previous->next = newNode;
  current->prev = newNode;
  size++;
}


template<typename T>
void doubly_stack<T>::insert_before_by_key(const T& key, const T& value)
{
  Node* current = head;
  size_t index = 0;

  while (current != nullptr && current->data != key)
  {
    current = current->next;
    index++;
  }

  if (current != nullptr)
    insert(index, value);
}


template<typename T>
void doubly_stack<T>::insert_after_by_key(const T& key, const T& value)
{
  Node* current = head;
  size_t index = 0;

  while (current != nullptr && current->data != key)
  {
    current = current->next;
    index++;
  }

  if (current != nullptr)
    insert(index + 1, value);
}


template<typename T>
void doubly_stack<T>::insert_few_elements(size_t index, const T* array, size_t count)
{
  if (index > size || count == 0 || array == nullptr)
    return;

  for (size_t i = count; i > 0; i--)
    insert(index, array[i - 1]);
}


template<typename T>
void doubly_stack<T>::erase(size_t index, size_t count)
{
  if (index >= size || count == 0 || count > size - index)
    return;

  Node* current = head;

  for (size_t i = 0; i < index; i++)
    current = current->next;

  Node* previous = current->prev;

  for (size_t i = 0; i < count; i++)
  {
    Node* temp = current;
    current = current->next;
    delete temp;
  }

  if (previous != nullptr)
    previous->next = current;
  else
    head = current;

  if (current != nullptr)
    current->prev = previous;
  else
    tail = previous;

  size -= count;
}


template<typename T>
void doubly_stack<T>::sort(bool reversed)
{
  if (size <= 1)
  {
    cout << "Сортировка не требуется: в стеке меньше двух элементов.\n";
    return;
  }

  doubly_stack<T> supportive;
  size_t step = 1;

  cout << "Сортировка методом вставок:\n";

  while (!empty())
  {
    T value = top();
    pop();

    while (!supportive.empty() &&
      ((!reversed && supportive.top() >= value) ||
        (reversed && supportive.top() <= value)))
    {
      push(supportive.top());
      supportive.pop();
    }

    supportive.push(value);

    cout << "Шаг " << step << ":\n";
    cout << "  Отсортированная часть (снизу вверх): ";

    Node* current = supportive.tail;
    while (current != nullptr)
    {
      cout << current->data << ' ';
      current = current->prev;
    }
    cout << '\n';

    cout << "  Остаток стека (сверху вниз): ";
    if (empty())
      cout << "(нет)\n";
    else
      print();

    step++;
  }

  while (!supportive.empty())
  {
    push(supportive.top());
    supportive.pop();
  }
}


template<typename T>
void doubly_stack<T>::insert_before_record_key(int key, const T& value)
{
  Node* current = head;
  size_t index = 0;

  // Этот метод используется с doubly_stack<Record>.
  while (current != nullptr && current->data.key != key)
  {
    current = current->next;
    index++;
  }

  if (current != nullptr)
    insert(index, value);
}


template<typename T>
void doubly_stack<T>::print_record_keys()
{
  Node* current = head;

  while (current != nullptr)
  {
    cout << current->data.key << ' ';
    current = current->next;
  }

  cout << '\n';
}


template<typename T>
void doubly_stack<T>::print()
{
  Node* current = head;

  while (current != nullptr)
  {
    cout << current->data << ' ';
    current = current->next;
  }

  cout << '\n';
}


template<typename T>
void doubly_stack<T>::clear()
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


// ============================================================================
// 3. ВЫВОД СОСТОЯНИЯ СТЕКОВ
// ============================================================================

void show_singly_stack(stack<int>& s, const char* operation)
{
  cout << "\n" << operation << '\n';
  cout << "Стек (сверху вниз): ";

  if (s.empty())
    cout << "(пусто)\n";
  else
    s.print();

  cout << "Количество элементов: " << s.get_size() << '\n';
}


void show_doubly_stack(doubly_stack<int>& s, const char* operation)
{
  cout << "\n" << operation << '\n';
  cout << "Стек (сверху вниз): ";

  if (s.empty())
    cout << "(пусто)\n";
  else
    s.print();

  cout << "Количество элементов: " << s.get_size() << '\n';
}


// ============================================================================
// 4. ДЕМОНСТРАЦИЯ ОДНОСВЯЗНОГО СТЕКА
// ============================================================================

void demonstrate_singly_stack()
{
  cout << "\n========== ОДНОСВЯЗНЫЙ СТЕК ==========" << '\n';

  stack<int> s;

  cout << "\n========== PUSH ==========" << '\n';
  s.push(40);
  show_singly_stack(s, "Добавление 40:");
  s.push(30);
  show_singly_stack(s, "Добавление 30:");
  s.push(20);
  show_singly_stack(s, "Добавление 20:");
  s.push(10);
  show_singly_stack(s, "Добавление 10:");

  cout << "\n========== TOP ==========" << '\n';
  cout << "Верхний элемент стека: " << s.top() << '\n';
  show_singly_stack(s, "После получения верхнего элемента:");

  cout << "\n========== POP ==========" << '\n';
  s.pop();
  show_singly_stack(s, "После удаления верхнего элемента:");
  s.push(10);
  show_singly_stack(s, "После повторного добавления 10:");

  cout << "\n========== PUSH BOTTOM ==========" << '\n';
  s.push_bottom(50);
  show_singly_stack(s, "Добавление 50 в конец стека:");

  cout << "\n========== INSERT ==========" << '\n';
  s.insert(2, 25);
  show_singly_stack(s, "Добавление 25 по индексу 2:");

  cout << "\n========== ДОБАВЛЕНИЕ ПО КЛЮЧУ ==========" << '\n';
  s.insert_before_by_key(30, 27);
  show_singly_stack(s, "Добавление 27 перед элементом 30:");
  s.insert_after_by_key(30, 35);
  show_singly_stack(s, "Добавление 35 после элемента 30:");

  cout << "\n========== INSERT FEW ELEMENTS ==========" << '\n';
  const int elements[] = { 11, 12, 13 };
  const size_t count = sizeof(elements) / sizeof(elements[0]);
  s.insert_few_elements(2, elements, count);
  show_singly_stack(s, "Добавление трех элементов начиная с индекса 2:");

  cout << "\n========== ERASE ==========" << '\n';
  s.erase(4, 2);
  show_singly_stack(s, "Удаление двух элементов начиная с индекса 4:");

  cout << "\n========== SORT ASCENDING ==========" << '\n';
  s.sort();
  show_singly_stack(s, "Сортировка по возрастанию:");

  cout << "\n========== SORT DESCENDING ==========" << '\n';
  s.sort(true);
  show_singly_stack(s, "Сортировка по убыванию:");

  cout << "\n========== ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ ==========" << '\n';
  stack<Record> records;
  records.push(Record{ 10 });
  records.push(Record{ 20 });
  records.push(Record{ 30 });
  records.push(Record{ 40 });

  cout << "Исходные ключи (сверху вниз): ";
  records.print_record_keys();

  records.erase(1, 2);
  cout << "После удаления двух записей со второго номера: ";
  records.print_record_keys();

  records.insert_before_record_key(40, Record{ 35 });
  cout << "После добавления ключа 35 перед ключом 40: ";
  records.print_record_keys();

  records.clear();
  cout << "Записи индивидуального задания удалены.\n";

  cout << "\n========== CLEAR ==========" << '\n';
  s.clear();
  show_singly_stack(s, "После уничтожения стека:");
}


// ============================================================================
// 5. ДЕМОНСТРАЦИЯ ДВУСВЯЗНОГО СТЕКА
// ============================================================================

void demonstrate_doubly_stack()
{
  cout << "\n========== ДВУСВЯЗНЫЙ СТЕК ==========" << '\n';

  doubly_stack<int> s;

  cout << "\n========== PUSH ==========" << '\n';
  s.push(40);
  show_doubly_stack(s, "Добавление 40:");
  s.push(30);
  show_doubly_stack(s, "Добавление 30:");
  s.push(20);
  show_doubly_stack(s, "Добавление 20:");
  s.push(10);
  show_doubly_stack(s, "Добавление 10:");

  cout << "\n========== TOP ==========" << '\n';
  cout << "Верхний элемент стека: " << s.top() << '\n';
  show_doubly_stack(s, "После получения верхнего элемента:");

  cout << "\n========== POP ==========" << '\n';
  s.pop();
  show_doubly_stack(s, "После удаления верхнего элемента:");
  s.push(10);
  show_doubly_stack(s, "После повторного добавления 10:");

  cout << "\n========== PUSH BOTTOM ==========" << '\n';
  s.push_bottom(50);
  show_doubly_stack(s, "Добавление 50 в конец стека:");

  cout << "\n========== INSERT ==========" << '\n';
  s.insert(2, 25);
  show_doubly_stack(s, "Добавление 25 по индексу 2:");

  cout << "\n========== ДОБАВЛЕНИЕ ПО КЛЮЧУ ==========" << '\n';
  s.insert_before_by_key(30, 27);
  show_doubly_stack(s, "Добавление 27 перед элементом 30:");
  s.insert_after_by_key(30, 35);
  show_doubly_stack(s, "Добавление 35 после элемента 30:");

  cout << "\n========== INSERT FEW ELEMENTS ==========" << '\n';
  const int elements[] = { 11, 12, 13 };
  const size_t count = sizeof(elements) / sizeof(elements[0]);
  s.insert_few_elements(2, elements, count);
  show_doubly_stack(s, "Добавление трех элементов начиная с индекса 2:");

  cout << "\n========== ERASE ==========" << '\n';
  s.erase(4, 2);
  show_doubly_stack(s, "Удаление двух элементов начиная с индекса 4:");

  cout << "\n========== SORT ASCENDING ==========" << '\n';
  s.sort();
  show_doubly_stack(s, "Сортировка по возрастанию:");

  cout << "\n========== SORT DESCENDING ==========" << '\n';
  s.sort(true);
  show_doubly_stack(s, "Сортировка по убыванию:");

  cout << "\n========== ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ ==========" << '\n';
  doubly_stack<Record> records;
  records.push(Record{ 10 });
  records.push(Record{ 20 });
  records.push(Record{ 30 });
  records.push(Record{ 40 });

  cout << "Исходные ключи (сверху вниз): ";
  records.print_record_keys();

  records.erase(1, 2);
  cout << "После удаления двух записей со второго номера: ";
  records.print_record_keys();

  records.insert_before_record_key(40, Record{ 35 });
  cout << "После добавления ключа 35 перед ключом 40: ";
  records.print_record_keys();

  records.clear();
  cout << "Записи индивидуального задания удалены.\n";

  cout << "\n========== CLEAR ==========" << '\n';
  s.clear();
  show_doubly_stack(s, "После уничтожения стека:");
}


int main()
{
  setlocale(LC_ALL, "ru");

  demonstrate_singly_stack();
  demonstrate_doubly_stack();

  cout << "\nПрограмма завершена!\n";
  return 0;
}
