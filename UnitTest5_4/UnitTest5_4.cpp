#include "pch.h"
#include "CppUnitTest.h"
#include <cmath> 
#include <iostream> 
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;


double S0(const int N)
{
	double s = 0;
	for (int k = 1; k <= N; k++)
		s += 1.0 / pow((2.0 * k + 1.0), 2);
	return s;
}

double S1(const int k, const int N)
{
	if (k > N)
		return 0;
	else
		return 1.0 / pow((2.0 * k + 1.0), 2) + S1(k + 1, N);
}

double S2_down(const int k, const int N_min)
{
	if (k < N_min)
		return 0;
	else
		return 1.0 / pow((2.0 * k + 1.0), 2) + S2_down(k - 1, N_min);
}

double S3(const int N, const int k, double t)
{

	if (k > N)
		return t;
	t = t + 1.0 / pow((2.0 * k + 1.0), 2);
	return S3(N, k + 1, t);
}

double S4_down(const int N_min, const int k, double t)
{
	if (k < N_min)
		return t;
	t = t + 1.0 / pow((2.0 * k + 1.0), 2);
	return S4_down(N_min, k - 1, t);
}


namespace UnitTest54
{
	TEST_CLASS(UnitTest54)
	{
	public:

		const double tolerance = 0.00001;

		TEST_METHOD(Test_N_is_0)
		{
			const int N = 0;
			const double expected = 0.0;

			Assert::AreEqual(expected, S0(N), tolerance);
			Assert::AreEqual(expected, S1(1, N), tolerance);
			Assert::AreEqual(expected, S2_down(N, 1), tolerance);
			Assert::AreEqual(expected, S3(N, 1, 0.0), tolerance);
			Assert::AreEqual(expected, S4_down(1, N, 0.0), tolerance);
		}
	};
}