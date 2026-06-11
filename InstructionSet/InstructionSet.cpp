// InstructionSet.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

#include "InstructionSet.h"

const InstructionSet::InstructionSet_Internal InstructionSet::CPU_Rep;


int main()
{
    std::cout << "InstructionSet\n";

	std::cout 
		<< InstructionSet::Vendor() << "\n"
		<< InstructionSet::Brand() << "\n"
		<< (InstructionSet::AVX() ? "AVX\n" : "")
		<< (InstructionSet::AVX2() ? "AVX2\n" : "")
		<< (InstructionSet::AVX512F() ? "AVX512F\n" : "")
		<< (InstructionSet::AVX512PF() ? "AVX512PF\n" : "")
		<< (InstructionSet::AVX512ER() ? "AVX512ER\n" : "")
		<< (InstructionSet::AVX512CD() ? "AVX512CD\n" : "")
		<< (InstructionSet::SSE() ? "SSE\n" : "")
		<< (InstructionSet::SSE2() ? "SSE2\n" : "")
		<< (InstructionSet::SSE3() ? "SSE3\n" : "")
		<< (InstructionSet::SSE41() ? "SSE41\n" : "")
		<< (InstructionSet::SSE42() ? "SSE42\n" : "")
		<< (InstructionSet::SSE4a() ? "SSE4a\n" : "")
		;


}
