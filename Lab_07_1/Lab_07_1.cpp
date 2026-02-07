#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

void Create(int** R, const int rowCount, const int colCount, const int Low, const int High);
void Print(int** R, const int rowCount, const int colCount);
void Sort(int** R, const int rowCount, const int colCount);
void Change(int** R, const int col1, const int col2, const int rowCount);
void Calc(int** R, const int rowCount, const int colCount, int& S, int& k);

int main() {
    
    srand((unsigned)time(NULL));

    const int Low = -12;
    const int High = 37;
    const int rowCount = 7;
    const int colCount = 9;
    
    // Динамічне виділення пам'яті для матриці R
    int** R = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        R[i] = new int[colCount];

    // 1. Формування матриці R випадковими числами
    Create(R, rowCount, colCount, Low, High);
    cout << "Initial matrix R:" << endl;
    Print(R, rowCount, colCount);

    // 2. Впорядкування стовпчиків за ключами (рядки 0, 1, 2)
    Sort(R, rowCount, colCount);
    cout << "Sorted matrix R (by row keys):" << endl;
    Print(R, rowCount, colCount);

    // 3. Обчислення суми та кількості за критерієм
    int S = 0;
    int k = 0;
    Calc(R, rowCount, colCount, S, k);

    cout << "Sum of elements (S) = " << S << endl;
    cout << "Number of elements (k) = " << k << endl;
    cout << "Final modified matrix R:" << endl;
    Print(R, rowCount, colCount);

    // Звільнення пам'яті 
    for (int i = 0; i < rowCount; i++)
        delete[] R[i];
    delete[] R;

    return 0;
}

// Функція створення матриці
void Create(int** R, const int rowCount, const int colCount, const int Low, const int High) 
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            R[i][j] = Low + rand() % (High - Low + 1);
}

// Функція виведення матриці 
void Print(int** R, const int rowCount, const int colCount) 
{
    cout << endl;
    for (int i = 0; i < rowCount; i++) 
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(4) << R[i][j];
        cout << endl;
    }
    cout << endl;
}

// Функція сортування стовпчиків за трьома ключами
void Sort(int** R, const int rowCount, const int colCount) 
{
    for (int j0 = 0; j0 < colCount - 1; j0++) 
    {
        for (int j1 = 0; j1 < colCount - j0 - 1; j1++) 
        {
            // Ключі: 1-й рядок (R[0]), 2-й рядок (R[1]), 3-й рядок (R[2]) за зростанням
            if ((R[0][j1] > R[0][j1 + 1]) ||
                (R[0][j1] == R[0][j1 + 1] && R[1][j1] > R[1][j1 + 1]) ||
                (R[0][j1] == R[0][j1 + 1] && 
                 R[1][j1] == R[1][j1 + 1] && 
                 R[2][j1] > R[2][j1 + 1])) 
            {
                Change(R, j1, j1 + 1, rowCount);
            }
        }
    }
}

// Функція перестановки стовпчиків
void Change(int** R, const int col1, const int col2, const int rowCount) {
    int tmp;
    for (int i = 0; i < rowCount; i++) 
    {
        tmp = R[i][col1];
        R[i][col1] = R[i][col2];
        R[i][col2] = tmp;
    }
}

// Функція обчислення та модифікації матриці
void Calc(int** R, const int rowCount, const int colCount, int& S, int& k) 
{
    S = 0;
    k = 0;
    for (int i = 0; i < rowCount; i++) 
    {
        for (int j = 0; j < colCount; j++) 
        {
            // Критерій: додатні АБО не кратні 3
            if (R[i][j] > 0 || !(R[i][j] % 3 == 0)) 
            {
                S += R[i][j];
                k++;
                R[i][j] = 0; // Заміна на нуль за умовою
            }
        }
    }
}