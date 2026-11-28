#include <iostream>
#include <string>
#include <clocale>
#include <ctime>
#include <random>

using namespace std;

void printArray(int*& array, const int& size);
void moveElementsArray(int*& array_first, int*& array_second, const int& size_array_second);
void fillArray(int*& array, const int& size, const int from_where_start_filling);

void decreaseSizeArray(int*& array, int count_decrease, int& size)
{
	if (size - count_decrease <= 0)
	{
		cout << "Нельзя столько удалить" << '\n';
		return;
	}
	size -= count_decrease;

	int* temp = array;
	array = new int[size];

	moveElementsArray(temp, array, size);

	delete[] temp;
	temp = nullptr;

	cout << "Размер массива сейчас: " << size << "\n\n";
	printArray(array, size);
	cout << "===========================" << '\n';
}

void increaseSizeArray(int*& array, int count_increase, int& size)
{
	size += count_increase;

	int* temp = array;
	array = new int[size];

	moveElementsArray(temp, array, size);

	delete[] temp;
	temp = nullptr;

	cout << "Размер массива сейчас: " << size << "\n\n";
	fillArray(array, size, size - count_increase);
	printArray(array, size);
	cout << "===========================" << '\n';
}

void printArray(int*& array, const int& size)
{
	cout << "Вывод массива: ";
	for (int i = 0; i < size; i++)
	{
		cout << array[i] << " ";
	}

	cout << '\n';
}

void fillArray(int*& array, const int& size)
{
	for (int i = 0; i < size; i++)
	{
		array[i] = rand() % 20;
	}
}

void fillArray(int*& array, const int& size, const int from_where_start_filling)
{
	for (int i = from_where_start_filling; i < size; i++)
	{
		array[i] = rand() % 20;
	}
}

void moveElementsArray(int*& array_first, int*& array_second, const int& size_array_second)
{
	for (int i = 0; i < size_array_second; i++)
	{
		array_second[i] = array_first[i];
	}
}

int main()
{
	setlocale(LC_ALL, "ru");

	int size;
	cout << "Введите размер: ";
	cin >> size;

	int* arr = new int[size];
	fillArray(arr, size);
	printArray(arr, size);

	int count_decrease;
	cout << "Введите насколько уменьшить: ";
	cin >> count_decrease;
	decreaseSizeArray(arr, count_decrease, size);

	int count_increase;
	cout << "Введите насколько увеличить: ";
	cin >> count_increase;
	increaseSizeArray(arr, count_increase, size);

	return 0;
}