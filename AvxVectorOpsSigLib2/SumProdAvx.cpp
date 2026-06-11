#include <stdafx.h>
#include <emmintrin.h>
#include <intrin.h>

#include "VectorOps.h"
#include "SumProdAvx.h"


inline double sum_avx(const double* a, int n)
{
	__m256d s;
	double result;
	if (n >= 4)
	{
		s = _mm256_loadu_pd(a);
		int i = 4;
		for (; i + 4 <= n; i += 4)
		{
			__m256d x = _mm256_loadu_pd(a + i);
			s = _mm256_add_pd(s, x);
		}
		__m256d s1 = _mm256_hadd_pd(s, s);
		result = ((double*)&s1)[0] + ((double*)&s1)[2];
		for (; i < n; ++i)
		{
			result += *(a + i);
		}
	}
	else
	{
		result = *a;
		for (int i = 1; i < n; ++i)
		{
			result += *(a + i);
		}
	}
	return result;
}


inline double prod_avx(const double* a, int n)
{
	__m256d s;
	double result;
	if (n >= 4)
	{
		s = _mm256_loadu_pd(a);
		int i = 4;
		for (; i + 4 <= n; i += 4)
		{
			__m256d x = _mm256_loadu_pd(a + i);
			s = _mm256_mul_pd(s, x);
		}
		result = s.m256d_f64[0] * s.m256d_f64[1] * s.m256d_f64[2] * s.m256d_f64[3];
		for (; i < n; ++i)
		{
			result *= *(a + i);
		}
	}
	else
	{
		result = *a;
		for (int i = 1; i < n; ++i)
		{
			result *= *(a + i);
		}
	}
	return result;
}

double vsum_avx(const double* v, int n)
{
	return sum_avx(v, n);
}

double vsum_avx(const int* v, int n)
{
	double res = *v;
	for (int i = 1; i < n; ++i)
		res += *(v + i);
	return res;
}

double vprod_avx(const double* v, int n)
{
	return prod_avx(v, n);
}

double vprod_avx(const int* v, int n)
{
	double res = *v;
	for (int i = 1; i < n; ++i)
		res *= *(v + i);
	return res;
}
