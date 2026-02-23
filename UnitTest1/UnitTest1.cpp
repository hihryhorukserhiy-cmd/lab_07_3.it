#include "pch.h"
#include "CppUnitTest.h"
#include "../lab_07_3.it/lab_07_3.it.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
	TEST_CLASS(UnitTest)
	{
	public:

		TEST_METHOD(TestShiftRight)
		{
			
			const int rowCount = 2;
			const int colCount = 3;
			int** a = new int* [rowCount];
			for (int i = 0; i < rowCount; i++)
				a[i] = new int[colCount];

			a[0][0] = 1; a[0][1] = 2; a[0][2] = 3;
			a[1][0] = 4; a[1][1] = 5; a[1][2] = 6;

			
			ShiftRight(a, rowCount, colCount, 1);


			Assert::AreEqual(3, a[0][0]);
			Assert::AreEqual(1, a[0][1]);
			Assert::AreEqual(2, a[0][2]);

			for (int i = 0; i < rowCount; i++) delete[] a[i];
			delete[] a;
		}

		
	};
}