#include <stdafx.h>
#include <emmintrin.h>
#include <intrin.h>

#include "VectorOps.h"
#include "SumProd.h"


double vsum(const double* v, int n)
{
	double res = *v;
	for (int i = 1; i < n; ++i)
		res += *(v + i);
	return res;
}

double vsum(const int* v, int n)
{
	double res = *v;
	for (int i = 1; i < n; ++i)
		res += *(v + i);
	return res;
}

double vprod(const double* v, int n)
{
	double res = *v;
	for (int i = 1; i < n; ++i)
		res *= *(v + i);
	return res;
}

double vprod(const int* v, int n)
{
	double res = *v;
	for (int i = 1; i < n; ++i)
		res *= *(v + i);
	return res;
}


