// Lab_7_3_рек.cpp
// < Гузик Микола >
// Лабораторна робота № 7.3.рек.
// Опрацювання динамічних багатовимірних масивів
// Варіант 15

#include <iostream>
#include <iomanip>
#include <ctime>

using namespace std;

// Прототипи рекурсивних функцій
void CreateRows(int** a, int k, int n, int Low, int High, int rowNo);
void CreateRow(int** a, int rowNo, int n, int Low, int High, int colNo);
void PrintRows(int** a, int k, int n, int rowNo);
void PrintRow(int** a, int rowNo, int n, int colNo);

// Завдання 1 (Рекурсія)
bool CheckZeroInCol(int** a, int k, int colNo, int rowNo);
int FindFirstZeroColRec(int** a, int k, int n, int colNo);

// Завдання 2 (Рекурсія)
int CalcCharRec(int* row, int n, int colNo, int currentSum);
void SwapRows(int** a, int row1, int row2);
void SortInnerLoop(int** a, int k, int n, int j);
void SortOuterLoop(int** a, int k, int n, int i);

// Допоміжні
void FreeRows(int** a, int k, int i);

int main() {
    srand((unsigned)time(NULL));
    int k, n;
    cout << "Enter rows count (k): "; cin >> k;
    cout << "Enter cols count (n): "; cin >> n;

    int** a = new int* [k];
    for (int i = 0; i < k; i++) a[i] = new int[n];

    CreateRows(a, k, n, -20, 20, 0);
    cout << "Original Matrix:" << endl;
    PrintRows(a, k, n, 0);

    // --- Завдання 1 ---
    int zeroCol = FindFirstZeroColRec(a, k, n, 0);
    if (zeroCol != -1)
        cout << "First column with zero index: " << zeroCol << endl;
    else
        cout << "No zero elements found." << endl;

    // --- Завдання 2 ---
    cout << "\nSorting rows (recursive)..." << endl;
    SortOuterLoop(a, k, n, 0);

    PrintRows(a, k, n, 0);

    FreeRows(a, k, 0);
    delete[] a;
    return 0;
}

// --- Реалізація ---

// Створення
void CreateRow(int** a, int rowNo, int n, int Low, int High, int colNo) {
    a[rowNo][colNo] = Low + rand() % (High - Low + 1);
    if (colNo < n - 1) CreateRow(a, rowNo, n, Low, High, colNo + 1);
}
void CreateRows(int** a, int k, int n, int Low, int High, int rowNo) {
    CreateRow(a, rowNo, n, Low, High, 0);
    if (rowNo < k - 1) CreateRows(a, k, n, Low, High, rowNo + 1);
}

// Вивід
void PrintRow(int** a, int rowNo, int n, int colNo) {
    cout << setw(5) << a[rowNo][colNo];
    if (colNo < n - 1) PrintRow(a, rowNo, n, colNo + 1);
}
void PrintRows(int** a, int k, int n, int rowNo) {
    PrintRow(a, rowNo, n, 0);
    // Вивід характеристики для перевірки
    cout << " | Char: " << CalcCharRec(a[rowNo], n, 0, 0) << endl;
    if (rowNo < k - 1) PrintRows(a, k, n, rowNo + 1);
}

// Завдання 1: Пошук стовпця з нулем
// Перевіряє один стовпець (пробігає по рядках)
bool CheckZeroInCol(int** a, int k, int colNo, int rowNo) {
    if (a[rowNo][colNo] == 0) return true;
    if (rowNo < k - 1) return CheckZeroInCol(a, k, colNo, rowNo + 1);
    return false;
}
// Перебирає стовпці
int FindFirstZeroColRec(int** a, int k, int n, int colNo) {
    if (colNo >= n) return -1; // Дійшли до кінця, не знайшли
    if (CheckZeroInCol(a, k, colNo, 0)) return colNo; // Знайшли
    return FindFirstZeroColRec(a, k, n, colNo + 1); // Шукаємо далі
}

// Завдання 2: Сортування
// Характеристика рядка
int CalcCharRec(int* row, int n, int colNo, int currentSum) {
    if (row[colNo] < 0 && row[colNo] % 2 == 0) currentSum += row[colNo];
    if (colNo < n - 1) return CalcCharRec(row, n, colNo + 1, currentSum);
    return currentSum;
}

void SortInnerLoop(int** a, int k, int n, int j) {
    if (CalcCharRec(a[j], n, 0, 0) < CalcCharRec(a[j + 1], n, 0, 0)) {
        int* temp = a[j];
        a[j] = a[j + 1];
        a[j + 1] = temp;
    }
    if (j < k - 2) SortInnerLoop(a, k, n, j + 1); // j йде до k-i-1, спрощено до k-2 для рекурсії без i
}

// Імітація зовнішнього і внутрішнього циклів Bubble Sort
void SortOuterLoopHelper(int** a, int k, int n, int i, int j) {
    // Внутрішній прохід
    if (j < k - 1 - i) {
        if (CalcCharRec(a[j], n, 0, 0) < CalcCharRec(a[j + 1], n, 0, 0)) {
            int* temp = a[j];
            a[j] = a[j + 1];
            a[j + 1] = temp;
        }
        SortOuterLoopHelper(a, k, n, i, j + 1);
    }
}

void SortOuterLoop(int** a, int k, int n, int i) {
    SortOuterLoopHelper(a, k, n, i, 0); // Запуск внутрішнього циклу
    if (i < k - 1) SortOuterLoop(a, k, n, i + 1);
}

void FreeRows(int** a, int k, int i) {
    delete[] a[i];
    if (i < k - 1) FreeRows(a, k, i + 1);
}