/*
Copyright 2025 Dmitry D Shmelev

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

	http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
*/

// main.cpp: microbenchmarking::stopwatch class example

//TODO: 
// - stopwatch<> examples
// - stopwatch<std::chrono::system_clock> examples
// - stopwatch unit tests (using Boost.Test)

#include <iostream>
#include <cmath>
#include "stopwatch.h"


int main(int argc, char* argv[])
{
	using clock_t = std::chrono::high_resolution_clock;

	double result = 0.;

	const auto start = clock_t::now(); // first call to now() to get the start time
	result = log2(exp(argc + 1.10)) / 1.4 + log2(exp(argc + 2.10)) / 1.5 + log2(exp(argc + 3.10) / 1.6);
	const auto end = clock_t::now(); // second call to now() to get the end time

	std::cout << "result = " << result << ", formula execution time measured using direct calls to now(): " << (end - start) << std::endl;

	//-----------------------------------------------------------------

	microbenchmarking::stopwatch<clock_t> sw; // c-tor calls reset() internally
	result = log2(exp(argc + 1.11)) / 1.4 + log2(exp(argc + 2.11)) / 1.5 + log2(exp(argc + 3.11)) / 1.6;
	const auto dur = sw.elapsed(); // get the elapsed time since the stopwatch was reset

	std::cout << "result = " << result << ", formula execution time measured using microbenchmarking::stopwatch: " << dur << std::endl;

	//-----------------------------------------------------------------

	return 0;
}

