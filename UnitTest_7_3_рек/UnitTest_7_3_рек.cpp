#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest_7_3_рек
{
	// -----------------------------------------------------------------------------
	// КОПІЇ ФУНКЦІЙ З ГОЛОВНОГО ПРОЕКТУ ДЛЯ ТЕСТУВАННЯ
	// -----------------------------------------------------------------------------

	// Характеристика рядка (сума від'ємних парних)
	int CalcCharRec(int* row, int n, int colNo, int currentSum) {
		if (row[colNo] < 0 && row[colNo] % 2 == 0) currentSum += row[colNo];
		if (colNo < n - 1) return CalcCharRec(row, n, colNo + 1, currentSum);
		return currentSum;
	}

	// Завдання 1: Пошук нуля
	bool CheckZeroInCol(int** a, int k, int colNo, int rowNo) {
		if (a[rowNo][colNo] == 0) return true;
		if (rowNo < k - 1) return CheckZeroInCol(a, k, colNo, rowNo + 1);
		return false;
	}

	int FindFirstZeroColRec(int** a, int k, int n, int colNo) {
		if (colNo >= n) return -1;
		if (CheckZeroInCol(a, k, colNo, 0)) return colNo;
		return FindFirstZeroColRec(a, k, n, colNo + 1);
	}

	// Завдання 2: Сортування
	void SortOuterLoopHelper(int** a, int k, int n, int i, int j) {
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
		SortOuterLoopHelper(a, k, n, i, 0);
		if (i < k - 1) SortOuterLoop(a, k, n, i + 1);
	}

	// -----------------------------------------------------------------------------
	// КЛАС ТЕСТІВ
	// -----------------------------------------------------------------------------

	TEST_CLASS(UnitTest73рек)
	{
	public:

		// Тест 1: Перевірка рекурсивного обчислення характеристики
		TEST_METHOD(TestCalcCharRec)
		{
			const int n = 5;
			// Масив: -4 (парне від'ємне), 5, -2 (парне від'ємне), -3 (непарне), 0
			// Сума має бути: -4 + (-2) = -6
			int row[n] = { -4, 5, -2, -3, 0 };

			int expected = -6;
			int actual = CalcCharRec(row, n, 0, 0);

			Assert::AreEqual(expected, actual);
		}

		// Тест 2: Перевірка рекурсивного пошуку стовпця з нулем
		TEST_METHOD(TestFindFirstZeroColRec)
		{
			int k = 2;
			int n = 3;
			int** a = new int* [k];
			for (int i = 0; i < k; i++) a[i] = new int[n];

			// Матриця:
			// 1  5  3
			// 4  0  6  <- нуль у стовпці 1
			a[0][0] = 1; a[0][1] = 5; a[0][2] = 3;
			a[1][0] = 4; a[1][1] = 0; a[1][2] = 6;

			int expectedIndex = 1;
			int actualIndex = FindFirstZeroColRec(a, k, n, 0);

			Assert::AreEqual(expectedIndex, actualIndex);

			for (int i = 0; i < k; i++) delete[] a[i];
			delete[] a;
		}

		// Тест 3: Перевірка рекурсивного сортування
		TEST_METHOD(TestSortRecursive)
		{
			// Створимо матрицю 3x1 для простоти
			int k = 3;
			int n = 1;
			int** a = new int* [k];
			for (int i = 0; i < k; i++) a[i] = new int[n];

			// Рядок 0: {-10} -> Char: -10
			// Рядок 1: {-2}  -> Char: -2
			// Рядок 2: {0}   -> Char: 0
			a[0][0] = -10;
			a[1][0] = -2;
			a[2][0] = 0;

			// Сортування за спаданням: має стати 0, -2, -10
			SortOuterLoop(a, k, n, 0);

			Assert::AreEqual(0, a[0][0]);   // Тепер перший (найбільший char)
			Assert::AreEqual(-2, a[1][0]);  // Середній
			Assert::AreEqual(-10, a[2][0]); // Останній

			for (int i = 0; i < k; i++) delete[] a[i];
			delete[] a;
		}
	};
}