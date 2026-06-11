#include "stdafx.h"
#include <emmintrin.h>
#include <immintrin.h>
#include <chrono>
#include <iostream>
#include <vector>

#include "VectorOps.h"
#include "VectorScalarAvx.h"


template<VECT_OP OP>
int ivect_iscalar_op_sse2(int* p, int n, const int* v, int scalar)
{
	/*
	__m128i _mm_add_epi32 (__m128i a, __m128i b)
	#include <emmintrin.h>
	Instruction: paddd xmm, xmm
	CPUID Flags: SSE2
	Description
		Add packed 32-bit integers in a and b, and store the results in dst.
	Operation
		FOR j := 0 to 3
			i := j*32
			dst[i+31:i] := a[i+31:i] + b[i+31:i]
		ENDFOR
	*/

	__m128i s_ = _mm_set1_epi32(scalar);

	int j = 0;
	for (; j + 4 < n; j += 4)
	{
		switch (OP) {
		case ADD: *(__m128i*)p = _mm_add_epi32(*(__m128i*)(v + j), s_); break;
		case SUB: *(__m128i*)p = _mm_sub_epi32(*(__m128i*)(v + j), s_); break;
		case MUL: 
			break;
		//case DIV: p_ = _mm_div_epi32(v_, s_); break;
		}

		p += 4;
	}

	for (; j < n; ++j)
	{
		switch (OP) {
		case ADD: *p = *(v + j) + scalar; break;
		case SUB: *p = *(v + j) - scalar; break;
		case MUL: *p = *(v + j) * scalar; break;
		//case DIV: *p = *(v + j) / scalar; break;
		}
		++p;
	}

	return 0;
}

template<VECT_OP OP>
int ivect_iscalar_op_avx2__(int* dst, int n, const int* src, int scalar)
{
	__m256i scalar_ = _mm256_set1_epi64x(scalar);

	int j = 0;
	for (; j + 4 < n; j += 4)
	{
		*(__m256i*)dst = _mm256_sub_epi64(*(__m256i*)(src + j), scalar_);
		dst += 4;
	}

	for (; j < n; ++j)
	{
		*dst = *(src + j) - scalar;
		++dst;
	}

	return 0;
}


void testVectorScalarForSigLib()
{
	std::cout << "\n*** Testing VectorScalar Ops ***\n";

	const double tol = 1e-14;
	const int sz = 10000;
	std::vector<double> dv1(sz, 0), dv2(sz, 0), dv3(sz, 0), dv4(sz, 0), dv5(sz, 0), dv6(sz, 0), dv7(sz, 0), dv8(sz, 0), dv9(sz, 0), dv10(sz, 0);
	std::vector<double> r(sz, 0), rAvx(sz, 0);
	std::vector<int> iv1(sz, 0), iv2(sz, 0), iv3(sz, 0), iv4(sz, 0), iv5(sz, 0), iv6(sz, 0), iv7(sz, 0), iv8(sz, 0), iv9(sz, 0), iv10(sz, 0);
	std::vector<int> ir(sz, 0), irAvx(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		dv1[i] = i * 0.1;
		dv2[i] = i * 0.2;
		dv3[i] = i * 0.3;
		dv4[i] = i * 0.4;
		dv5[i] = i * 0.5;
		dv6[i] = i * 0.6;
		dv7[i] = i * 0.7;
		dv8[i] = i * 0.8;
		dv9[i] = i;
		dv10[i] = i * 2;

		iv1[i] = i;
		iv2[i] = i + 1;
		iv3[i] = i + 2;
		iv4[i] = i * 2;
		iv5[i] = i * 5;
		iv6[i] = i * 6;
		iv7[i] = i * 7;
		iv8[i] = i * 8;
		iv9[i] = i - 1000;
		iv10[i] = i * 2;
	}

	{
		double* doubles[10] = { &(dv1[0]), &(dv2[0]), &(dv3[0]), &(dv4[0]), &(dv5[0]), &(dv6[0]), &(dv7[0]), &(dv8[0]), &(dv9[0]), &(dv10[0]) };
		int* ints[10] = { &(iv1[0]), &(iv2[0]), &(iv3[0]), &(iv4[0]), &(iv5[0]), &(iv6[0]), &(iv7[0]), &(iv8[0]), &(iv9[0]), &(iv10[0]) };

		//template<VECT_OP OP>
		//int ivect_iscalar_op_avx2__(int* p, int n, const int* v, int scalar);

		int dest[10];
		ivect_iscalar_op_avx2__<SUB>(&(iv2[0]), 10, iv1.data(), /*scalar*/ 1);
	}
}
