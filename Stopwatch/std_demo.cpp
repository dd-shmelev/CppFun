// std_demo.cpp

#include <iostream>
//#include <iomanip>
//#include <type_traits>
//#include <typeinfo>
//#include <thread>
#include "stopwatch.h"

// see https://stackoverflow.com/questions/22387586/measuring-execution-time-of-a-function-in-c


void std_chrono_demo(int argc)
{
	double result = 0.;

	const auto start = std::chrono::high_resolution_clock::now(); // first call to now() to get the start time
	result = log2(exp(argc + 1.10)) / 1.4 + log2(exp(argc + 2.10)) / 1.5 + log2(exp(argc + 3.10) / 1.6);
	const auto end = std::chrono::high_resolution_clock::now(); // second call to now() to get the end time

	std::cout << "result = " << result << std::endl;

	//-----------------------------------------------------------------

	result = 0.0;

	microbenchmarking::stopwatch<std::chrono::high_resolution_clock> sw;
	sw.reset(); // reset the stopwatch to get a fresh start time
	result = log2(exp(argc + 1.11)) / 1.4 + log2(exp(argc + 2.11)) / 1.5 + log2(exp(argc + 3.11)) / 1.6;
	const auto dur = sw.elapsed(); // get the elapsed time since the stopwatch was reset

	std::cout << "result = " << result << std::endl;

	//-----------------------------------------------------------------

	std::cout
		<< "1st calc took " << (end - start) << std::endl
		<< "2nd calc took " << dur << std::endl;

}

void std_chrono_demo2(int argc)
{
	double result = 0.;

	microbenchmarking::stopwatch<std::chrono::high_resolution_clock> sw;
	sw.reset(); // reset the stopwatch to get a fresh start time
	result = log2(exp(argc + 1.11)) / 1.4 + log2(exp(argc + 2.11)) / 1.5 + log2(exp(argc + 3.11)) / 1.6;
	const auto dur = sw.elapsed(); // get the elapsed time since the stopwatch was reset

	std::cout << "result = " << result << std::endl;

	//-----------------------------------------------------------------

	result = 0.0;

	const auto start = std::chrono::high_resolution_clock::now(); // first call to now() to get the start time
	result = log2(exp(argc + 1.10)) / 1.4 + log2(exp(argc + 2.10)) / 1.5 + log2(exp(argc + 3.10) / 1.6);
	const auto end = std::chrono::high_resolution_clock::now(); // second call to now() to get the end time

	std::cout << "result = " << result << std::endl;

	//-----------------------------------------------------------------

	std::cout
		<< "1st calc took " << (end - start) << std::endl
		<< "2nd calc took " << dur << std::endl;

}
