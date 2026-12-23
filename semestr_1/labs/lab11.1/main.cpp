#include <iostream>
#include <clocale>   // добавлено для setlocale

using namespace std;

// Дополнительная структура только для выполнения индивидуального задания № 9.
// Основная часть программы по-прежнему работает с forward_list<int>.
struct Record
{
  int key;

  Record(int key = 0) : key(key) {}

  bool operator!=(const Record& other) const
  {
    return this->key != other.key;
  }
};

// Вывод ключевого поля записи.
ostream& operator<<(ostream& out, const Record& record)
{
  out << record.key;
  return out;
}

template<typename T>
struct forward_list
{
public:
  forward_list() : size(0), tail(nullptr), head(nullptr) {}
  ~forward_list() { clear(); }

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
void forward_list<T>::insert(size_t index, const T& value)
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
void forward_list<T>::clear()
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
void forward_list<T>::push_front(const T& value)
{
  this->head = new Node(value, this->head);

  if (this->size == 0)
  {
    this->tail = this->head;
  }

  this->size++;
}


template <typename T>
void forward_list<T>::push_back(const T& value)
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
void forward_list<T>::insert_few_elements(size_t index, const T* array, const size_t& count)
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
void forward_list<T>::erase(const size_t index, const size_t count)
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
void forward_list<T>::insert_after_by_key(const T& key, const T& value)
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
void forward_list<T>::insert_before_by_key(const T& key, const T& value)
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
void forward_list<T>::print()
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
void forward_list<T>::sort(bool reversed)
{
  if (this->size <= 1) return;

  Node* sortedHead = nullptr;
  Node* sortedTail = nullptr;
  Node* current = this->head;

  // ДОБАВЛЕНО: счётчик и вывод каждого шага сортировки.
  size_t step = 0;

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

    // ДОБАВЛЕНО: вывод отсортированной и ещё не обработанной частей.
    ++step;
    cout << "Шаг " << step << ": отсортированная часть: ";
    Node* printCurrent = sortedHead;
    while (printCurrent != nullptr)
    {
      cout << printCurrent->data << ' ';
      printCurrent = printCurrent->next;
    }

    cout << " | осталось: ";
    printCurrent = nextNode;
    while (printCurrent != nullptr)
    {
      cout << printCurrent->data << ' ';
      printCurrent = printCurrent->next;
    }
    cout << '\n';

    current = nextNode;
  }

  this->head = sortedHead;
  this->tail = sortedTail;
}


template <typename T>
void forward_list<T>::double_list()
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

  forward_list<int> list;

  // Функция для красивого вывода результатов
  auto show = [&list](const char* operation)
    {
      cout << "\n" << operation << '\n';
      cout << "Список: ";

      if (list.empty())
        cout << "(пусто)\n";
      else
        list.print();

      cout << "Количество элементов: " << list.get_size() << '\n';
    };


  // ==================================================
  // 1. ДОБАВЛЕНИЕ ЭЛЕМЕНТОВ В НАЧАЛО И КОНЕЦ
  // ==================================================

  cout << "\n========== ДОБАВЛЕНИЕ ЭЛЕМЕНТОВ ==========\n";

  list.push_front(30);
  show("Добавление 30 в начало:");

  list.push_front(10);
  show("Добавление 10 в начало:");

  list.push_back(50);
  show("Добавление 50 в конец:");

  list.push_back(20);
  show("Добавление 20 в конец:");


  // ==================================================
  // 2. ДОБАВЛЕНИЕ ЭЛЕМЕНТА ПО ИНДЕКСУ
  // ==================================================

  cout << "\n========== ДОБАВЛЕНИЕ ПО ИНДЕКСУ ==========\n";

  list.insert(2, 40);
  show("Добавление 40 по индексу 2:");


  // ==================================================
  // 3. ДОБАВЛЕНИЕ ПЕРЕД И ПОСЛЕ ЗАДАННОГО ЭЛЕМЕНТА
  // ==================================================

  cout << "\n========== ДОБАВЛЕНИЕ ПО КЛЮЧУ ==========\n";

  list.insert_before_by_key(40, 35);
  show("Добавление 35 перед элементом 40:");

  list.insert_after_by_key(40, 45);
  show("Добавление 45 после элемента 40:");


  // ==================================================
  // 4. ДОБАВЛЕНИЕ K ЭЛЕМЕНТОВ С ЗАДАННОГО ИНДЕКСА
  // ==================================================

  cout << "\n========== ДОБАВЛЕНИЕ K ЭЛЕМЕНТОВ ==========\n";

  const int elements[] = { 12, 15, 18 };
  const size_t count = sizeof(elements) / sizeof(elements[0]);

  list.insert_few_elements(2, elements, count);
  show("Добавление трех элементов начиная с индекса 2:");


  // ==================================================
  // 5. УДАЛЕНИЕ K ЭЛЕМЕНТОВ С ЗАДАННОГО ИНДЕКСА
  // ==================================================

  cout << "\n========== УДАЛЕНИЕ K ЭЛЕМЕНТОВ ==========\n";

  list.erase(4, 2);
  show("Удаление двух элементов начиная с индекса 4:");


  // ==================================================
  // 6. СОРТИРОВКА ПО ВОЗРАСТАНИЮ
  // ==================================================

  cout << "\n========== СОРТИРОВКА ==========\n";

  list.sort();
  show("Сортировка по возрастанию:");


  // ==================================================
  // 7. СОРТИРОВКА ПО УБЫВАНИЮ
  // ==================================================

  list.sort(true);
  show("Сортировка по убыванию:");


  // ==================================================
  // 8. УДВОЕНИЕ СПИСКА
  // ==================================================

  cout << "\n========== УДВОЕНИЕ СПИСКА ==========\n";

  list.double_list();
  show("После удвоения списка:");


  // ==================================================
  // 9. ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ: СПИСОК ЗАПИСЕЙ С КЛЮЧОМ int
  // ==================================================
  // Основной список выше оставлен без изменения (forward_list<int>).
  // Для индивидуального задания используется отдельный список записей.

  cout << "\n========== ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ № 9 ==========\n";

  forward_list<Record> records;
  records.push_back(Record(10));
  records.push_back(Record(20));
  records.push_back(Record(30));
  records.push_back(Record(40));

  cout << "Исходный список записей (ключи): ";
  records.print();

  // Нумерация в задании начинается с 1: удаляем 2 записи со второго номера.
  // В методе erase используется индекс с 0, поэтому номер 2 соответствует индексу 1.
  records.erase(1, 2);
  cout << "После удаления двух записей, начиная со второго номера: ";
  records.print();

  // Добавляем запись с ключом 35 перед записью с ключом 40.
  records.insert_before_by_key(Record(40), Record(35));
  cout << "После добавления ключа 35 перед ключом 40: ";
  records.print();

  cout << "Количество записей: " << records.get_size() << '\n';
  records.clear();


  // ==================================================
  // 10. УНИЧТОЖЕНИЕ ОСНОВНОГО СПИСКА
  // ==================================================

  cout << "\n========== УНИЧТОЖЕНИЕ СПИСКА ==========\n";

  list.clear();
  show("После уничтожения списка:");

  cout << "\nПрограмма завершена!\n";

  return 0;
}
