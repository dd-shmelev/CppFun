// SimpleParse.cpp
//

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <array>
#include <random>
#include "..\Stopwatch\stopwatch.h"

#include <stdlib.h>     // strtod
#include <iostream>

#include "a2f_simple_parse.h"


const std::vector<std::string> valid_numbers =
{
	"0", "1", "-1", "123456789", "-123456789", "01", "0001",
	"+1", "+123", "+1e+12", "+0.123", "+1e2", "+0e1", "+.0e2", "+.0e-2",
	".0", "0.", ".",
	"1.1", "1.2", "1.3", "1.4", "1.5", "1.6", "1.7", "1.8", "1.9", "2.0", "2.00000000000001", "2.00000000000009",
	"-1.1", "-1.2", "-1.3", "-1.4", "-1.5", "-1.6", "-1.7", "-1.8", "-1.9", "-2.0", "-2.00000000000001", "-2.00000000000009",
	"123456789.0e100", "123456789.0e-100", "-123456789.0e100",
	"-123456789.0e-100", "-123456789.0e+100", "-123456789.0e+1", "-123456789.0e1"
};

const std::vector<std::string> invalid_numbers =
{
	"", "abc", "e1", "1e", "-1e", "-1.2e", "1.e", ".e", "1-", "123u", "0.1e+2.0"
};

void test_simple_parse()
{
	const char* end;
	const char* end2;
	for (auto& num : valid_numbers)
	{
		//std::cout << "> " << num << '\n';
		auto ret = simple_parse(num.c_str(), &end);
		if (ret.type == simple_parse_info::Text)
		{
			std::cout << "error: " << num << '\n';
		}

		double d;
		auto ret2 = a2f(num.c_str(), d, &end2);
		if (ret2.type != ret.type)
		{
			std::cout << "2) error: " << num << '\n';
		}

		if (end != end2)
		{
			std::cout << "3) error: " << num << '\n';
		}

		char* endptr;
		errno = 0;
		auto d0 = strtod(num.c_str(), &endptr);
		if (d != d0)
		{
			std::cout << "4) error: " << num << ": " << d << " != " << d0 << '\n';
		}
	}

	for (auto& txt : invalid_numbers)
	{
		auto ret = simple_parse(txt.c_str(), &end);
		if (ret.type != simple_parse_info::Text)
		{
			std::cout << "error: " << txt << '\n';
		}

		double d;
		auto ret2 = a2f(txt.c_str(), d, &end2);
		if (ret2.type != ret.type)
		{
			std::cout << "2) error: " << txt << '\n';
		}

		if (end != end2)
		{
			std::cout << "3) error: " << txt << '\n';
		}
	}
}

double test_strtod(const std::vector<std::string>& src, int n)
{
	double res = 0;
	for (int i = 0; i < n; ++i)
	{
		for (const auto& s : src)
		{
			res += strtod(s.c_str(), nullptr);
		}
	}
	return res;
}

double test_str2d(const std::vector<std::string>& src, int n)
{
	double d;
	double res = 0;
	for (int i = 0; i < n; ++i)
	{
		for (const auto& s : src)
		{
			auto ret = a2f(s.c_str(), d);
			res += d;
		}
	}
	return res;
}

void performance_test()
{
	const std::vector<std::string> numbers = {
		"1", "2", "3", "4", "5", "-1", "-25", "111", "-76",
		"1234567890123456789", "-12345678901234567",
		"12345.6789", "-9.87654321", "0.0000123", "-0.0000321"
		"12345e-10", "12345e+10", "-.012345e+10", "-123.45e-5",
		"12345E-10", "12345E10", "-.012345E+10", "-123.45E-05",
		"1.000", "100.00", "-1000.000"
	};

	int n = 2000000;

	using stopwatch_t = microbenchmarking::stopwatch<>;
	stopwatch_t sw;

	auto res_1 = test_strtod(numbers, n);
	std::cout << "strtod() " << std::chrono::duration_cast<std::chrono::nanoseconds>(sw.elapsed()).count() << "s\n";

	sw.reset();

	auto res_2 = test_str2d(numbers, n);
	std::cout << "str2d() " << std::chrono::duration_cast<std::chrono::nanoseconds>(sw.elapsed()).count() << "s\n";


	if (res_1 != res_2)
		std::cout << "error: " << res_1 << " != " << res_2 << '\n';
}

int main()
{
    std::cout << "SimpleParse\n";

	test_simple_parse();

	performance_test();
}