/*

OUTPUT
-----------------------------------
result = 10.3826, formula execution time measured using direct calls to now(): 0ns
result = 8.87146, formula execution time measured using microbenchmarking::stopwatch: 500ns



GENERATED ASSEMBLY WITH SOURCE CODE
-----------------------------------

Note that the first call to exp() happens AFTER the second call to now() when not using microbenchmarking::stopwatch,
so the time spent calculating the formula with exp and log2 is not measured

			const auto start = clock_t::now(); // first call to now() to get the start time
		00007FF6E7902446  lea         rcx,[rsp+20h]
>>>		00007FF6E790244B  call        std::chrono::steady_clock::now (07FF6E7901490h)
			result = log2(exp(argc + 1.10)) / 1.4 + log2(exp(argc + 2.10)) / 1.5 + log2(exp(argc + 3.10) / 1.6);
		00007FF6E7902450  cvtdq2pd    xmm10,xmm10
			const auto end = clock_t::now(); // second call to now() to get the end time
		00007FF6E7902455  lea         rcx,[end]
>>>		00007FF6E790245A  call        std::chrono::steady_clock::now (07FF6E7901490h)

			std::cout << "result = " << result << ", formula execution time measured using direct calls to now(): " << (end - start) << std::endl;
		00007FF6E790245F  lea         rdx,[string "result = " (07FF6E7904430h)]
		00007FF6E7902466  mov         rcx,qword ptr [__imp_std::cout (07FF6E7904148h)]
		00007FF6E790246D  call        std::operator<<<std::char_traits<char> > (07FF6E7901000h)
		00007FF6E7902472  mov         rbx,rax
			result = log2(exp(argc + 1.10)) / 1.4 + log2(exp(argc + 2.10)) / 1.5 + log2(exp(argc + 3.10) / 1.6);
		00007FF6E7902475  movaps      xmm0,xmm10
		00007FF6E7902479  addsd       xmm0,mmword ptr [__real@3ff199999999999a (07FF6E79045B8h)]
>>>		00007FF6E7902481  call        exp (07FF6E79035A4h)
		00007FF6E7902486  call        log2 (07FF6E79035AAh)


MAIN FUNCTION ASSEMBLY WITH SOURCE CODE IN FULL:



int main(int argc, char* argv[])
{
00007FF6E7902430  push        rbx
00007FF6E7902432  sub         rsp,70h
00007FF6E7902436  movaps      xmmword ptr [rsp+60h],xmm6
00007FF6E790243B  movaps      xmmword ptr [rsp+50h],xmm10
00007FF6E7902441  movd        xmm10,ecx
	using clock_t = std::chrono::high_resolution_clock;

	double result = 0.;

	const auto start = clock_t::now(); // first call to now() to get the start time
00007FF6E7902446  lea         rcx,[rsp+20h]
00007FF6E790244B  call        std::chrono::steady_clock::now (07FF6E7901490h)
	result = log2(exp(argc + 1.10)) / 1.4 + log2(exp(argc + 2.10)) / 1.5 + log2(exp(argc + 3.10) / 1.6);
00007FF6E7902450  cvtdq2pd    xmm10,xmm10
	const auto end = clock_t::now(); // second call to now() to get the end time
00007FF6E7902455  lea         rcx,[end]
00007FF6E790245A  call        std::chrono::steady_clock::now (07FF6E7901490h)

	std::cout << "result = " << result << ", formula execution time measured using direct calls to now(): " << (end - start) << std::endl;
00007FF6E790245F  lea         rdx,[string "result = " (07FF6E7904430h)]
00007FF6E7902466  mov         rcx,qword ptr [__imp_std::cout (07FF6E7904148h)]
00007FF6E790246D  call        std::operator<<<std::char_traits<char> > (07FF6E7901000h)
00007FF6E7902472  mov         rbx,rax
	result = log2(exp(argc + 1.10)) / 1.4 + log2(exp(argc + 2.10)) / 1.5 + log2(exp(argc + 3.10) / 1.6);
00007FF6E7902475  movaps      xmm0,xmm10
00007FF6E7902479  addsd       xmm0,mmword ptr [__real@3ff199999999999a (07FF6E79045B8h)]
00007FF6E7902481  call        exp (07FF6E79035A4h)
00007FF6E7902486  call        log2 (07FF6E79035AAh)
00007FF6E790248B  movaps      xmm6,xmm0
00007FF6E790248E  divsd       xmm6,mmword ptr [__real@3ff6666666666666 (07FF6E79045C8h)]
00007FF6E7902496  movaps      xmm0,xmm10
00007FF6E790249A  addsd       xmm0,mmword ptr [__real@4000cccccccccccd (07FF6E79045E0h)]
00007FF6E79024A2  call        exp (07FF6E79035A4h)
00007FF6E79024A7  call        log2 (07FF6E79035AAh)
00007FF6E79024AC  divsd       xmm0,mmword ptr [__real@3ff8000000000000 (07FF6E79045D0h)]
00007FF6E79024B4  addsd       xmm6,xmm0
00007FF6E79024B8  movaps      xmm0,xmm10
00007FF6E79024BC  addsd       xmm0,mmword ptr [__real@4008cccccccccccd (07FF6E79045F0h)]
00007FF6E79024C4  call        exp (07FF6E79035A4h)
00007FF6E79024C9  divsd       xmm0,mmword ptr [__real@3ff999999999999a (07FF6E79045D8h)]
00007FF6E79024D1  call        log2 (07FF6E79035AAh)
00007FF6E79024D6  addsd       xmm6,xmm0

	std::cout << "result = " << result << ", formula execution time measured using direct calls to now(): " << (end - start) << std::endl;
00007FF6E79024DA  movaps      xmm1,xmm6
00007FF6E79024DD  mov         rcx,rbx
00007FF6E79024E0  call        qword ptr [__imp_std::basic_ostream<char,std::char_traits<char> >::operator<< (07FF6E7904080h)]
00007FF6E79024E6  mov         rcx,rax
00007FF6E79024E9  lea         rdx,[string ", formula execution time measur@"... (07FF6E7904530h)]
00007FF6E79024F0  call        std::operator<<<std::char_traits<char> > (07FF6E7901000h)
00007FF6E79024F5  mov         rcx,qword ptr [end]
00007FF6E79024FA  sub         rcx,qword ptr [start]
00007FF6E79024FF  mov         qword ptr [start],rcx
00007FF6E7902504  lea         rdx,[rsp+20h]
00007FF6E7902509  mov         rcx,rax
00007FF6E790250C  call        std::chrono::operator<<<char,std::char_traits<char>,__int64,std::ratio<1,1000000000> > (07FF6E7901570h)
00007FF6E7902511  lea         rdx,[std::endl<char,std::char_traits<char> > (07FF6E79011E0h)]
00007FF6E7902518  mov         rcx,rax
00007FF6E790251B  call        qword ptr [__imp_std::basic_ostream<char,std::char_traits<char> >::operator<< (07FF6E7904138h)]

	//-----------------------------------------------------------------

	microbenchmarking::stopwatch<clock_t> sw; // c-tor calls reset() internally
00007FF6E7902521  lea         rax,[microbenchmarking::stopwatch<std::chrono::steady_clock>::`vftable' (07FF6E79044A0h)]
00007FF6E7902528  mov         qword ptr [sw],rax
00007FF6E790252D  lea         rcx,[rsp+20h]
00007FF6E7902532  call        std::chrono::steady_clock::now (07FF6E7901490h)
00007FF6E7902537  mov         rbx,qword ptr [rax]
00007FF6E790253A  mov         qword ptr [rsp+38h],rbx
00007FF6E790253F  mov         dword ptr [rsp+40h],1
	result = log2(exp(argc + 1.11)) / 1.4 + log2(exp(argc + 2.11)) / 1.5 + log2(exp(argc + 3.11)) / 1.6;
00007FF6E7902547  movaps      xmm0,xmm10
00007FF6E790254B  addsd       xmm0,mmword ptr [__real@3ff1c28f5c28f5c3 (07FF6E79045C0h)]
00007FF6E7902553  call        exp (07FF6E79035A4h)
00007FF6E7902558  call        log2 (07FF6E79035AAh)
00007FF6E790255D  movaps      xmm6,xmm0
00007FF6E7902560  divsd       xmm6,mmword ptr [__real@3ff6666666666666 (07FF6E79045C8h)]
00007FF6E7902568  movaps      xmm0,xmm10
00007FF6E790256C  addsd       xmm0,mmword ptr [__real@4000e147ae147ae1 (07FF6E79045E8h)]
00007FF6E7902574  call        exp (07FF6E79035A4h)
00007FF6E7902579  call        log2 (07FF6E79035AAh)
00007FF6E790257E  divsd       xmm0,mmword ptr [__real@3ff8000000000000 (07FF6E79045D0h)]
00007FF6E7902586  addsd       xmm6,xmm0
00007FF6E790258A  addsd       xmm10,mmword ptr [__real@4008e147ae147ae1 (07FF6E79045F8h)]
00007FF6E7902593  movaps      xmm0,xmm10
00007FF6E7902597  call        exp (07FF6E79035A4h)
00007FF6E790259C  call        log2 (07FF6E79035AAh)
00007FF6E79025A1  divsd       xmm0,mmword ptr [__real@3ff999999999999a (07FF6E79045D8h)]
00007FF6E79025A9  addsd       xmm6,xmm0
	const auto dur = sw.elapsed(); // get the elapsed time since the stopwatch was reset
00007FF6E79025AD  mov         eax,dword ptr [rsp+40h]
00007FF6E79025B1  lea         rcx,[rsp+20h]
00007FF6E79025B6  call        std::chrono::steady_clock::now (07FF6E7901490h)
00007FF6E79025BB  mov         rcx,qword ptr [rax]
00007FF6E79025BE  sub         rcx,rbx
00007FF6E79025C1  mov         qword ptr [rsp+20h],rcx

	std::cout << "result = " << result << ", formula execution time measured using microbenchmarking::stopwatch: " << dur << std::endl;
00007FF6E79025C6  lea         rdx,[string "result = " (07FF6E7904430h)]
00007FF6E79025CD  mov         rcx,qword ptr [__imp_std::cout (07FF6E7904148h)]
00007FF6E79025D4  call        std::operator<<<std::char_traits<char> > (07FF6E7901000h)
00007FF6E79025D9  movaps      xmm1,xmm6
00007FF6E79025DC  mov         rcx,rax
00007FF6E79025DF  call        qword ptr [__imp_std::basic_ostream<char,std::char_traits<char> >::operator<< (07FF6E7904080h)]
00007FF6E79025E5  mov         rcx,rax
00007FF6E79025E8  lea         rdx,[string ", formula execution time measur@"... (07FF6E7904570h)]
00007FF6E79025EF  call        std::operator<<<std::char_traits<char> > (07FF6E7901000h)
00007FF6E79025F4  mov         rcx,rax
00007FF6E79025F7  lea         rdx,[dur]
00007FF6E79025FC  call        std::chrono::operator<<<char,std::char_traits<char>,__int64,std::ratio<1,1000000000> > (07FF6E7901570h)
00007FF6E7902601  lea         rdx,[std::endl<char,std::char_traits<char> > (07FF6E79011E0h)]
00007FF6E7902608  mov         rcx,rax
00007FF6E790260B  call        qword ptr [__imp_std::basic_ostream<char,std::char_traits<char> >::operator<< (07FF6E7904138h)]
00007FF6E7902611  nop

	//-----------------------------------------------------------------

	return 0;
00007FF6E7902612  xor         eax,eax
}
00007FF6E7902614  movaps      xmm6,xmmword ptr [rsp+60h]
00007FF6E7902619  movaps      xmm10,xmmword ptr [rsp+50h]
00007FF6E790261F  add         rsp,70h
00007FF6E7902623  pop         rbx
00007FF6E7902624  ret
--- No source file -------------------------------------------------------------


*/
