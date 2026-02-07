#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_07_1/Lab_07_1.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;


namespace UnitTestLab071
{
	TEST_CLASS(UnitTestLab071)
	{
	public:

		TEST_METHOD(TestMethod_Calc)
		{
			// 1. Підготовка (Arrange)
			const int rows = 2;
			const int cols = 2;
			int** R = new int* [rows];
			for (int i = 0; i < rows; i++)
				R[i] = new int[cols];

			// Тестові дані:
			R[0][0] = 3;  // Додатне (3 > 0) -> Має врахуватися
			R[0][1] = -3; // Від'ємне і кратне 3 -> Не має врахуватися
			R[1][0] = -2; // Від'ємне, але НЕ кратне 3 -> Має врахуватися
			R[1][1] = 5;  // Додатне (5 > 0) -> Має врахуватися

			// Очікувані результати:
			// k = 3 (елементи 3, -2, 5)
			// S = 3 + (-2) + 5 = 6
			int expected_S = 6;
			int expected_k = 3;

			int actual_S = 0;
			int actual_k = 0;

			// 2. Дія (Act)
			Calc(R, rows, cols, actual_S, actual_k);

			// 3. Перевірка (Assert)
			Assert::AreEqual(expected_S, actual_S, L"Sum S calculation failed");
			Assert::AreEqual(expected_k, actual_k, L"Count k calculation failed");

			// Перевірка модифікації: ті, що підійшли, мають стати 0
			Assert::AreEqual(0, R[0][0], L"R[0][0] should be replaced by 0");
			Assert::AreEqual(-3, R[0][1], L"R[0][1] should remain -3");
			Assert::AreEqual(0, R[1][0], L"R[1][0] should be replaced by 0");
			Assert::AreEqual(0, R[1][1], L"R[1][1] should be replaced by 0");

			// Очищення пам'яті
			for (int i = 0; i < rows; i++) delete[] R[i];
			delete[] R;
		}
	};
}