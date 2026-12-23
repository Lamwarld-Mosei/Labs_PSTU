#include <iostream>
#include <clocale>

using namespace std;

// Запись для индивидуального задания: ключевое поле имеет тип int.
struct Record
{
  int key;
};

// Получение ключа как для обычного int, так и для записи Record.
int get_key(const int& value)
{
  return value;
}

int get_key(const Record& value)
{
  return value.key;
}

ostream& operator<<(ostream& output, const Record& value)
{
  output << value.key;
  return output;
}

template<typename T>
struct list
{
public:
  list() : size(0), tail(nullptr), head(nullptr) {}
  ~list() { clear(); }

  void push_front(const T& value);
  void push_back(const T& value);

  void insert(const size_t index, const T& value);

  void insert_few_elements(const size_t index, const T* array, const size_t& count);
  void erase(const size_t index, const size_t count);

  // Поиск выполняется по целочисленному ключу.
  void insert_after_by_key(const int key, const T& value);
  void insert_before_by_key(const int key, const T& value);

  void print() const;

  void sort(bool reversed = false);
  void double_list();
  void clear();

  inline size_t get_size() const { return size; }
  inline bool empty() const { return head == nullptr; }

private:
  struct Node
  {
    Node* prev;
    Node* next;
    T data;

    Node(const T& data, Node* next = nullptr, Node* prev = nullptr)
      : prev(prev), next(next), data(data)
    {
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

  // Для двусвязного списка можно начать поиск с ближайшего конца.
  if (index <= this->size / 2)
  {
    for (size_t i = 0; i < index - 1; i++)
      current = current->next;
  }
  else
  {
    current = this->tail;
    for (size_t i = index; i < this->size; i++)
      current = current->prev;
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
  if (index > this->size || count == 0 || array == nullptr)
    return;

  else if (index == 0)
  {
    // Вставка с конца массива сохраняет исходный порядок элементов.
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
  if (index >= this->size || count == 0 || count > this->size - index)
    return;

  Node* prevNode = nullptr;
  Node* current = this->head;

  // Поиск начинается с ближайшего конца списка.
  if (index <= this->size / 2)
  {
    for (size_t i = 0; i < index; i++)
      current = current->next;
    prevNode = current->prev;
  }
  else
  {
    current = this->tail;
    for (size_t i = this->size - 1; i > index; i--)
      current = current->prev;
    prevNode = current->prev;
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
void list<T>::insert_after_by_key(const int key, const T& value)
{
  Node* current = this->head;

  while (current != nullptr && get_key(current->data) != key)
    current = current->next;

  if (current == nullptr)
    return;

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
void list<T>::insert_before_by_key(const int key, const T& value)
{
  Node* current = this->head;

  while (current != nullptr && get_key(current->data) != key)
    current = current->next;

  if (current == nullptr)
    return;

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
void list<T>::print() const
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
  if (this->size <= 1)
    return;

  Node* sortedHead = nullptr;
  Node* sortedTail = nullptr;
  Node* current = this->head;
  size_t step = 0;

  cout << (reversed
    ? "Пошаговая сортировка по убыванию:\n"
    : "Пошаговая сортировка по возрастанию:\n");

  while (current != nullptr)
  {
    Node* nextNode = current->next;

    if (sortedHead == nullptr ||
      (!reversed && get_key(current->data) < get_key(sortedHead->data)) ||
      (reversed && get_key(current->data) > get_key(sortedHead->data)))
    {
      current->next = sortedHead;
      current->prev = nullptr;

      if (sortedHead != nullptr)
        sortedHead->prev = current;

      sortedHead = current;
      if (sortedTail == nullptr)
        sortedTail = current;
    }
    else if ((!reversed && get_key(current->data) >= get_key(sortedTail->data)) ||
      (reversed && get_key(current->data) <= get_key(sortedTail->data)))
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
        ((!reversed && get_key(current->data) >= get_key(search->next->data)) ||
          (reversed && get_key(current->data) <= get_key(search->next->data))))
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
    step++;

    // Вывод состояния после каждой вставки очередного узла.
    cout << "Шаг " << step << ":\n";
    cout << "  Отсортированная часть: ";
    for (Node* temp = sortedHead; temp != nullptr; temp = temp->next)
      cout << temp->data << ' ';
    cout << "\n  Необработанная часть: ";
    for (Node* temp = current; temp != nullptr; temp = temp->next)
      cout << temp->data << ' ';
    cout << "\n\n";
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
    T value = current->data;
    current = current->next;
    push_back(value);
  }
}


int main()
{
  setlocale(LC_ALL, "ru");

  list<int> myList;

  // Функция для вывода состояния списка после операции.
  auto show = [&myList](const char* operation)
    {
      cout << "\n" << operation << '\n';
      cout << "Список: ";

      if (myList.empty())
        cout << "(пусто)\n";
      else
        myList.print();

      cout << "Количество элементов: " << myList.get_size() << '\n';
    };

  // 1. Добавление элементов в начало и конец.
  cout << "\n========== ДОБАВЛЕНИЕ ЭЛЕМЕНТОВ ==========" << '\n';
  myList.push_front(30);
  show("Добавление 30 в начало:");
  myList.push_front(10);
  show("Добавление 10 в начало:");
  myList.push_back(50);
  show("Добавление 50 в конец:");
  myList.push_back(20);
  show("Добавление 20 в конец:");

  // 2. Добавление элемента по индексу (индексация с нуля).
  cout << "\n========== ДОБАВЛЕНИЕ ПО ИНДЕКСУ ==========" << '\n';
  myList.insert(2, 40);
  show("Добавление 40 по индексу 2:");

  // 3. Добавление перед и после элемента с заданным ключом.
  cout << "\n========== ДОБАВЛЕНИЕ ПО КЛЮЧУ ==========" << '\n';
  myList.insert_before_by_key(40, 35);
  show("Добавление 35 перед элементом с ключом 40:");
  myList.insert_after_by_key(40, 45);
  show("Добавление 45 после элемента с ключом 40:");

  // 4. Добавление K элементов начиная с заданного индекса.
  cout << "\n========== ДОБАВЛЕНИЕ K ЭЛЕМЕНТОВ ==========" << '\n';
  const int elements[] = { 12, 15, 18 };
  const size_t count = sizeof(elements) / sizeof(elements[0]);
  myList.insert_few_elements(2, elements, count);
  show("Добавление трех элементов начиная с индекса 2:");

  // 5. Удаление K элементов начиная с заданного индекса.
  cout << "\n========== УДАЛЕНИЕ K ЭЛЕМЕНТОВ ==========" << '\n';
  myList.erase(4, 2);
  show("Удаление двух элементов начиная с индекса 4:");

  // 6. Сортировка вставками с выводом каждого шага.
  cout << "\n========== СОРТИРОВКА ==========" << '\n';
  myList.sort();
  show("Итоговая сортировка по возрастанию:");
  myList.sort(true);
  show("Итоговая сортировка по убыванию:");

  // 7. Сохраненная дополнительная операция из первоначального кода.
  cout << "\n========== УДВОЕНИЕ СПИСКА ==========" << '\n';
  myList.double_list();
  show("После удвоения списка:");

  // 8. Очистка списка.
  cout << "\n========== УНИЧТОЖЕНИЕ СПИСКА ==========" << '\n';
  myList.clear();
  show("После уничтожения списка:");

  // 9. Индивидуальное задание: список записей с ключевым полем int.
  cout << "\n========== ИНДИВИДУАЛЬНОЕ ЗАДАНИЕ: RECORD ==========" << '\n';
  list<Record> records;
  records.push_back({ 10 });
  records.push_back({ 20 });
  records.push_back({ 30 });
  records.push_back({ 40 });

  cout << "Исходный список записей (ключи): ";
  records.print();

  const size_t startNumber = 2; // Нумерация задания начинается с единицы.
  const size_t deleteCount = 2;
  records.erase(startNumber - 1, deleteCount);

  cout << "После удаления " << deleteCount
    << " записей, начиная с номера " << startNumber << ": ";
  records.print();

  records.insert_before_by_key(40, Record{ 35 });
  cout << "После добавления записи с ключом 35 перед ключом 40: ";
  records.print();

  records.clear();

  cout << "\nПрограмма завершена!\n";
  return 0;
}
