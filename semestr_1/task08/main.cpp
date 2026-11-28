#include <iostream>
#include <cmath>
#include <clocale>

using namespace std;

void fillArray(int**& array, int& size1, int& size2)
{
    int r = min({ size1, size2, size1 - (size1 - 1) % 2, size2 - (size2 - 1) % 2 });

    for (int i = 0; i < size1; i++)
    {
        for (int j = 0; j < size2; j++)
        {
            array[i][j] = 0;
        }
    }

    int l = 0;
    int j = 0;
    for (int i = 0; i < (r / 2) + 1; i++)
    {
        for (int k = 0; k < (r / 2) - i; k++)
        {
            array[i][j++] = 0;
        }
        for (int k = 0; k < i * 2 + 1; k++)
        {
            array[i][j++] = 1;
        }
        for (int k = 0; k < (r / 2) - i; k++);
        {
            array[i][j++] = 0;
        }

        j = 0;
        l = i;
    }


    for (int i = l + 1; i < r; i++)
    {
        l--;
        for (int k = 0; k < r; k++)
        {
            array[i][j++] = array[l][j];
        }
        j = 0;
    }
}

void printArray(int**& array, int& size1, int& size2)
{
    for (int i = 0; i < size1; i++)
    {
        for (int j = 0; j < size2; j++)
        {
            cout << array[i][j];
        }
        cout << '\n';
    }

}

int main()
{
    setlocale(LC_ALL, "ru");

    cout << "Введите первый размер: ";
    int size1;
    cin >> size1;

    cout << "Введите второй размер: ";
    int size2;
    cin >> size2;

    int** array = new int* [size1];

    for (int i = 0; i < size1; i++)
    {
        array[i] = new int[size2];
    }

    fillArray(array, size1, size2);
    printArray(array, size1, size2);

    return 0;
}