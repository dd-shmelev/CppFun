#include "stdafx.h"
#include <emmintrin.h>

#include "VectorOps.h"
#include "VectorScalar.h"


template<VECT_OP OP, typename T, typename TS>
int vect_scalar_op(double* dest, int n, const T* vect, TS scalar)
{
	auto p = dest;
	auto v = vect;
	const int n_ = n;
	switch (OP) {
	case ADD:
		for (int j = 0; j < n_; ++j)
			*p++ = static_cast<double>(*(v + j) + scalar);
		break;
	case SUB:
		for (int j = 0; j < n_; ++j)
			*p++ = static_cast<double>(*(v + j) - scalar);
		break;
	case MUL:
		for (int j = 0; j < n_; ++j)
			*p++ = static_cast<double>(*(v + j) * scalar);
		break;
	case DIV:
		for (int j = 0; j < n_; ++j)
			*p++ = static_cast<double>(*(v + j) / scalar);
		break;
	}

	return 0;
}

template<VECT_OP OP>
int vect_scalar_op_int(int* dest, int n, const int* vect, int scalar)
{
	auto p = dest;
	auto v = vect;
	const int n_ = n;
	switch (OP) {
	case ADD:
		for (int j = 0; j < n_; ++j)
			*p++ = *(v + j) + scalar;
		break;
	case SUB:
		for (int j = 0; j < n_; ++j)
			*p++ = *(v + j) - scalar;
		break;
		// disallow int MUL?
	case MUL:
		for (int j = 0; j < n_; ++j)
			*p++ = *(v + j) * scalar;
		break;
		// not sure how to deal with DIV yet
		//case DIV:
		//	for (int j = 0; j < n_; ++j)
		//		*p++ = *(v + j) / scalar;
		break;
	}

	return 0;
}


int vsadd(double* dest, int n, const double* vect, double scalar)
{
	if (scalar != 0.0)
		return vect_scalar_op<ADD>(dest, n, vect, scalar);
	else
		memcpy(dest, vect, sizeof(double)*n);
	return 0;
}

int vsadd(double* dest, int n, const int* vect, double scalar)
{
	if (scalar != 0.0)
		return vect_scalar_op<ADD>(dest, n, vect, scalar);
	else
		for (auto i = 0; i < n; ++i)
			dest[i] = static_cast<double>(vect[i]);
	return 0;
}

int vsadd(int* dest, int n, const int* vect, int scalar)
{
	if (scalar != 0)
		return vect_scalar_op_int<ADD>(dest, n, vect, scalar);
	else
		memcpy(dest, vect, sizeof(int)*n);
	return 0;
}

int vssub(double* dest, int n, const double* vect, double scalar)
{
	if (scalar != 0.0)
		return vect_scalar_op<SUB>(dest, n, vect, scalar);
	else
		memcpy(dest, vect, sizeof(double)*n);
	return 0;
}

int vssub(double* dest, int n, const int* vect, double scalar)
{
	if (scalar != 0.0)
		return vect_scalar_op<SUB>(dest, n, vect, scalar);
	else
		for (auto i = 0; i < n; ++i)
			dest[i] = static_cast<double>(vect[i]);
	return 0;
}

int vssub(int* dest, int n, const int* vect, int scalar)
{
	if (scalar != 0)
		return vect_scalar_op_int<SUB>(dest, n, vect, scalar);
	else
		memcpy(dest, vect, sizeof(int)*n);
	return 0;
}

int vsmul(double* dest, int n, const double* vect, double scalar)
{
	if (scalar == 0.0)
	{
		memset(dest, sizeof(double)*n, 0);
		return 0;
	}
	else if (scalar == 1.0)
	{
		memcpy(dest, vect, sizeof(double)*n);
		return 0;
	}
	else
	{
		return vect_scalar_op<MUL>(dest, n, vect, scalar);
	}
}

int vsmul(double* dest, int n, const int* vect, double scalar)
{
	if (scalar == 0.0)
	{
		memset(dest, sizeof(double)*n, 0);
		return 0;
	}
	else if (scalar == 1.0)
	{
		for (auto i = 0; i < n; ++i)
			dest[i] = static_cast<double>(vect[i]);
		return 0;
	}
	else
	{
		return vect_scalar_op<MUL>(dest, n, vect, scalar);
	}
}

//int vsmul(double* dest, int n, const int* vect, int scalar)
//{
//	if (scalar == 0)
//	{
//		memset(dest, sizeof(double)*n, 0);
//		return 0;
//	}
//	else if (scalar == 1)
//	{
//		for (auto i = 0; i < n; ++i)
//			dest[i] = static_cast<double>(vect[i]);
//		return 0;
//	}
//	else
//	{
//		return vect_scalar_op<MUL>(dest, n, vect, scalar);
//	}
//}

int vsmul(int* dest, int n, const int* vect, int scalar)
{
	if (scalar == 0)
	{
		memset(dest, sizeof(double)*n, 0);
		return 0;
	}
	else if (scalar == 1)
	{
		memcpy(dest, vect, sizeof(int)*n);
		return 0;
	}
	else
	{
		return vect_scalar_op_int<MUL>(dest, n, vect, scalar);
	}
}

int vsdiv(double* dest, int n, const double* vect, double scalar)
{
	if (scalar == 0.0)
	{
		//TODO: ERROR
		return 0;
	}
	else if (scalar == 1.0)
	{
		memcpy(dest, vect, sizeof(double)*n);
		return 0;
	}
	else
	{
		return vect_scalar_op<DIV>(dest, n, vect, scalar);
	}
}

int vsdiv(double* dest, int n, const int* vect, double scalar)
{
	if (scalar == 0.0)
	{
		//TODO: ERROR
		return 0;
	}
	else if (scalar == 1.0)
	{
		for (auto i = 0; i < n; ++i)
			dest[i] = static_cast<double>(vect[i]);
		return 0;
	}
	else
	{
		return vect_scalar_op<DIV>(dest, n, vect, scalar);
	}
}

int vsdiv(double* dest, int n, const int* vect, int scalar)
{
	if (scalar == 0)
	{
		//TODO: ERROR
		return 0;
	}
	else if (scalar == 1)
	{
		for (auto i = 0; i < n; ++i)
			dest[i] = static_cast<double>(vect[i]);
		return 0;
	}
	else
	{
		return vect_scalar_op<DIV>(dest, n, vect, scalar);
	}
}

