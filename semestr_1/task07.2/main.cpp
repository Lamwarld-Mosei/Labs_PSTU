#include <iostream>
#include <clocale>

using namespace std;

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
	cout << "Вводите элементы: " << '\n';

	for (int i = 0; i < size; i++)
	{
		int temp;
		cin >> temp;
		array[i] = temp;
	}
}

void replaceEvenNumbers(int*& array, const int& size)
{
	for (int i = 0; i < size; i++)
	{
		if (array[i] % 2 == 0)
		{
			if (i == 0 || i == size - 1)
			{
				int temp = array[i];
				array[i] = 0;
			}
			else
			{
				int temp = array[i - 1] + array[i + 1];
				array[i] = temp;
			}
		}
	}
}

int main()
{
	setlocale(LC_ALL, "ru");

	cout << "Введите количество элементов: ";
	int size;
	cin >> size;

	int* array = new int[size];
	fillArray(array, size);
	printArray(array, size);

	replaceEvenNumbers(array, size);
	printArray(array, size);

	delete[] array;
	array = nullptr;

	return 0;
}