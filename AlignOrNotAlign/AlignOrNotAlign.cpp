// AlignOrNotAlign.cpp
//

#include <iostream>
#include <memory>
#include <vector>
#include <chrono>

#include <immintrin.h> // AVX intrinsics


#include "mem_alloc_def.h"

using vect_t = std::vector<double*>;
vect_t v;

enum class op {
	add,
	sub,
	mul,
	div
};

template<op OP>
int v_op_avx(double* dest, const vect_t& v, int n)
{
	double* p = dest;

	//_mm256_zeroall(); // zero all registers

	int j = 0;
	for (; j + 4 < n; j += 4)
	{
		__m256d v_;
		__m256d p_;

		/*
		dest[0] = v[0][j] OP v[1][j] OP v[2][j] OP v[3][j] OP v[4][j];

		0 = ((v1 + v2) + (v3 + v4) + v5) + ((v6 + v7) + (v8 + v9) + v10)


		*/

		// copy 4 elements of the 1st vector
		p_ = _mm256_loadu_pd(v[0] + j);

		switch (OP) {
		case op::add:
			switch (v.size())
			{
			case 10:
				v_ = _mm256_loadu_pd(v[9] + j);
				p_ = _mm256_add_pd(p_, v_);
			case 9:
				v_ = _mm256_loadu_pd(v[8] + j);
				p_ = _mm256_add_pd(p_, v_);
			case 8:
				v_ = _mm256_loadu_pd(v[7] + j);
				p_ = _mm256_add_pd(p_, v_);
			case 7:
				v_ = _mm256_loadu_pd(v[6] + j);
				p_ = _mm256_add_pd(p_, v_);
			case 6:
				v_ = _mm256_loadu_pd(v[5] + j);
				p_ = _mm256_add_pd(p_, v_);
			case 5:
				v_ = _mm256_loadu_pd(v[4] + j);
				p_ = _mm256_add_pd(p_, v_);
			case 4:
				v_ = _mm256_loadu_pd(v[3] + j);
				p_ = _mm256_add_pd(p_, v_);
			case 3:
				v_ = _mm256_loadu_pd(v[2] + j);
				p_ = _mm256_add_pd(p_, v_);
			case 2:
				v_ = _mm256_loadu_pd(v[1] + j);
				p_ = _mm256_add_pd(p_, v_);
			case 1: 
				; // first vector is already in p_
			}
			break;

		case op::sub:
			switch (v.size())
			{
			case 10:
				v_ = _mm256_loadu_pd(v[9] + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 9:
				v_ = _mm256_loadu_pd(v[8] + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 8:
				v_ = _mm256_loadu_pd(v[7] + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 7:
				v_ = _mm256_loadu_pd(v[6] + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 6:
				v_ = _mm256_loadu_pd(v[5] + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 5:
				v_ = _mm256_loadu_pd(v[4] + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 4:
				v_ = _mm256_loadu_pd(v[3] + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 3:
				v_ = _mm256_loadu_pd(v[2] + j);
				p_ = _mm256_sub_pd(p_, v_);
			case 2:
				v_ = _mm256_loadu_pd(v[1] + j);
				p_ = _mm256_sub_pd(p_, v_);
			//case 1:
			}
			break;

		case op::mul:
			switch (v.size())
			{
			case 10:
				v_ = _mm256_loadu_pd(v[9] + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 9:
				v_ = _mm256_loadu_pd(v[8] + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 8:
				v_ = _mm256_loadu_pd(v[7] + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 7:
				v_ = _mm256_loadu_pd(v[6] + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 6:
				v_ = _mm256_loadu_pd(v[5] + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 5:
				v_ = _mm256_loadu_pd(v[4] + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 4:
				v_ = _mm256_loadu_pd(v[3] + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 3:
				v_ = _mm256_loadu_pd(v[2] + j);
				p_ = _mm256_mul_pd(p_, v_);
			case 2:
				v_ = _mm256_loadu_pd(v[1] + j);
				p_ = _mm256_mul_pd(p_, v_);
			//case 1:
			}
			break;

		case op::div:
			switch (v.size())
			{
			case 10:
				v_ = _mm256_loadu_pd(v[9] + j);
				p_ = _mm256_div_pd(p_, v_);
			case 9:
				v_ = _mm256_loadu_pd(v[8] + j);
				p_ = _mm256_div_pd(p_, v_);
			case 8:
				v_ = _mm256_loadu_pd(v[7] + j);
				p_ = _mm256_div_pd(p_, v_);
			case 7:
				v_ = _mm256_loadu_pd(v[6] + j);
				p_ = _mm256_div_pd(p_, v_);
			case 6:
				v_ = _mm256_loadu_pd(v[5] + j);
				p_ = _mm256_div_pd(p_, v_);
			case 5:
				v_ = _mm256_loadu_pd(v[4] + j);
				p_ = _mm256_div_pd(p_, v_);
			case 4:
				v_ = _mm256_loadu_pd(v[3] + j);
				p_ = _mm256_div_pd(p_, v_);
			case 3:
				v_ = _mm256_loadu_pd(v[2] + j);
				p_ = _mm256_div_pd(p_, v_);
			case 2:
				v_ = _mm256_loadu_pd(v[1] + j);
				p_ = _mm256_div_pd(p_, v_);
			//case 1:
			}
			break;

		}

		_mm256_storeu_pd(p, p_);

		p += 4;
	}

	//_mm256_zeroall();

	for (; j < n; ++j)
	{
		*p = *(*(v.data()) + j);

		for (int k = 1; k < v.size(); ++k)
			switch (OP) {
			case op::add: *p += *(*(v.data() + k) + j); break;
			case op::sub: *p -= *(*(v.data() + k) + j); break;
			case op::mul: *p *= *(*(v.data() + k) + j); break;
			case op::div: *p /= *(*(v.data() + k) + j); break;
			}
		++p;
	}

	return 0;
}



template<op OP>
int v_op_avx_a(double* dest, const vect_t& v, int n)
{
	double* p = ALIGNED(dest);

	//_mm256_zeroall(); // zero all registers

	int j = 0;
	for (; j + 4 < n; j += 4)
	{
		__m256d v_;
		__m256d p_;

		/*
		dest[0] = v[0][j] OP v[1][j] OP v[2][j] OP v[3][j] OP v[4][j];

		0 = ((v1 + v2) + (v3 + v4) + v5) + ((v6 + v7) + (v8 + v9) + v10)


		*/

		// copy 4 elements of the 1st vector
		p_ = _mm256_load_pd(ALIGNED(v[0] + j));

		switch (OP) {
		case op::add:
			switch (v.size())
			{
			case 10:
				v_ = _mm256_load_pd(ALIGNED(v[9] + j));
				p_ = _mm256_add_pd(p_, v_);
			case 9:
				v_ = _mm256_load_pd(ALIGNED(v[8] + j));
				p_ = _mm256_add_pd(p_, v_);
			case 8:
				v_ = _mm256_load_pd(ALIGNED(v[7] + j));
				p_ = _mm256_add_pd(p_, v_);
			case 7:
				v_ = _mm256_load_pd(ALIGNED(v[6] + j));
				p_ = _mm256_add_pd(p_, v_);
			case 6:
				v_ = _mm256_load_pd(ALIGNED(v[5] + j));
				p_ = _mm256_add_pd(p_, v_);
			case 5:
				v_ = _mm256_load_pd(ALIGNED(v[4] + j));
				p_ = _mm256_add_pd(p_, v_);
			case 4:
				v_ = _mm256_load_pd(ALIGNED(v[3] + j));
				p_ = _mm256_add_pd(p_, v_);
			case 3:
				v_ = _mm256_load_pd(ALIGNED(v[2] + j));
				p_ = _mm256_add_pd(p_, v_);
			case 2:
				v_ = _mm256_load_pd(ALIGNED(v[1] + j));
				p_ = _mm256_add_pd(p_, v_);
			case 1:
				; // first vector is already in p_
			}
			break;

		case op::sub:
			switch (v.size())
			{
			case 10:
				v_ = _mm256_load_pd(ALIGNED(v[9] + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 9:
				v_ = _mm256_load_pd(ALIGNED(v[8] + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 8:
				v_ = _mm256_load_pd(ALIGNED(v[7] + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 7:
				v_ = _mm256_load_pd(ALIGNED(v[6] + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 6:
				v_ = _mm256_load_pd(ALIGNED(v[5] + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 5:
				v_ = _mm256_load_pd(ALIGNED(v[4] + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 4:
				v_ = _mm256_load_pd(ALIGNED(v[3] + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 3:
				v_ = _mm256_load_pd(ALIGNED(v[2] + j));
				p_ = _mm256_sub_pd(p_, v_);
			case 2:
				v_ = _mm256_load_pd(ALIGNED(v[1] + j));
				p_ = _mm256_sub_pd(p_, v_);
				//case 1:
			}
			break;

		case op::mul:
			switch (v.size())
			{
			case 10:
				v_ = _mm256_load_pd(ALIGNED(v[9] + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 9:
				v_ = _mm256_load_pd(ALIGNED(v[8] + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 8:
				v_ = _mm256_load_pd(ALIGNED(v[7] + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 7:
				v_ = _mm256_load_pd(ALIGNED(v[6] + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 6:
				v_ = _mm256_load_pd(ALIGNED(v[5] + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 5:
				v_ = _mm256_load_pd(ALIGNED(v[4] + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 4:
				v_ = _mm256_load_pd(ALIGNED(v[3] + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 3:
				v_ = _mm256_load_pd(ALIGNED(v[2] + j));
				p_ = _mm256_mul_pd(p_, v_);
			case 2:
				v_ = _mm256_load_pd(ALIGNED(v[1] + j));
				p_ = _mm256_mul_pd(p_, v_);
				//case 1:
			}
			break;

		case op::div:
			switch (v.size())
			{
			case 10:
				v_ = _mm256_load_pd(ALIGNED(v[9] + j));
				p_ = _mm256_div_pd(p_, v_);
			case 9:
				v_ = _mm256_load_pd(ALIGNED(v[8] + j));
				p_ = _mm256_div_pd(p_, v_);
			case 8:
				v_ = _mm256_load_pd(ALIGNED(v[7] + j));
				p_ = _mm256_div_pd(p_, v_);
			case 7:
				v_ = _mm256_load_pd(ALIGNED(v[6] + j));
				p_ = _mm256_div_pd(p_, v_);
			case 6:
				v_ = _mm256_load_pd(ALIGNED(v[5] + j));
				p_ = _mm256_div_pd(p_, v_);
			case 5:
				v_ = _mm256_load_pd(ALIGNED(v[4] + j));
				p_ = _mm256_div_pd(p_, v_);
			case 4:
				v_ = _mm256_load_pd(ALIGNED(v[3] + j));
				p_ = _mm256_div_pd(p_, v_);
			case 3:
				v_ = _mm256_load_pd(ALIGNED(v[2] + j));
				p_ = _mm256_div_pd(p_, v_);
			case 2:
				v_ = _mm256_load_pd(ALIGNED(v[1] + j));
				p_ = _mm256_div_pd(p_, v_);
				//case 1:
			}
			break;

		}

		_mm256_store_pd(p, p_);

		p += 4;
	}

	//_mm256_zeroall();

	for (; j < n; ++j)
	{
		*p = *(*(v.data()) + j);

		for (int k = 1; k < v.size(); ++k)
			switch (OP) {
			case op::add: *p += *(*(v.data() + k) + j); break;
			case op::sub: *p -= *(*(v.data() + k) + j); break;
			case op::mul: *p *= *(*(v.data() + k) + j); break;
			case op::div: *p /= *(*(v.data() + k) + j); break;
			}
		++p;
	}

	return 0;
}



double test(int n, int m, int k)
{
	//std::cout << "double test(" << n << ", " << m << ", " << k << ")\n";

	std::unique_ptr<double> dest1((double*)malloc(n * sizeof(double)));

	vect_t v1;
	std::vector<std::unique_ptr<double>> uptr;
	for (int i = 0; i < m; ++i)
	{
		double* p = (double*)malloc(n * sizeof(double));
		for (int j = 0; j < n; ++j)
			p[j] = i + j * 0.1 - k; // just some values
		v1.push_back(p);
		uptr.emplace_back(p);
	}

	// vector operations on aligned memory

	auto t1 = std::chrono::high_resolution_clock::now();

	// vector operations on align and unaligned memory
	v_op_avx<op::mul>(dest1.get(), v1, n);

	auto t2 = std::chrono::high_resolution_clock::now();

	std::chrono::duration<double, std::milli> ms = t2 - t1;

	//for (int k = 0; k < n; ++k)
	//{
	//	std::cout << *(dest1.get() + k) << " = ";
	//	for (int i = 0; i < m; ++i)
	//	{
	//		std::cout << *(v1[i] + k) << ", ";
	//	}
	//	std::cout << std::endl;
	//}
	//std::cout << std::endl;

	return ms.count();
}

double test_a(int n, int m, int k)
{
	//std::cout << "double test_a(" << n << ", " << m << ", " << k << ")\n";

	std::unique_ptr<double, decltype(aligned_free)> dest1(aligned_alloc_n_check<double>(n), aligned_free);
	CHECK_ALIGNED(dest1.get());

	vect_t v1;
	std::vector<std::unique_ptr<double, decltype(aligned_free)>> uptr;
	for (int i = 0; i < m; ++i)
	{
		double* p =
			aligned_alloc_n_check<double>(n * sizeof(double));
		for (int j = 0; j < n; ++j)
			p[j] = i + j * 0.1 - k; // just some values
		v1.push_back(p);
		uptr.emplace_back(p, aligned_free);
	}

	// vector operations on aligned memory

	auto t1 = std::chrono::high_resolution_clock::now();

	// vector operations on align and unaligned memory
	v_op_avx_a<op::mul>(dest1.get(), v1, n);

	auto t2 = std::chrono::high_resolution_clock::now();

	std::chrono::duration<double, std::milli> ms = t2 - t1;

	//for (int k = 0; k < n; ++k)
	//{
	//	std::cout << *(dest1.get() + k) << " = ";
	//	for (int i = 0; i < m; ++i)
	//	{
	//		std::cout << *(v1[i] + k) << ", ";
	//	}
	//	std::cout << std::endl;
	//}
	//std::cout << std::endl;

	return ms.count();
}


void main_test()
{
    std::cout << "main_test\n";

	int n = 10000; // number of elements in each vector
	int m = 10; // number of vectors (<= 10)
	int k = 100; // number of iterations

	// unaligned memory
	{
		double ms_max = -1.0;
		double ms_min = 1000000.0;
		std::vector<double> ms;
		ms.clear();
		// test unaligned memory
		for (int i = 0; i < k; ++i)
		{
			auto t = test(n, m, k);
			ms.push_back(t);
			if (t > ms_max) ms_max = t;
			if (t < ms_min) ms_min = t;
		}

		double sum = 0.0;
		int nsum = 0;
		for (int i = 0; i < k; ++i)
		{
			if (ms[i] >= ms_max)
				;
			else if (ms[i] <= ms_min)
				;
			else {
				sum += ms[i];
				++nsum;
			}
		}

		std::cout << "unaligned = " << (sum / nsum) << " ms (" << ms_min << " : " << ms_max << ")\n";
	}

	// aligned memory
	{
		double ms_max = -1.0;
		double ms_min = 1000000.0;
		std::vector<double> ms;
		ms.clear();
		// test aligned memory
		for (int i = 0; i < k; ++i)
		{
			auto t = test_a(n, m, k);
			ms.push_back(t);
			if (t > ms_max) ms_max = t;
			if (t < ms_min) ms_min = t;
		}

		double sum = 0.0;
		int nsum = 0;
		for (int i = 0; i < k; ++i)
		{
			if (ms[i] >= ms_max)
				;
			else if (ms[i] <= ms_min)
				;
			else {
				sum += ms[i];
				++nsum;
			}
		}

		std::cout << "aligned = " << (sum / nsum) << " ms (" << ms_min << " : " << ms_max << ")\n";
	}
	
}

int main()
{
	//
	// THERE IS NO DIFFERENCE IN PERFORMANCE BETWEEN ALIGNED AND UNALIGNED MEMORY FOR AVX2 INSTRUCTIONS!
	//

	std::cout << "AlignOrNotAlign\n";

	main_test();

	main_test();

	return 0;
}
