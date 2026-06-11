// AvxVectorOpsSigLib.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <emmintrin.h>
#include <immintrin.h>
#include <chrono>
#include <vector>
#include <thread>

#include "..\Stopwatch\stopwatch.h"

constexpr int sz = 40*8; // for sz=40 factor 4 or 5 is better, for 40*2 factor 1fma is better and for >=40*4 factor 5fma is better, 80 * 16;
constexpr int repeats = 3000;

void test1()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;

	microbenchmarking::stopwatch<> sw1;

	for (int repeat = 0; repeat < repeats; ++repeat) {
		for (int i = 0; i < sz_; ++i) {
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test1: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
}


void test1fma()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;

	microbenchmarking::stopwatch<> sw1;

	for (int repeat = 0; repeat < repeats; ++repeat) {
		for (int i = 0; i < sz_; ++i) {
			// Using FMA instructions:
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test1fma: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
}


void test2()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;

	microbenchmarking::stopwatch<> sw1;
	for (int repeat = 0; repeat < repeats; ++repeat) {
		for (int i = 0; i < sz_; ) {
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test2: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
}


void test2fma()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;

	microbenchmarking::stopwatch<> sw1;
	for (int repeat = 0; repeat < repeats; ++repeat) {
		for (int i = 0; i < sz_; ) {
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test2fma: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
}


void test4()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;


	microbenchmarking::stopwatch<> sw1;
	for (std::size_t repeat = 0; repeat < repeats; ++repeat) {
		std::size_t i = 0;
		for (; i + 3 < sz_; ) {
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
		}

		// Handle remaining elements
		for (; i < sz_; ) {
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test4: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
}


void test4fma()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;


	microbenchmarking::stopwatch<> sw1;
	for (std::size_t repeat = 0; repeat < repeats; ++repeat) {
		std::size_t i = 0;
		for (; i + 3 < sz_; ) {
			// Using FMA instructions:
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
		}

		// Handle remaining elements
		for (; i < sz_; ) {
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test4fma: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
	// OPTIONS: /permissive- /GS /GL /Zi /Gm- /O2 /Ob2 /sdl /Zc:inline /fp:precise /errorReport:prompt /WX- /Zc:forScope /arch:AVX2 /Gd /Oi /MD /FC /EHsc /FAs /Ot
}



void test5()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;


	microbenchmarking::stopwatch<> sw1;
	for (std::size_t repeat = 0; repeat < repeats; ++repeat) {
		for (std::size_t i = 0; i < sz_; ) {
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test5: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
}


void test5fma()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;


	microbenchmarking::stopwatch<> sw1;
	for (std::size_t repeat = 0; repeat < repeats; ++repeat) {
		for (std::size_t i = 0; i < sz_; ) {
			// Using FMA instructions:
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test5fma (is it still the best?): " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
	// OPTIONS: /permissive- /GS /GL /Zi /Gm- /O2 /Ob2 /sdl /Zc:inline /fp:precise /errorReport:prompt /WX- /Zc:forScope /arch:AVX2 /Gd /Oi /MD /FC /EHsc /FAs /Ot
}


void test7()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;


	microbenchmarking::stopwatch<> sw1;
	for (std::size_t repeat = 0; repeat < repeats; ++repeat) {
		std::size_t i = 0;
		for (; i+6 < sz_; ) {
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
		}

		// Handle remaining elements
		for (; i < sz_; ) {
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test7: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
}


void test7fma()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;


	microbenchmarking::stopwatch<> sw1;
	for (std::size_t repeat = 0; repeat < repeats; ++repeat) {
		std::size_t i = 0;
		for (; i+6 < sz_; ) {
			// Using FMA instructions:
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
		}

		// Handle remaining elements
		for (; i < sz_; ) {
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test7fma: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
	// OPTIONS: /permissive- /GS /GL /Zi /Gm- /O2 /Ob2 /sdl /Zc:inline /fp:precise /errorReport:prompt /WX- /Zc:forScope /arch:AVX2 /Gd /Oi /MD /FC /EHsc /FAs /Ot
}


void test10()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;

	microbenchmarking::stopwatch<> sw1;
	for (int repeat = 0; repeat < repeats; ++repeat) {
		for (int i = 0; i < sz_; ) {
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;

			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;

			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;

			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;

			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;

			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;

			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;

			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;

			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;

			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test10: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
}


void test10fma()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;

	microbenchmarking::stopwatch<> sw1;
	for (int repeat = 0; repeat < repeats; ++repeat) {
		for (int i = 0; i < sz_; ) {
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;

			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;

			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;

			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;

			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;

			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;

			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;

			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;

			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;

			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test10fma: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
}


void test20()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;

	microbenchmarking::stopwatch<> sw1;
	for (int repeat = 0; repeat < repeats; ++repeat) {
		for (register int i = 0; i < sz_; /*i += 20*/) {
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test20: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
}


void test20fma()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;

	microbenchmarking::stopwatch<> sw1;
	for (int repeat = 0; repeat < repeats; ++repeat) {
		for (register int i = 0; i < sz_; /*i += 20*/) {
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test20fma: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
}


void test40()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;

	microbenchmarking::stopwatch<> sw1;
	for (int repeat = 0; repeat < repeats; ++repeat) {
		for (register int i = 0; i < sz_; ) {
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;

			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
			vector2_256[i] = _mm256_add_pd(vector2_256[i], _mm256_mul_pd(vector1_256[i], scalar_256));
			++i;
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test40: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
}


void test40fma()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;

	microbenchmarking::stopwatch<> sw1;
	for (int repeat = 0; repeat < repeats; ++repeat) {
		for (register int i = 0; i < sz_; ) {
			// Using FMA instructions:
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;

			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
			vector2_256[i] = _mm256_fmadd_pd(vector1_256[i], scalar_256, vector2_256[i]);
			++i;
		}
	}
	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test40fma: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
}


//////////////////////////////////////////////////


template<std::size_t base, std::size_t count>
struct unroll_helper
{
	inline static void calc(__m256d* vector2_256, __m256d const* vector1_256, __m256d const& scalar_256)
	{
		vector2_256[base] = _mm256_add_pd(vector2_256[base], _mm256_mul_pd(vector1_256[base], scalar_256));

		unroll_helper<base + 1, count - 1>::calc(vector2_256, vector1_256, scalar_256);
	}
};

template<std::size_t base>
struct unroll_helper<base, 1>
{
	inline static void calc(__m256d* vector2_256, __m256d const* vector1_256, __m256d const& scalar_256)
	{
		vector2_256[base] = _mm256_add_pd(vector2_256[base], _mm256_mul_pd(vector1_256[base], scalar_256));
	}
};

template<std::size_t base, std::size_t count>
inline void calc(__m256d* vector2_256, __m256d const* vector1_256, __m256d const& scalar_256)
{
	unroll_helper<base, count>::calc(vector2_256, vector1_256, scalar_256);
}


void test20b()
{
	constexpr double scalar = 1.23456789;

	std::vector<double> vector1(sz, 0), vector2(sz, 0);

	for (int i = 0; i < sz; ++i)
	{
		vector1[i] = i * 0.1;
		vector2[i] = i * 0.2;
	}

	const auto scalar_256 = _mm256_set1_pd(scalar);
	const auto scalar_128 = _mm_set1_pd(scalar);

	auto vector1_256 = reinterpret_cast<__m256d const*>(vector1.data());
	auto vector2_256 = reinterpret_cast<__m256d*>(vector2.data());
	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto sz_ = sz / step;


	microbenchmarking::stopwatch<> sw1;

	for (int repeat = 0; repeat < repeats; ++repeat) {
		calc<0, sz_>(vector2_256, vector1_256, scalar_256);
	}

	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < sz; ++i) {
		total += vector2[i];
	}

	std::cout << total << " ";
	std::cout << "test20b: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
}



constexpr std::size_t _b_size_ = 55;
std::size_t n = 10000;


void nestedLoops_1fma(int my_b_size)
{
	std::size_t b_size = my_b_size;
	std::size_t a_size_factor = 200;
	std::size_t a_size = b_size * a_size_factor;
	std::size_t res_size = (a_size + 1) * b_size;

	std::vector<double> a_vect(a_size, 0), b_vect(b_size + 4 /*padding*/, 0), res_vect(res_size, 0);

	for (int i = 0; i < a_size; ++i)
		a_vect[i] = i * 0.1;

	for (int i = 0; i < b_size; ++i)
		b_vect[i] = i * 0.2;

	for (int i = 0; i < res_size; ++i)
		res_vect[i] = i * 0.3;


	//auto a_256 = reinterpret_cast<__m256d*>(a_vect.data());
	auto b_256 = reinterpret_cast<__m256d const*>(b_vect.data());
	auto res_256 = reinterpret_cast<__m256d*>(res_vect.data());

	double* a = a_vect.data();
	//double const* b = b_vect.data();
	//double* res = res_vect.data();

	auto step = sizeof(__m256d) / sizeof(double);
	auto b_sz = (b_size - 1 + step) / step;

	microbenchmarking::stopwatch<> sw1;

	for (std::size_t repeat = 0; repeat < n; ++repeat) {

		for (std::size_t a_i = 0; a_i < a_size; ++a_i) {

			const auto sc_256 = _mm256_set1_pd(a[a_i]);

			std::size_t k = a_i * b_size;
			auto res_256_ = res_256 + k/step;

			for (std::size_t j = 0; j < b_sz; ++j) {
				res_256_[j] = _mm256_fmadd_pd(b_256[j], sc_256, res_256_[j]);
			}
		}
	}

	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < res_size; ++i)
		total += res_vect[i];

	std::cout << total << " ";
	std::cout << "1fma: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
	// OPTIONS: /permissive- /GS /GL /Zi /Gm- /O2 /Ob2 /sdl /Zc:inline /fp:precise /errorReport:prompt /WX- /Zc:forScope /arch:AVX2 /Gd /Oi /MD /FC /EHsc /FAs /Ot
}


void nestedLoops_5fma(int my_b_size)
{
	std::size_t b_size = my_b_size;
	std::size_t a_size_factor = 200;
	std::size_t a_size = b_size * a_size_factor;
	std::size_t res_size = (a_size + 1) * b_size;

	std::vector<double> a_vect(a_size, 0), b_vect(b_size + 4 /*padding*/, 0), res_vect(res_size, 0);

	for (int i = 0; i < a_size; ++i)
		a_vect[i] = i * 0.1;

	for (int i = 0; i < b_size; ++i)
		b_vect[i] = i * 0.2;

	for (int i = 0; i < res_size; ++i)
		res_vect[i] = i * 0.3;

	//auto a_256 = reinterpret_cast<__m256d*>(a_vect.data());
	auto b_256 = reinterpret_cast<__m256d const*>(b_vect.data());
	auto res_256 = reinterpret_cast<__m256d*>(res_vect.data());

	double* a = a_vect.data();
	//double const* b = b_vect.data();
	//double* res = res_vect.data();

	constexpr auto step = sizeof(__m256d) / sizeof(double);
	//constexpr auto a_sz = a_size / step;
	//constexpr auto b_sz_full = b_size / step;
	auto b_sz = (b_size - 1 + step) / step;
	const auto b_sz_ = b_sz - 5;
	//constexpr auto res_sz = res_size / step;

	microbenchmarking::stopwatch<> sw1;

	for (std::size_t repeat = 0; repeat < n; ++repeat) {

		for (std::size_t a_i = 0; a_i < a_size; ++a_i) {

			const auto sc_256 = _mm256_set1_pd(a[a_i]);

			std::size_t k = a_i * b_size;
			auto res_256_ = res_256 + k / step;
			
			std::size_t j = 0;
			for ( ; j <= b_sz_; ) {

				res_256_[j++] = _mm256_fmadd_pd(b_256[j], sc_256, res_256_[j]);
				res_256_[j++] = _mm256_fmadd_pd(b_256[j], sc_256, res_256_[j]);
				res_256_[j++] = _mm256_fmadd_pd(b_256[j], sc_256, res_256_[j]);
				res_256_[j++] = _mm256_fmadd_pd(b_256[j], sc_256, res_256_[j]);
				res_256_[j++] = _mm256_fmadd_pd(b_256[j], sc_256, res_256_[j]);

			}
			for (; j < b_sz; ++j) {
				res_256_[j] = _mm256_fmadd_pd(b_256[j], sc_256, res_256_[j]);
			}

		}
	}

	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < res_size; ++i)
		total += res_vect[i];

	std::cout << total << " ";
	std::cout << "5fma: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
	// OPTIONS: /permissive- /GS /GL /Zi /Gm- /O2 /Ob2 /sdl /Zc:inline /fp:precise /errorReport:prompt /WX- /Zc:forScope /arch:AVX2 /Gd /Oi /MD /FC /EHsc /FAs /Ot
}


template<int base, int count>
struct unroll_helper2
{
	inline static void calc(__m256d* res_256_, __m256d const* b_256, __m256d const& sc_256)
	{
		res_256_[base] = _mm256_fmadd_pd(b_256[base], sc_256, res_256_[base]);
		unroll_helper2<base + 1, count - 1>::calc(res_256_, b_256, sc_256);
	}
};

template<int base>
struct unroll_helper2<base, 1>
{
	inline static void calc(__m256d* res_256_, __m256d const* b_256, __m256d const& sc_256)
	{
		res_256_[base] = _mm256_fmadd_pd(b_256[base], sc_256, res_256_[base]);
	}
};

template<int base, int count>
inline void calc2(__m256d* res_256_, __m256d const* b_256, __m256d const& sc_256)
{
	unroll_helper2<base, count>::calc(res_256_, b_256, sc_256);
}


void nestedLoops_5fma_unroll(int my_b_size)
{
	std::size_t b_size = my_b_size;
	std::size_t a_size_factor = 200;
	std::size_t a_size = b_size * a_size_factor;
	std::size_t res_size = (a_size + 1) * b_size;

	std::vector<double> a_vect(a_size, 0), b_vect(b_size + 4 /*padding*/, 0), res_vect(res_size, 0);

	for (int i = 0; i < a_size; ++i)
		a_vect[i] = i * 0.1;

	for (int i = 0; i < b_size; ++i)
		b_vect[i] = i * 0.2;

	for (int i = 0; i < res_size; ++i)
		res_vect[i] = i * 0.3;

	//auto a_256 = reinterpret_cast<__m256d*>(a_vect.data());
	auto b_256 = reinterpret_cast<__m256d const*>(b_vect.data());
	auto res_256 = reinterpret_cast<__m256d*>(res_vect.data());

	double* a = a_vect.data();

	constexpr auto step = sizeof(__m256d) / sizeof(double);
	constexpr auto b_sz = (_b_size_ - 1 + step) / step;

	microbenchmarking::stopwatch<> sw1;

	for (std::size_t repeat = 0; repeat < n; ++repeat) {

		for (std::size_t a_i = 0; a_i < a_size; ++a_i) {
			const auto sc_256 = _mm256_set1_pd(a[a_i]);
			auto res_256_ = res_256 + (a_i * b_size) / step;
			calc2<0, b_sz>(res_256_, b_256, sc_256);
		}

	} // end of repeat

	//std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	auto t1 = sw1.elapsed();

	double total = 0;
	for (int i = 0; i < res_size; ++i)
		total += res_vect[i];

	std::cout << total << " ";
	std::cout << "5fma unroll template: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
	// OPTIONS: /permissive- /GS /GL /Zi /Gm- /O2 /Ob2 /sdl /Zc:inline /fp:precise /errorReport:prompt /WX- /Zc:forScope /arch:AVX2 /Gd /Oi /MD /FC /EHsc /FAs /Ot
}



int main(int argc, char* argv[])
{
	std::cout << "Find the fastest implementation for vector1 * scalar + vector2 => vector2\n";

	//test1();
	//test1fma();
	//test2();
	//test2fma();
	//test4();
	//test4fma();
	//test5();
	//test5fma();
	//test7();
	//test7fma();
	//test10();
	//test10fma();
	//test20();
	//test20fma();
	//test40();
	//test40fma();
	//std::cout << "-----\n";


	//test1();
	//test1fma();
	//test2();
	//test2fma();
	//test4();
	//test4fma();
	//test5();
	//test5fma();
	//test7();
	//test7fma();
	//test10();
	//test10fma();
	//test20();
	//test20fma();
	//test40();
	//test40fma();
	//std::cout << "-----\n";


	//test5fma();

	int my_b_size = _b_size_ + (argc - 1);



	nestedLoops_1fma(my_b_size);
	nestedLoops_5fma(my_b_size);
	nestedLoops_5fma_unroll(my_b_size);
	std::cout << "-----\n";

	nestedLoops_1fma(my_b_size);
	nestedLoops_5fma(my_b_size);
	nestedLoops_5fma_unroll(my_b_size);

	return 0;
}
