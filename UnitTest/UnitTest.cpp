#include "pch.h"
#include "CppUnitTest.h"
#include <string>
#include <vector>
#include "../lab10_2.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest
{
	TEST_CLASS(UnitTest10_2)
	{
	public:

		TEST_METHOD(TestBinSearch_InMemory)
		{
			const int N = 3;
			Student* students = new Student[N];

			students[0].surname = "Andrienko";
			students[0].specialty = KN;
			students[0].math = 4;

			students[1].surname = "Borysenko";
			students[1].specialty = KN;
			students[1].math = 5;

			students[2].surname = "Vasylenko";
			students[2].specialty = INF;
			students[2].math = 5;

			int foundIndex = BinSearch(students, N, "Borysenko", KN, 5);

			int notFoundIndex = BinSearch(students, N, "Zozulya", KN, 5);

			Assert::AreEqual(1, foundIndex, L"Should find Borysenko at index 1");
			Assert::AreEqual(-1, notFoundIndex, L"Should return -1 for missing student");

			delete[] students;
		}
	};
}