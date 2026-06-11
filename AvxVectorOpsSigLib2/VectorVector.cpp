#include <stdafx.h>
#include <emmintrin.h>

#include "VectorOps.h"
#include "VectorVector.h"


template<VECT_OP OP>
int vect_op1(double* dest, int n, const double* const* doubles, int doubles_sz, const int* const* ints, int ints_sz, bool intsFirst)
{
	// changed the order: add all vector elements before starting the next vector
	double* p = dest;
	const int n_ = n;
	const double* const* doubles_ = doubles;
	const int doubles_sz_ = doubles_sz;
	const int* const* ints_ = ints;
	const int ints_sz_ = ints_sz;

	if (intsFirst)
	{
		// intsFirst is true => ints_sz_ > 0 && doubles_sz_ >= 0
		for (int j = 0; j < n_; ++j)
		{
			*p++ = *(*ints_ + j);
		}

		for (int k = 0; k < doubles_sz_; ++k)
		{
			p = dest;
			auto v = *(doubles_ + k);
			switch (OP) {
			case ADD:
				for (int j = 0; j < n_; ++j)
					*p++ += *(v + j);
				break;
			case SUB:
				for (int j = 0; j < n_; ++j)
					*p++ -= *(v + j);
				break;
			case MUL:
				for (int j = 0; j < n_; ++j)
					*p++ *= *(v + j);
				break;
			case DIV:
				for (int j = 0; j < n_; ++j)
					*p++ /= *(v + j);
				break;
			}

		}

		for (int k = 1; k < ints_sz_; ++k)
		{
			p = dest;
			auto v = *(ints_ + k);
			switch (OP) {
			case ADD:
				for (int j = 0; j < n_; ++j)
					*p++ += *(v + j);
				break;
			case SUB:
				for (int j = 0; j < n_; ++j)
					*p++ -= *(v + j);
				break;
			case MUL:
				for (int j = 0; j < n_; ++j)
					*p++ *= *(v + j);
				break;
			case DIV:
				for (int j = 0; j < n_; ++j)
					*p++ /= *(v + j);
				break;
			}
		}

	}
	else
	{
		// intsFirst is false => doubles_sz_ > 0 && ints_sz_ >= 0
		for (int j = 0; j < n_; ++j)
		{
			*p++ = *(*doubles_ + j);
		}

		for (int k = 1; k < doubles_sz_; ++k)
		{
			p = dest;
			auto v = *(doubles_ + k);
			switch (OP) {
			case ADD:
				for (int j = 0; j < n_; ++j)
					*p++ += *(v + j);
				break;
			case SUB:
				for (int j = 0; j < n_; ++j)
					*p++ -= *(v + j);
				break;
			case MUL:
				for (int j = 0; j < n_; ++j)
					*p++ *= *(v + j);
				break;
			case DIV:
				for (int j = 0; j < n_; ++j)
					*p++ /= *(v + j);
				break;
			}

		}

		for (int k = 0; k < ints_sz_; ++k)
		{
			p = dest;
			auto v = *(ints_ + k);
			switch (OP) {
			case ADD:
				for (int j = 0; j < n_; ++j)
					*p++ += *(v + j);
				break;
			case SUB:
				for (int j = 0; j < n_; ++j)
					*p++ -= *(v + j);
				break;
			case MUL:
				for (int j = 0; j < n_; ++j)
					*p++ *= *(v + j);
				break;
			case DIV:
				for (int j = 0; j < n_; ++j)
					*p++ /= *(v + j);
				break;
			}
		}
	}

	return 0;
}


