#include <stdafx.h>
#include <emmintrin.h>
#include <immintrin.h>

#include "VectorOps.h"
#include "VectorScalarAvx.h"


template<VECT_OP OP>
int vect_scalar_op_avx(double* p, int n, const double* v, double scalar)
{
	_mm256_zeroall();

	const auto s_ = _mm256_set1_pd(scalar);
	__m256d v_;
	__m256d p_;

	int j = 0;
	for (; j + 4 < n; j += 4)
	{
		v_ = _mm256_loadu_pd(v + j);

		switch (OP) {
		case ADD: p_ = _mm256_add_pd(v_, s_); break;
		case SUB: p_ = _mm256_sub_pd(v_, s_); break;
		case MUL: p_ = _mm256_mul_pd(v_, s_); break;
		case DIV: p_ = _mm256_div_pd(v_, s_); break;
		}

		_mm256_storeu_pd(p, p_);
		p += 4;
	}
	_mm256_zeroall();

	for (; j < n; ++j)
	{
		switch (OP) {
		case ADD: *p = *(v + j) + scalar; break;
		case SUB: *p = *(v + j) - scalar; break;
		case MUL: *p = *(v + j) * scalar; break;
		case DIV: *p = *(v + j) / scalar; break;
		}
		++p;
	}

	return 0;
}

/*
template<VECT_OP OP>
int vect_iscalar_op_avx(double* p, int n, const double* v, int scalar)
{
	_mm256_zeroall();

	// convert ints to doubles and assign to dest
	//auto i_ = _mm_set1_epi32(scalar);
	//__m256d s_ = _mm256_cvtepi32_pd(i_);
	const auto s_ = _mm256_set1_pd(static_cast<double(scalar));

	__m256d v_;
	__m256d p_;

	int j = 0;
	for (; j + 4 < n; j += 4)
	{
		v_ = _mm256_loadu_pd(v + j);

		switch (OP) {
		case ADD: p_ = _mm256_add_pd(v_, s_); break;
		case SUB: p_ = _mm256_sub_pd(v_, s_); break;
		case MUL: p_ = _mm256_mul_pd(v_, s_); break;
		case DIV: p_ = _mm256_div_pd(v_, s_); break;
		}

		_mm256_storeu_pd(p, p_);
		p += 4;
	}
	_mm256_zeroall();

	const double scalar_ = scalar;
	for (; j < n; ++j)
	{
		switch (OP) {
		case ADD: *p = *(v + j) + scalar_; break;
		case SUB: *p = *(v + j) - scalar_; break;
		case MUL: *p = *(v + j) * scalar_; break;
		case DIV: *p = *(v + j) / scalar_; break;
		}
		++p;
	}

	return 0;
}
*/

template<VECT_OP OP>
int ivect_scalar_op_avx(double* p, int n, const int* v, double scalar)
{
	const auto s_ = _mm256_set1_pd(scalar);
	__m256d v_;
	__m256d p_;

	int j = 0;
	for (; j + 4 < n; j += 4)
	{
		v_ = _mm256_cvtepi32_pd(*(__m128i*)(v + j));

		switch (OP) {
		case ADD: p_ = _mm256_add_pd(v_, s_); break;
		case SUB: p_ = _mm256_sub_pd(v_, s_); break;
		case MUL: p_ = _mm256_mul_pd(v_, s_); break;
		case DIV: p_ = _mm256_div_pd(v_, s_); break;
		}

		_mm256_storeu_pd(p, p_);
		p += 4;
	}
	_mm256_zeroall();

	for (; j < n; ++j)
	{
		switch (OP) {
		case ADD: *p = *(v + j) + scalar; break;
		case SUB: *p = *(v + j) - scalar; break;
		case MUL: *p = *(v + j) * scalar; break;
		case DIV: *p = *(v + j) / scalar; break;
		}
		++p;
	}

	return 0;
}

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
int ivect_iscalar_op_avx2(int* p, int n, const int* v, int scalar)
{
	/*
	CPUID Flags: AVX2
	__m256i _mm256_add_epi32 (__m256i a, __m256i b)
	#include <immintrin.h>

	Description
		Add packed 32-bit integers in a and b, and store the results in dst.
	Operation
		FOR j := 0 to 7
			i := j*32
			dst[i+31:i] := a[i+31:i] + b[i+31:i]
		ENDFOR
		dst[MAX:256] := 0
	*/

	_mm256_zeroall();
	__m256i s_ = _mm256_set1_epi32(scalar);

	int j = 0;
	for (; j + 8 < n; j += 8)
	{
		switch (OP) {
		case ADD: *(__m256i*)p = _mm256_add_epi32(*(__m256i*)(v + j), s_); break;
		case SUB: *(__m256i*)p = _mm256_sub_epi32(*(__m256i*)(v + j), s_); break;
		case MUL: *(__m256i*)p = _mm256_mul_epi32(*(__m256i*)(v + j), s_); break;
			//case DIV: p_ = _mm_div_epi32(v_, s_); break;
		}

		p += 4;
	}
	_mm256_zeroall();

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


#pragma region VSADD
int vsadd_avx(double* dest, int n, const double* vect, double scalar)
{
	if (scalar != 0.0)
		return vect_scalar_op_avx<ADD>(dest, n, vect, scalar);
	else
		memcpy(dest, vect, sizeof(double)*n);
	return 0;
}

int vsadd_avx(double* dest, int n, const int* vect, double scalar)
{
	if (scalar != 0.0)
		return ivect_scalar_op_avx<ADD>(dest, n, vect, scalar);
	else
		for (auto i = 0; i < n; ++i)
			dest[i] = static_cast<double>(vect[i]);
	return 0;
}

int vsadd_avx(double* dest, int n, const double* vect, int scalar)
{
	if (scalar != 0.0)
		return vect_scalar_op_avx<ADD>(dest, n, vect, static_cast<double>(scalar));
	else
		for (auto i = 0; i < n; ++i)
			dest[i] = static_cast<double>(vect[i]);
	return 0;
}

int vsadd_sse2(int* dest, int n, const int* vect, int scalar)
{
	if (scalar != 0)
		return ivect_iscalar_op_sse2<ADD>(dest, n, vect, scalar);
	else
		memcpy(dest, vect, sizeof(int)*n);
	return 0;
}

int vsadd_avx2(int* dest, int n, const int* vect, int scalar)
{
	if (scalar != 0)
		return ivect_iscalar_op_avx2<ADD>(dest, n, vect, scalar);
	else
		memcpy(dest, vect, sizeof(int)*n);
	return 0;
}
#pragma endregion vector, scalar -> vector

#pragma region VSSUB
int vssub_avx(double* dest, int n, const double* vect, double scalar)
{
	if (scalar != 0.0)
		return vect_scalar_op_avx<SUB>(dest, n, vect, scalar);
	else
		memcpy(dest, vect, sizeof(double)*n);
	return 0;
}

int vssub_avx(double* dest, int n, const int* vect, double scalar)
{
	if (scalar != 0.0)
		return ivect_scalar_op_avx<SUB>(dest, n, vect, scalar);
	else
		for (auto i = 0; i < n; ++i)
			dest[i] = static_cast<double>(vect[i]);
	return 0;
}

int vssub_avx(double* dest, int n, const double* vect, int scalar)
{
	if (scalar != 0.0)
		return vect_scalar_op_avx<SUB>(dest, n, vect, static_cast<double>(scalar));
	else
		for (auto i = 0; i < n; ++i)
			dest[i] = static_cast<double>(vect[i]);
	return 0;
}

int vssub_sse2(int* dest, int n, const int* vect, int scalar)
{
	if (scalar != 0)
		return ivect_iscalar_op_sse2<SUB>(dest, n, vect, scalar);
	else
		memcpy(dest, vect, sizeof(int)*n);
	return 0;
}

int vssub_avx2(int* dest, int n, const int* vect, int scalar)
{
	if (scalar != 0)
		return ivect_iscalar_op_avx2<SUB>(dest, n, vect, scalar);
	else
		memcpy(dest, vect, sizeof(int)*n);
	return 0;
}

#pragma endregion vector, scalar -> vector

#pragma region VSMUL
int vsmul_avx(double* dest, int n, const double* vect, double scalar)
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
		return vect_scalar_op_avx<MUL>(dest, n, vect, scalar);
	}
}

