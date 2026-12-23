#include <iostream>
#include <cstdarg>

using namespace std;

// 1. Функция с умалчиваемыми параметрами.
// Структура хранит фамилию, курс и группу студента.
struct Student
{
  const char* surname;
  int course;
  const char* group;
};

void printStudent(const char* surname = "Иванов", int course = 3, const char* group = "ПИ-31")
{
  Student student;
  student.surname = surname;
  student.course = course;
  student.group = group;

  cout << "Фамилия: " << student.surname << endl;
  cout << "Курс: " << student.course << endl;
  cout << "Группа: " << student.group << endl;
  cout << endl;
}

// 2. Функция с переменным числом параметров.
// Первый параметр count задаёт количество чисел.
int countEven(int count, ...)
{
  va_list args;
  va_start(args, count);

  int evenCount = 0;

  for (int i = 0; i < count; i++)
  {
    int value = va_arg(args, int);

    if (value % 2 == 0)
    {
      evenCount++;
    }
  }

  va_end(args);
  return evenCount;
}

// 3. Перегруженные функции: поиск максимального элемента массива.
char maxElement(const char arr[], int size)
{
  char max = arr[0];

  for (int i = 1; i < size; i++)
  {
    if (arr[i] > max)
    {
      max = arr[i];
    }
  }

  return max;
}

int maxElement(const int arr[], int size)
{
  int max = arr[0];

  for (int i = 1; i < size; i++)
  {
    if (arr[i] > max)
    {
      max = arr[i];
    }
  }

  return max;
}

double maxElement(const double arr[], int size)
{
  double max = arr[0];

  for (int i = 1; i < size; i++)
  {
    if (arr[i] > max)
    {
      max = arr[i];
    }
  }

  return max;
}

// 4. Шаблон функции для поиска максимального элемента массива.
template <class T>
T maxElementTemplate(const T arr[], int size)
{
  T max = arr[0];

  for (int i = 1; i < size; i++)
  {
    if (arr[i] > max)
    {
      max = arr[i];
    }
  }

  return max;
}

int main()
{
  setlocale(LC_ALL, "ru");
  cout << "1. Функция с умалчиваемыми параметрами" << endl;

  cout << "Все параметры заданы явно:" << endl;
  printStudent("Петров", 3, "ПИ-31");

  cout << "Все параметры опущены:" << endl;
  printStudent();

  cout << "Часть параметров задана явно:" << endl;
  printStudent("Сидоров", 2);

  cout << "2. Функция с переменным числом параметров" << endl;

  cout << "Количество чётных чисел: "
    << countEven(6, 1, 2, 3, 4, 5, 6) << endl;

  cout << "Количество чётных чисел: "
    << countEven(4, 10, 7, 8, 9) << endl;
  cout << endl;

  char letters[] = { 'a', 'z', 'm', 'b' };
  int numbers[] = { 4, 12, 7, 25, 3 };
  double values[] = { 2.5, 8.7, 1.4, 6.2 };

  cout << "3. Перегруженные функции" << endl;
  cout << "Максимальный элемент массива char: "
    << maxElement(letters, 4) << endl;
  cout << "Максимальный элемент массива int: "
    << maxElement(numbers, 5) << endl;
  cout << "Максимальный элемент массива double: "
    << maxElement(values, 4) << endl;
  cout << endl;

  cout << "4. Шаблон функции" << endl;
  cout << "Максимальный элемент массива char: "
    << maxElementTemplate(letters, 4) << endl;
  cout << "Максимальный элемент массива int: "
    << maxElementTemplate(numbers, 5) << endl;
  cout << "Максимальный элемент массива double: "
    << maxElementTemplate(values, 4) << endl;

  return 0;
}
