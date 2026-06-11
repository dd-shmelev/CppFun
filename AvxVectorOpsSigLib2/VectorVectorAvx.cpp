#include <stdafx.h>
#include <emmintrin.h>
#include <intrin.h>

#include "VectorOps.h"
#include "VectorVectorAvx.h"


template<VECT_OP OP>
int vect_op_avx(double* dest, int n, const double* const* doubles, int doubles_sz, const int* const* ints, int ints_sz, bool intsFirst)
{
	double* p = dest;

	_mm256_zeroall();
	int j = 0;
	for (; j + 4 < n; j += 4)
	{
		__m256d v_;
		__m256d p_;

		// copy elements of the 1st vector
		if (intsFirst)
		{
			p_ = _mm256_cvtepi32_pd(*(__m128i*)(*ints + j));
		}
		else
		{
			p_ = _mm256_loadu_pd(*doubles + j);
		}

		switch (OP) {
		case ADD:
			switch (doubles_sz)
			{
			case 10:
				v_ = _mm256_loadu_pd(*(doubles + 9) + j);
				p_ = _mm256_add_pd(p_, v_);
			case 9:
				v_ = _mm256_loadu_pd(*(doubles + 8) + j);
				p_ = _mm256_add_pd(p_, v_);
			case 8:
				v_ = _mm256_loadu_pd(*(doubles + 7) + j);
				p_ = _mm256_add_pd(p_, v_);
			case 7:
				v_ = _mm256_loadu_pd(*(doubles + 6) + j);
				p_ = _mm256_add_pd(p_, v_);
			case 6:
				v_ = _mm256_loadu_pd(*(doubles + 5) + j);
				p_ = _mm256_add_pd(p_, v_);
			case 5:
				v_ = _mm256_loadu_pd(*(doubles + 4) + j);
				p_ = _mm256_add_pd(p_, v_);
			case 4:
				v_ = _mm256_loadu_pd(*(doubles + 3) + j);
				p_ = _mm256_add_pd(p_, v_);
			case 3:
				v_ = _mm256_loadu_pd(*(doubles + 2) + j);
				p_ = _mm256_add_pd(p_, v_);
			case 2:
				v_ = _mm256_loadu_pd(*(doubles + 1) + j);
				p_ = _mm256_add_pd(p_, v_);
			case 1:
				if (intsFirst)
				{
					v_ = _mm256_loadu_pd(*doubles + j);
					p_ = _mm256_add_pd(p_, v_);
				}
			}

			switch (ints_sz)
			{
			case 10:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 9) + j));
				p_ = _mm256_add_pd(p_, v_);
			case 9:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 8) + j));
				p_ = _mm256_add_pd(p_, v_);
			case 8:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 7) + j));
				p_ = _mm256_add_pd(p_, v_);
			case 7:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 6) + j));
				p_ = _mm256_add_pd(p_, v_);
			case 6:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 5) + j));
				p_ = _mm256_add_pd(p_, v_);
			case 5:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 4) + j));
				p_ = _mm256_add_pd(p_, v_);
			case 4:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 3) + j));
				p_ = _mm256_add_pd(p_, v_);
			case 3:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 2) + j));
				p_ = _mm256_add_pd(p_, v_);
			case 2:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 1) + j));
				p_ = _mm256_add_pd(p_, v_);
			case 1:
				if (!intsFirst)
				{
					v_ = _mm256_cvtepi32_pd(*(__m128i*)(*ints + j));
					p_ = _mm256_add_pd(p_, v_);
				}
			}
			break;
		case SUB:
			switch (doubles_sz)
			{
			case 10:
				v_ = _mm256_loadu_pd(*(doubles + 9) + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 9:
				v_ = _mm256_loadu_pd(*(doubles + 8) + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 8:
				v_ = _mm256_loadu_pd(*(doubles + 7) + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 7:
				v_ = _mm256_loadu_pd(*(doubles + 6) + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 6:
				v_ = _mm256_loadu_pd(*(doubles + 5) + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 5:
				v_ = _mm256_loadu_pd(*(doubles + 4) + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 4:
				v_ = _mm256_loadu_pd(*(doubles + 3) + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 3:
				v_ = _mm256_loadu_pd(*(doubles + 2) + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 2:
				v_ = _mm256_loadu_pd(*(doubles + 1) + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 1:
				if (intsFirst)
				{
					v_ = _mm256_loadu_pd(*doubles + j);
					p_ = _mm256_sub_pd(p_, v_);
				}
			}

			switch (ints_sz)
			{
			case 10:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 9) + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 9:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 8) + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 8:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 7) + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 7:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 6) + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 6:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 5) + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 5:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 4) + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 4:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 3) + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 3:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 2) + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 2:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 1) + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 1:
				if (!intsFirst)
				{
					v_ = _mm256_cvtepi32_pd(*(__m128i*)(*ints + j));
					p_ = _mm256_sub_pd(p_, v_);
				}
			}
			break;
		case MUL:
			switch (doubles_sz)
			{
			case 10:
				v_ = _mm256_loadu_pd(*(doubles + 9) + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 9:
				v_ = _mm256_loadu_pd(*(doubles + 8) + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 8:
				v_ = _mm256_loadu_pd(*(doubles + 7) + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 7:
				v_ = _mm256_loadu_pd(*(doubles + 6) + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 6:
				v_ = _mm256_loadu_pd(*(doubles + 5) + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 5:
				v_ = _mm256_loadu_pd(*(doubles + 4) + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 4:
				v_ = _mm256_loadu_pd(*(doubles + 3) + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 3:
				v_ = _mm256_loadu_pd(*(doubles + 2) + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 2:
				v_ = _mm256_loadu_pd(*(doubles + 1) + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 1:
				if (intsFirst)
				{
					v_ = _mm256_loadu_pd(*doubles + j);
					p_ = _mm256_mul_pd(p_, v_);
				}
			}

			switch (ints_sz)
			{
			case 10:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 9) + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 9:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 8) + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 8:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 7) + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 7:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 6) + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 6:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 5) + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 5:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 4) + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 4:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 3) + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 3:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 2) + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 2:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 1) + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 1:
				if (!intsFirst)
				{
					v_ = _mm256_cvtepi32_pd(*(__m128i*)(*ints + j));
					p_ = _mm256_mul_pd(p_, v_);
				}
			}
			break;
		case DIV:
			switch (doubles_sz)
			{
			case 10:
				v_ = _mm256_loadu_pd(*(doubles + 9) + j);
				p_ = _mm256_div_pd(p_, v_);
			case 9:
				v_ = _mm256_loadu_pd(*(doubles + 8) + j);
				p_ = _mm256_div_pd(p_, v_);
			case 8:
				v_ = _mm256_loadu_pd(*(doubles + 7) + j);
				p_ = _mm256_div_pd(p_, v_);
			case 7:
				v_ = _mm256_loadu_pd(*(doubles + 6) + j);
				p_ = _mm256_div_pd(p_, v_);
			case 6:
				v_ = _mm256_loadu_pd(*(doubles + 5) + j);
				p_ = _mm256_div_pd(p_, v_);
			case 5:
				v_ = _mm256_loadu_pd(*(doubles + 4) + j);
				p_ = _mm256_div_pd(p_, v_);
			case 4:
				v_ = _mm256_loadu_pd(*(doubles + 3) + j);
				p_ = _mm256_div_pd(p_, v_);
			case 3:
				v_ = _mm256_loadu_pd(*(doubles + 2) + j);
				p_ = _mm256_div_pd(p_, v_);
			case 2:
				v_ = _mm256_loadu_pd(*(doubles + 1) + j);
				p_ = _mm256_div_pd(p_, v_);
			case 1:
				if (intsFirst)
				{
					v_ = _mm256_loadu_pd(*doubles + j);
					p_ = _mm256_div_pd(p_, v_);
				}
			}

			switch (ints_sz)
			{
			case 10:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 9) + j));
				p_ = _mm256_div_pd(p_, v_);
			case 9:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 8) + j));
				p_ = _mm256_div_pd(p_, v_);
			case 8:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 7) + j));
				p_ = _mm256_div_pd(p_, v_);
			case 7:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 6) + j));
				p_ = _mm256_div_pd(p_, v_);
			case 6:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 5) + j));
				p_ = _mm256_div_pd(p_, v_);
			case 5:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 4) + j));
				p_ = _mm256_div_pd(p_, v_);
			case 4:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 3) + j));
				p_ = _mm256_div_pd(p_, v_);
			case 3:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 2) + j));
				p_ = _mm256_div_pd(p_, v_);
			case 2:
				v_ = _mm256_cvtepi32_pd(*(__m128i*)(*(ints + 1) + j));
				p_ = _mm256_div_pd(p_, v_);
			case 1:
				if (!intsFirst)
				{
					v_ = _mm256_cvtepi32_pd(*(__m128i*)(*ints + j));
					p_ = _mm256_div_pd(p_, v_);
				}
			}
			break;
		}

		_mm256_storeu_pd(p, p_);

		p += 4;
	}
	_mm256_zeroall();


	if (intsFirst)
	{
		for (; j < n; ++j)
		{
			*p = *(*ints + j);

			for (int k = 0; k < doubles_sz; ++k)
				switch (OP) {
				case ADD: *p += *(*(doubles + k) + j); break;
				case SUB: *p -= *(*(doubles + k) + j); break;
				case MUL: *p *= *(*(doubles + k) + j); break;
				case DIV: *p /= *(*(doubles + k) + j); break;
				}

			for (int k = 1; k < ints_sz; ++k)
				switch (OP) {
				case ADD: *p += *(*(ints + k) + j); break;
				case SUB: *p -= *(*(ints + k) + j); break;
				case MUL: *p *= *(*(ints + k) + j); break;
				case DIV: *p /= *(*(ints + k) + j); break;
				}

			++p;
		}
	}
	else
	{
		for (; j < n; ++j)
		{
			*p = *(*doubles + j);

			for (int k = 1; k < doubles_sz; ++k)
				switch (OP) {
				case ADD: *p += *(*(doubles + k) + j); break;
				case SUB: *p -= *(*(doubles + k) + j); break;
				case MUL: *p *= *(*(doubles + k) + j); break;
				case DIV: *p /= *(*(doubles + k) + j); break;
				}

			for (int k = 0; k < ints_sz; ++k)
				switch (OP) {
				case ADD: *p += *(*(ints + k) + j); break;
				case SUB: *p -= *(*(ints + k) + j); break;
				case MUL: *p *= *(*(ints + k) + j); break;
				case DIV: *p /= *(*(ints + k) + j); break;
				}

			++p;
		}

	}
	return 0;
}

int vadd_avx(double* dest, int n, double** doubles, int nd, int** ints, int ni, bool intsFirst)
{
	return vect_op_avx<ADD>(dest, n, doubles, nd, ints, ni, intsFirst);
}

int vsub_avx(double* dest, int n, double** doubles, int nd, int** ints, int ni, bool intsFirst)
{
	return vect_op_avx<SUB>(dest, n, doubles, nd, ints, ni, intsFirst);
}

int vmul_avx(double* dest, int n, double** doubles, int nd, int** ints, int ni, bool intsFirst)
{
	return vect_op_avx<MUL>(dest, n, doubles, nd, ints, ni, intsFirst);
}

int vdiv_avx(double* dest, int n, double** doubles, int nd, int** ints, int ni, bool intsFirst)
{
	return vect_op_avx<DIV>(dest, n, doubles, nd, ints, ni, intsFirst);
}