int vsmul_avx(double* dest, int n, const int* vect, double scalar)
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
		return ivect_scalar_op_avx<MUL>(dest, n, vect, scalar);
	}
}

int vsmul_avx(double* dest, int n, const double* vect, int scalar)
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
		return vect_scalar_op_avx<MUL>(dest, n, vect, static_cast<double>(scalar));
	}
}

int vsmul_avx(double* dest, int n, const int* vect, int scalar)
{
	//if (scalar == 0)
	//{
	//	memset(dest, sizeof(double)*n, 0);
	//	return 0;
	//}
	//else if (scalar == 1)
	//{
	//	for (auto i = 0; i < n; ++i)
	//		dest[i] = static_cast<double>(vect[i]);
	//	return 0;
	//}
	//else
	//{
	//	return ivect_iscalar_op_sse2<MUL>(dest, n, vect, scalar);
	//}
	return 0;
}

int vsmul_sse2(int* dest, int n, const int* vect, int scalar)
{
	if (scalar == 0.0)
	{
		memset(dest, sizeof(int)*n, 0);
		return 0;
	}
	else if (scalar == 1.0)
	{
		memcpy(dest, vect, sizeof(int)*n);
		return 0;
	}
	else
	{
		return ivect_iscalar_op_sse2<MUL>(dest, n, vect, scalar);
	}
}

int vsmul_avx2(int* dest, int n, const int* vect, int scalar)
{
	if (scalar == 0.0)
	{
		memset(dest, sizeof(int)*n, 0);
		return 0;
	}
	else if (scalar == 1.0)
	{
		memcpy(dest, vect, sizeof(int)*n);
		return 0;
	}
	else
	{
		return ivect_iscalar_op_avx2<MUL>(dest, n, vect, scalar);
	}
}

#pragma endregion vector, scalar -> vector

#pragma region VSDIV
int vsdiv_avx(double* dest, int n, const double* vect, double scalar)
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
		return vect_scalar_op_avx<DIV>(dest, n, vect, scalar);
	}
}

int vsdiv_avx(double* dest, int n, const int* vect, double scalar)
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
		return ivect_scalar_op_avx<DIV>(dest, n, vect, scalar);
	}
}

int vsdiv_avx(double* dest, int n, const int* vect, int scalar)
{
	//if (scalar == 0)
	//{
	//	//TODO: ERROR
	//	return 0;
	//}
	//else if (scalar == 1)
	//{
	//	for (auto i = 0; i < n; ++i)
	//		dest[i] = static_cast<double>(vect[i]);
	//	return 0;
	//}
	//else
	//{
	//	return vect_scalar_op_avx<DIV>(dest, n, vect, scalar);
	//}
	return 0;
}

#pragma endregion vector, scalar -> vector of doubles