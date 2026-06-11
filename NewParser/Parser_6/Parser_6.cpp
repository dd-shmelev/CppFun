// Parser_6.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "pch.h"
#include <chrono>
#include "AnalyserClasses.h"

void Test1();
void Test2();
void Test3();
void Test4();
void Test5();

void XfTest1();
void XfTest2();
void XfTest3();
void XfTest4();
void XfTest5();
void XfTest6();
void XfTest7();

// Parser interface:
CFormulaTreeBase* Parse6(const std::string& s);

extern int error_count;

int main()
{
    std::cout << "Parser 6\n";

    error_count = 0;
    auto t1 = std::chrono::high_resolution_clock::now();
    Test1();
    Test2();
    Test3();
    Test4();
    Test5();

    XfTest1();
    XfTest2();
    XfTest3();
    XfTest4();
    XfTest5();
    XfTest6();
    XfTest7();
    auto t2 = std::chrono::high_resolution_clock::now();
    auto t = t2 - t1;
    std::cout << "\nTotal number of errors: " << error_count 
        << "\nduration = " << std::chrono::duration_cast <std::chrono::milliseconds>(t) << "\n";

    return error_count;
}
