#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

void Create(int** R, const int rowCount, const int colCount, const int Low, const int High);
void Print(int** R, const int rowCount, const int colCount);
void Sort(int** R, const int rowCount, const int colCount);
void Change(int** R, const int col1, const int col2, const int rowCount);
void Calc(int** R, const int rowCount, const int colCount, int& S, int& k);

int main()
{
    srand((unsigned)time(NULL));

    int Low = -6;
    int High = 31;
    int rowCount = 7;
    int colCount = 5;

    int** R = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        R[i] = new int[colCount];

    Create(R, rowCount, colCount, Low, High);
    Print(R, rowCount, colCount);

    Sort(R, rowCount, colCount);
    Print(R, rowCount, colCount);

    int S = 0;
    int k = 0;
    Calc(R, rowCount, colCount, S, k);

    cout << "S = " << S << endl;
    cout << "k = " << k << endl;

    Print(R, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] R[i];
    delete[] R;

    return 0;
}

void Create(int** R, const int rowCount, const int colCount, const int Low, const int High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            R[i][j] = Low + rand() % (High - Low + 1);
}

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

void Sort(int** R, const int rowCount, const int colCount)
{
    for (int step = 0; step < colCount - 1; step++)
        for (int j = 0; j < colCount - step - 1; j++)
        {
            bool needSwap = false;

            // 1) перший рядок: ↑ (за зростанням)
            if (R[0][j] > R[0][j + 1])
                needSwap = true;

            // 2) якщо однакові → другий рядок ↑
            else if (R[0][j] == R[0][j + 1] &&
                     R[1][j] > R[1][j + 1])
                needSwap = true;

            // 3) якщо ще однакові → третій рядок ↓ (за спаданням)
            else if (R[0][j] == R[0][j + 1] &&
                     R[1][j] == R[1][j + 1] &&
                     R[2][j] < R[2][j + 1])
                needSwap = true;

            if (needSwap)
                Change(R, j, j + 1, rowCount);
        }
}

void Change(int** R, const int col1, const int col2, const int rowCount)
{
    for (int i = 0; i < rowCount; i++)
        std::swap(R[i][col1], R[i][col2]);
}

// --- Критерій: додатні елементи, крім тих, де i%3==0 або j%3==0 ---
void Calc(int** R, const int rowCount, const int colCount, int& S, int& k)
{
    S = 0;
    k = 0;

    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
        {
            bool indexMultiple3 = (i % 3 == 0) || (j % 3 == 0);

            if (R[i][j] > 0 && !indexMultiple3)
            {
                S += R[i][j];
                k++;
                R[i][j] = 0;  
            }
        }
}
