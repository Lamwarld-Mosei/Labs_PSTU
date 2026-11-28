#include <iostream>
#include <clocale>
#include <cmath>

using namespace std;

int main()
{
    setlocale(LC_ALL, "ru");

    int n;
    cout << "Введите размер: ";
    cin >> n;

    int c = n / 2;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            int d = abs(i - c) + abs(j - c);

            if (d == c)
                cout << "1";
            else if (d < c)
                cout << "0";
            else
                cout << " ";
        }

        cout << endl;
    }

    return 0;
}