template<VECT_OP OP>
int vect_op(double* dest, int n, const double* const* doubles, int doubles_sz, const int* const* ints, int ints_sz, bool intsFirst)
{
	double* p = dest;

	int j = 0;
	for (; j < n; ++j)
	{
		// copy elements of the 1st vector
		if (intsFirst)
		{
			*p = *(*ints + j);
		}
		else
		{
			*p = *(*doubles + j);
		}

		switch (OP) {
		case ADD:
			switch (doubles_sz)
			{
			case 10:
				*p += *(*(doubles + 9) + j);
			case 9:
				*p += *(*(doubles + 8) + j);
			case 8:
				*p += *(*(doubles + 7) + j);
			case 7:
				*p += *(*(doubles + 6) + j);
			case 6:
				*p += *(*(doubles + 5) + j);
			case 5:
				*p += *(*(doubles + 4) + j);
			case 4:
				*p += *(*(doubles + 3) + j);
			case 3:
				*p += *(*(doubles + 2) + j);
			case 2:
				*p += *(*(doubles + 1) + j);
			case 1:
				if (intsFirst)
				{
					*p += *(*doubles + j);
				}
			}

			switch (ints_sz)
			{
			case 10:
				*p += *(*(ints + 9) + j);
			case 9:
				*p += *(*(ints + 8) + j);
			case 8:
				*p += *(*(ints + 7) + j);
			case 7:
				*p += *(*(ints + 6) + j);
			case 6:
				*p += *(*(ints + 5) + j);
			case 5:
				*p += *(*(ints + 4) + j);
			case 4:
				*p += *(*(ints + 3) + j);
			case 3:
				*p += *(*(ints + 2) + j);
			case 2:
				*p += *(*(ints + 1) + j);
			case 1:
				if (!intsFirst)
				{
					*p += *(*ints + j);
				}
			}
			break;
		case SUB:
			switch (doubles_sz)
			{
			case 10:
				*p -= *(*(doubles + 9) + j);
			case 9:
				*p -= *(*(doubles + 8) + j);
			case 8:
				*p -= *(*(doubles + 7) + j);
			case 7:
				*p -= *(*(doubles + 6) + j);
			case 6:
				*p -= *(*(doubles + 5) + j);
			case 5:
				*p -= *(*(doubles + 4) + j);
			case 4:
				*p -= *(*(doubles + 3) + j);
			case 3:
				*p -= *(*(doubles + 2) + j);
			case 2:
				*p -= *(*(doubles + 1) + j);
			case 1:
				if (intsFirst)
				{
					*p -= *(*doubles + j);
				}
			}

			switch (ints_sz)
			{
			case 10:
				*p -= *(*(ints + 9) + j);
			case 9:
				*p -= *(*(ints + 8) + j);
			case 8:
				*p -= *(*(ints + 7) + j);
			case 7:
				*p -= *(*(ints + 6) + j);
			case 6:
				*p -= *(*(ints + 5) + j);
			case 5:
				*p -= *(*(ints + 4) + j);
			case 4:
				*p -= *(*(ints + 3) + j);
			case 3:
				*p -= *(*(ints + 2) + j);
			case 2:
				*p -= *(*(ints + 1) + j);
			case 1:
				if (!intsFirst)
				{
					*p -= *(*ints + j);
				}
			}
			break;
		case MUL:
			switch (doubles_sz)
			{
			case 10:
				*p *= *(*(doubles + 9) + j);
			case 9:
				*p *= *(*(doubles + 8) + j);
			case 8:
				*p *= *(*(doubles + 7) + j);
			case 7:
				*p *= *(*(doubles + 6) + j);
			case 6:
				*p *= *(*(doubles + 5) + j);
			case 5:
				*p *= *(*(doubles + 4) + j);
			case 4:
				*p *= *(*(doubles + 3) + j);
			case 3:
				*p *= *(*(doubles + 2) + j);
			case 2:
				*p *= *(*(doubles + 1) + j);
			case 1:
				if (intsFirst)
				{
					*p *= *(*doubles + j);
				}
			}

			switch (ints_sz)
			{
			case 10:
				*p *= *(*(ints + 9) + j);
			case 9:
				*p *= *(*(ints + 8) + j);
			case 8:
				*p *= *(*(ints + 7) + j);
			case 7:
				*p *= *(*(ints + 6) + j);
			case 6:
				*p *= *(*(ints + 5) + j);
			case 5:
				*p *= *(*(ints + 4) + j);
			case 4:
				*p *= *(*(ints + 3) + j);
			case 3:
				*p *= *(*(ints + 2) + j);
			case 2:
				*p *= *(*(ints + 1) + j);
			case 1:
				if (!intsFirst)
				{
					*p *= *(*ints + j);
				}
			}
			break;
		case DIV:
			switch (doubles_sz)
			{
			case 10:
				*p /= *(*(doubles + 9) + j);
			case 9:
				*p /= *(*(doubles + 8) + j);
			case 8:
				*p /= *(*(doubles + 7) + j);
			case 7:
				*p /= *(*(doubles + 6) + j);
			case 6:
				*p /= *(*(doubles + 5) + j);
			case 5:
				*p /= *(*(doubles + 4) + j);
			case 4:
				*p /= *(*(doubles + 3) + j);
			case 3:
				*p /= *(*(doubles + 2) + j);
			case 2:
				*p /= *(*(doubles + 1) + j);
			case 1:
				if (intsFirst)
				{
					*p /= *(*doubles + j);
				}
			}

			switch (ints_sz)
			{
			case 10:
				*p /= *(*(ints + 9) + j);
			case 9:
				*p /= *(*(ints + 8) + j);
			case 8:
				*p /= *(*(ints + 7) + j);
			case 7:
				*p /= *(*(ints + 6) + j);
			case 6:
				*p /= *(*(ints + 5) + j);
			case 5:
				*p /= *(*(ints + 4) + j);
			case 4:
				*p /= *(*(ints + 3) + j);
			case 3:
				*p /= *(*(ints + 2) + j);
			case 2:
				*p /= *(*(ints + 1) + j);
			case 1:
				if (!intsFirst)
				{
					*p /= *(*ints + j);
				}
			}
			break;
		}
		++p;
	}
	return 0;
}

int vadd(double* dest, int n, double** doubles, int nd, int** ints, int ni, bool intsFirst)
{
	return vect_op<ADD>(dest, n, doubles, nd, ints, ni, intsFirst);
}

int vsub(double* dest, int n, double** doubles, int nd, int** ints, int ni, bool intsFirst)
{
	return vect_op<SUB>(dest, n, doubles, nd, ints, ni, intsFirst);
}

int vmul(double* dest, int n, double** doubles, int nd, int** ints, int ni, bool intsFirst)
{
	return vect_op<MUL>(dest, n, doubles, nd, ints, ni, intsFirst);
}

int vdiv(double* dest, int n, double** doubles, int nd, int** ints, int ni, bool intsFirst)
{
	return vect_op<DIV>(dest, n, doubles, nd, ints, ni, intsFirst);
}
