// boost_demo.cpp

#include <iostream>
#include <thread>
#include <boost/chrono/process_cpu_clocks.hpp>
#include <boost/chrono/thread_clock.hpp>

#include "stopwatch.h"

// see https://stackoverflow.com/questions/22387586/measuring-execution-time-of-a-function-in-c





namespace {

	template <typename T> // T could only be int, double, bool, string or CValue*
	void* _createValue(const T& ) {
//		PRTL_AFFIRM(false, "incorrect value type in StaticInput");
		return nullptr; // this will cause a compile error if T is not one of the supported types
	}

	template <>
	void* _createValue<int>(const int& val) {
		return new int(val);
	}

	template <>
	void* _createValue<double>(const double& val) {
		return new double(val);
	}

	template <>
	void* _createValue<bool>(const bool& val) {
		return new bool(val);
	}

	template <>
	void* _createValue<std::string>(const std::string& val) {
		return new std::string(val);
	}

};


void f() {

	int iii = 1;
	auto p1 = _createValue(iii);

	double ddd = 1.5;
	auto p2 = _createValue(ddd);

}


void boost_chrono_demo(int argc)
{
	double result = 0.;

	const auto start = boost::chrono::process_cpu_clock::now(); // first call to now() to get the start time
	result = log2(exp(argc + 1.10)) / 1.4 + log2(exp(argc + 2.10)) / 1.5 + log2(exp(argc + 3.10) / 1.6);
	const auto end = boost::chrono::process_cpu_clock::now(); // second call to now() to get the end time

	std::cout << "result = " << result << std::endl;

	//-----------------------------------------------------------------

	result = 0.0;

	microbenchmarking::stopwatch<boost::chrono::process_cpu_clock> sw;
	sw.reset(); // reset the stopwatch to get a fresh start time
	result = log2(exp(argc + 1.11)) / 1.4 + log2(exp(argc + 2.11)) / 1.5 + log2(exp(argc + 3.11)) / 1.6;
	const auto dur = sw.elapsed(); // get the elapsed time since the stopwatch was reset

	std::cout << "result = " << result << std::endl;

	//-----------------------------------------------------------------

	std::cout
		<< "1st calc took " << (end - start).count() << std::endl
		<< "2nd calc took " << dur.count() << std::endl;

}


/*


void boost_demo(int argc)
{
00007FF6D4421000  mov         rax,rsp
00007FF6D4421003  mov         qword ptr [rax+10h],rbx
00007FF6D4421007  mov         qword ptr [rax+18h],rsi
00007FF6D442100B  mov         qword ptr [rax+20h],rdi
00007FF6D442100F  push        rbp
00007FF6D4421010  push        r12
00007FF6D4421012  push        r13
00007FF6D4421014  push        r14
00007FF6D4421016  push        r15
00007FF6D4421018  lea         rbp,[rax-5Fh]
00007FF6D442101C  sub         rsp,0E0h
00007FF6D4421023  movaps      xmmword ptr [rax-38h],xmm6
00007FF6D4421027  movaps      xmmword ptr [rax-48h],xmm7
00007FF6D442102B  mov         rax,qword ptr [__security_cookie (07FF6D4427000h)]
00007FF6D4421032  xor         rax,rsp
00007FF6D4421035  mov         qword ptr [rbp+0Fh],rax
00007FF6D4421039  mov         esi,ecx
	double result = 0.;

	const auto start = boost::chrono::process_cpu_clock::now(); // first call to now() to get the start time
00007FF6D442103B  call        qword ptr [__imp_GetCurrentProcess (07FF6D4424000h)]
00007FF6D4421041  lea         rcx,[rbp-29h]
00007FF6D4421045  mov         qword ptr [rsp+20h],rcx
00007FF6D442104A  lea         r9,[rbp-21h]
00007FF6D442104E  lea         r8,[rbp-9]
00007FF6D4421052  lea         rdx,[rbp-19h]
00007FF6D4421056  mov         rcx,rax
00007FF6D4421059  call        qword ptr [__imp_GetProcessTimes (07FF6D4424008h)]
00007FF6D442105F  xor         ebx,ebx
00007FF6D4421061  test        eax,eax
00007FF6D4421063  je          boost_demo+0A5h (07FF6D44210A5h)
00007FF6D4421065  call        qword ptr [__imp_clock (07FF6D4424310h)]
00007FF6D442106B  movsxd      rcx,eax
00007FF6D442106E  imul        rdi,rcx,0F4240h
00007FF6D4421075  mov         qword ptr [rbp-61h],rdi
00007FF6D4421079  mov         ecx,dword ptr [rbp-25h]
00007FF6D442107C  shl         rcx,20h
00007FF6D4421080  mov         eax,dword ptr [rbp-29h]
00007FF6D4421083  or          rcx,rax
00007FF6D4421086  imul        rdi,rcx,64h
00007FF6D442108A  mov         qword ptr [rbp-59h],rdi
00007FF6D442108E  mov         ecx,dword ptr [rbp-1Dh]
00007FF6D4421091  shl         rcx,20h
00007FF6D4421095  mov         eax,dword ptr [rbp-21h]
00007FF6D4421098  or          rcx,rax
00007FF6D442109B  imul        rdi,rcx,64h
00007FF6D442109F  mov         qword ptr [rbp-9],rdi
00007FF6D44210A3  jmp         boost_demo+0B1h (07FF6D44210B1h)
00007FF6D44210A5  mov         qword ptr [rbp-61h],rbx
00007FF6D44210A9  mov         qword ptr [rbp-59h],rbx
00007FF6D44210AD  mov         qword ptr [rbp-9],rbx
00007FF6D44210B1  xorps       xmm7,xmm7
	result = log2(exp(argc + 1.10)) / 1.4 + log2(exp(argc + 2.10)) / 1.5 + log2(exp(argc + 3.10) / 1.6);
00007FF6D44210B4  cvtsi2sd    xmm7,esi
00007FF6D44210B8  movaps      xmm0,xmm7
00007FF6D44210BB  addsd       xmm0,mmword ptr [__real@3ff199999999999a (07FF6D4424580h)]
00007FF6D44210C3  call        exp (07FF6D4423B23h)
00007FF6D44210C8  call        log2 (07FF6D4423B29h)
00007FF6D44210CD  movaps      xmm6,xmm0
00007FF6D44210D0  divsd       xmm6,mmword ptr [__real@3ff6666666666666 (07FF6D4424590h)]
00007FF6D44210D8  movaps      xmm0,xmm7
00007FF6D44210DB  addsd       xmm0,mmword ptr [__real@4000cccccccccccd (07FF6D44245A8h)]
00007FF6D44210E3  call        exp (07FF6D4423B23h)
00007FF6D44210E8  call        log2 (07FF6D4423B29h)
00007FF6D44210ED  divsd       xmm0,mmword ptr [__real@3ff8000000000000 (07FF6D4424598h)]
00007FF6D44210F5  addsd       xmm6,xmm0
00007FF6D44210F9  movaps      xmm0,xmm7
00007FF6D44210FC  addsd       xmm0,mmword ptr [__real@4008cccccccccccd (07FF6D44245B8h)]
00007FF6D4421104  call        exp (07FF6D4423B23h)
00007FF6D4421109  divsd       xmm0,mmword ptr [__real@3ff999999999999a (07FF6D44245A0h)]
00007FF6D4421111  call        log2 (07FF6D4423B29h)
00007FF6D4421116  addsd       xmm6,xmm0
	const auto end = boost::chrono::process_cpu_clock::now(); // second call to now() to get the end time
00007FF6D442111A  call        qword ptr [__imp_GetCurrentProcess (07FF6D4424000h)]
00007FF6D4421120  lea         rcx,[rbp-21h]
00007FF6D4421124  mov         qword ptr [rsp+20h],rcx
00007FF6D4421129  lea         r9,[rbp-29h]
00007FF6D442112D  lea         r8,[rbp-19h]
00007FF6D4421131  lea         rdx,[rbp-11h]
00007FF6D4421135  mov         rcx,rax
00007FF6D4421138  call        qword ptr [__imp_GetProcessTimes (07FF6D4424008h)]
00007FF6D442113E  test        eax,eax
00007FF6D4421140  je          boost_demo+17Eh (07FF6D442117Eh)
00007FF6D4421142  call        qword ptr [__imp_clock (07FF6D4424310h)]
00007FF6D4421148  movsxd      rcx,eax
00007FF6D442114B  imul        r13,rcx,0F4240h
00007FF6D4421152  mov         ecx,dword ptr [rbp-1Dh]
00007FF6D4421155  shl         rcx,20h
00007FF6D4421159  mov         eax,dword ptr [rbp-21h]
00007FF6D442115C  or          rcx,rax
00007FF6D442115F  imul        rax,rcx,64h
00007FF6D4421163  mov         qword ptr [rbp-11h],rax
00007FF6D4421167  mov         ecx,dword ptr [rbp-25h]
00007FF6D442116A  shl         rcx,20h
00007FF6D442116E  mov         eax,dword ptr [rbp-29h]
00007FF6D4421171  or          rcx,rax
00007FF6D4421174  imul        rax,rcx,64h
00007FF6D4421178  mov         qword ptr [rbp-19h],rax
00007FF6D442117C  jmp         boost_demo+189h (07FF6D4421189h)
00007FF6D442117E  mov         r13,rbx
00007FF6D4421181  mov         qword ptr [rbp-11h],rbx
00007FF6D4421185  mov         qword ptr [rbp-19h],rbx

	std::cout << "result = " << result << std::endl;
00007FF6D4421189  lea         rdx,[string "result = " (07FF6D4424440h)]
00007FF6D4421190  mov         rcx,qword ptr [__imp_std::cout (07FF6D4424150h)]
00007FF6D4421197  call        std::operator<<<std::char_traits<char> > (07FF6D4421470h)
00007FF6D442119C  movaps      xmm1,xmm6
00007FF6D442119F  mov         rcx,rax
00007FF6D44211A2  call        qword ptr [__imp_std::basic_ostream<char,std::char_traits<char> >::operator<< (07FF6D4424088h)]
00007FF6D44211A8  lea         rdx,[std::endl<char,std::char_traits<char> > (07FF6D4421650h)]
00007FF6D44211AF  mov         rcx,rax
00007FF6D44211B2  call        qword ptr [__imp_std::basic_ostream<char,std::char_traits<char> >::operator<< (07FF6D4424140h)]

	//-----------------------------------------------------------------

	result = 0.0;

	microbenchmarking::stopwatch<boost::chrono::process_cpu_clock> sw;
00007FF6D44211B8  lea         rax,[microbenchmarking::stopwatch<boost::chrono::process_cpu_clock>::`vftable' (07FF6D4424488h)]
00007FF6D44211BF  mov         qword ptr [rbp-51h],rax
00007FF6D44211C3  xor         eax,eax
00007FF6D44211C5  mov         dword ptr [rbp-31h],eax
00007FF6D44211C8  call        qword ptr [__imp_GetCurrentProcess (07FF6D4424000h)]
00007FF6D44211CE  lea         rcx,[rbp-21h]
00007FF6D44211D2  mov         qword ptr [rsp+20h],rcx
00007FF6D44211D7  lea         r9,[rbp-29h]
00007FF6D44211DB  lea         r8,[rbp-1]
00007FF6D44211DF  lea         rdx,[rbp+7]
00007FF6D44211E3  mov         rcx,rax
00007FF6D44211E6  call        qword ptr [__imp_GetProcessTimes (07FF6D4424008h)]
00007FF6D44211EC  test        eax,eax
00007FF6D44211EE  je          boost_demo+1F6h (07FF6D44211F6h)
00007FF6D44211F0  call        qword ptr [__imp_clock (07FF6D4424310h)]
00007FF6D44211F6  mov         dword ptr [rbp-31h],1
	sw.reset(); // reset the stopwatch to get a fresh start time
00007FF6D44211FD  call        qword ptr [__imp_GetCurrentProcess (07FF6D4424000h)]
00007FF6D4421203  lea         rcx,[rbp-21h]
00007FF6D4421207  mov         qword ptr [rsp+20h],rcx
00007FF6D442120C  lea         r9,[rbp-29h]
00007FF6D4421210  lea         r8,[rbp+7]
00007FF6D4421214  lea         rdx,[rbp-1]
00007FF6D4421218  mov         rcx,rax
00007FF6D442121B  call        qword ptr [__imp_GetProcessTimes (07FF6D4424008h)]
00007FF6D4421221  test        eax,eax
00007FF6D4421223  je          boost_demo+26Ah (07FF6D442126Ah)
00007FF6D4421225  call        qword ptr [__imp_clock (07FF6D4424310h)]
00007FF6D442122B  movsxd      rcx,eax
00007FF6D442122E  imul        r15,rcx,0F4240h
00007FF6D4421235  mov         qword ptr [rbp-79h],r15
00007FF6D4421239  mov         ecx,dword ptr [rbp-1Dh]
00007FF6D442123C  shl         rcx,20h
00007FF6D4421240  mov         eax,dword ptr [rbp-21h]
00007FF6D4421243  or          rcx,rax
00007FF6D4421246  imul        r12,rcx,64h
00007FF6D442124A  mov         qword ptr [rbp-71h],r12
00007FF6D442124E  mov         ecx,dword ptr [rbp-25h]
00007FF6D4421251  shl         rcx,20h
00007FF6D4421255  mov         eax,dword ptr [rbp-29h]
00007FF6D4421258  or          rcx,rax
00007FF6D442125B  imul        rdi,rcx,64h
00007FF6D442125F  mov         qword ptr [rbp-69h],rdi
00007FF6D4421263  movdqu      xmm1,xmmword ptr [rbp-79h]
00007FF6D4421268  jmp         boost_demo+286h (07FF6D4421286h)
00007FF6D442126A  xorps       xmm1,xmm1
00007FF6D442126D  mov         rdi,rbx
00007FF6D4421270  mov         qword ptr [rbp-69h],rbx
00007FF6D4421274  xorps       xmm0,xmm0
00007FF6D4421277  psrldq      xmm0,8
00007FF6D442127C  movq        r12,xmm0
00007FF6D4421281  movq        r15,xmm1
00007FF6D4421286  movups      xmmword ptr [rbp-49h],xmm1
00007FF6D442128A  movsd       xmm0,mmword ptr [rbp-69h]
00007FF6D442128F  movsd       mmword ptr [rbp-39h],xmm0
00007FF6D4421294  mov         dword ptr [rbp-31h],1
	result = log2(exp(argc + 1.11)) / 1.4 + log2(exp(argc + 2.11)) / 1.5 + log2(exp(argc + 3.11)) / 1.6;
00007FF6D442129B  movaps      xmm0,xmm7
00007FF6D442129E  addsd       xmm0,mmword ptr [__real@4000e147ae147ae1 (07FF6D44245B0h)]
00007FF6D44212A6  call        exp (07FF6D4423B23h)
00007FF6D44212AB  call        log2 (07FF6D4423B29h)
00007FF6D44212B0  movaps      xmm6,xmm0
00007FF6D44212B3  divsd       xmm6,mmword ptr [__real@3ff8000000000000 (07FF6D4424598h)]
00007FF6D44212BB  movaps      xmm0,xmm7
00007FF6D44212BE  addsd       xmm0,mmword ptr [__real@3ff1c28f5c28f5c3 (07FF6D4424588h)]
00007FF6D44212C6  call        exp (07FF6D4423B23h)
00007FF6D44212CB  call        log2 (07FF6D4423B29h)
00007FF6D44212D0  divsd       xmm0,mmword ptr [__real@3ff6666666666666 (07FF6D4424590h)]
00007FF6D44212D8  addsd       xmm6,xmm0
00007FF6D44212DC  addsd       xmm7,mmword ptr [__real@4008e147ae147ae1 (07FF6D44245C0h)]
00007FF6D44212E4  movaps      xmm0,xmm7
00007FF6D44212E7  call        exp (07FF6D4423B23h)
00007FF6D44212EC  call        log2 (07FF6D4423B29h)
00007FF6D44212F1  divsd       xmm0,mmword ptr [__real@3ff999999999999a (07FF6D44245A0h)]
00007FF6D44212F9  addsd       xmm6,xmm0
	const auto dur = sw.elapsed(); // get the elapsed time since the stopwatch was reset
00007FF6D44212FD  mov         eax,dword ptr [rbp-31h]
00007FF6D4421300  call        qword ptr [__imp_GetCurrentProcess (07FF6D4424000h)]
00007FF6D4421306  lea         rcx,[rbp-21h]
00007FF6D442130A  mov         qword ptr [rsp+20h],rcx
00007FF6D442130F  lea         r9,[rbp-29h]
00007FF6D4421313  lea         r8,[rbp+7]
00007FF6D4421317  lea         rdx,[rbp-1]
00007FF6D442131B  mov         rcx,rax
00007FF6D442131E  call        qword ptr [__imp_GetProcessTimes (07FF6D4424008h)]
00007FF6D4421324  test        eax,eax
00007FF6D4421326  je          boost_demo+35Ch (07FF6D442135Ch)
00007FF6D4421328  call        qword ptr [__imp_clock (07FF6D4424310h)]
00007FF6D442132E  movsxd      rcx,eax
00007FF6D4421331  imul        rsi,rcx,0F4240h
00007FF6D4421338  mov         ecx,dword ptr [rbp-1Dh]
00007FF6D442133B  shl         rcx,20h
00007FF6D442133F  mov         eax,dword ptr [rbp-21h]
00007FF6D4421342  or          rcx,rax
00007FF6D4421345  imul        r14,rcx,64h
00007FF6D4421349  mov         ecx,dword ptr [rbp-25h]
00007FF6D442134C  shl         rcx,20h
00007FF6D4421350  mov         eax,dword ptr [rbp-29h]
00007FF6D4421353  or          rcx,rax
00007FF6D4421356  imul        rbx,rcx,64h
00007FF6D442135A  jmp         boost_demo+371h (07FF6D4421371h)
00007FF6D442135C  xorps       xmm2,xmm2
00007FF6D442135F  xorps       xmm0,xmm0
00007FF6D4421362  psrldq      xmm0,8
00007FF6D4421367  movq        r14,xmm0
00007FF6D442136C  movq        rsi,xmm2

	std::cout << "result = " << result << std::endl;
00007FF6D4421371  lea         rdx,[string "result = " (07FF6D4424440h)]
00007FF6D4421378  mov         rcx,qword ptr [__imp_std::cout (07FF6D4424150h)]
00007FF6D442137F  call        std::operator<<<std::char_traits<char> > (07FF6D4421470h)
00007FF6D4421384  movaps      xmm1,xmm6
00007FF6D4421387  mov         rcx,rax
00007FF6D442138A  call        qword ptr [__imp_std::basic_ostream<char,std::char_traits<char> >::operator<< (07FF6D4424088h)]
00007FF6D4421390  lea         rdx,[std::endl<char,std::char_traits<char> > (07FF6D4421650h)]
00007FF6D4421397  mov         rcx,rax
00007FF6D442139A  call        qword ptr [__imp_std::basic_ostream<char,std::char_traits<char> >::operator<< (07FF6D4424140h)]

	//-----------------------------------------------------------------

	std::cout
00007FF6D44213A0  lea         rdx,[string "1st calc took " (07FF6D4424460h)]
00007FF6D44213A7  mov         rcx,qword ptr [__imp_std::cout (07FF6D4424150h)]
00007FF6D44213AE  call        std::operator<<<std::char_traits<char> > (07FF6D4421470h)
00007FF6D44213B3  sub         r13,qword ptr [rbp-61h]
00007FF6D44213B7  mov         qword ptr [rbp-79h],r13
00007FF6D44213BB  mov         rcx,qword ptr [rbp-11h]
00007FF6D44213BF  sub         rcx,qword ptr [rbp-59h]
00007FF6D44213C3  mov         qword ptr [rbp-71h],rcx
00007FF6D44213C7  mov         rcx,qword ptr [rbp-19h]
00007FF6D44213CB  sub         rcx,qword ptr [rbp-9]
00007FF6D44213CF  mov         qword ptr [rbp-69h],rcx
00007FF6D44213D3  lea         rdx,[rbp-79h]
00007FF6D44213D7  mov         rcx,rax
00007FF6D44213DA  call        boost::chrono::operator<<<char,std::char_traits<char>,__int64> (07FF6D4421690h)
00007FF6D44213DF  lea         rdx,[std::endl<char,std::char_traits<char> > (07FF6D4421650h)]
00007FF6D44213E6  mov         rcx,rax
00007FF6D44213E9  call        qword ptr [__imp_std::basic_ostream<char,std::char_traits<char> >::operator<< (07FF6D4424140h)]
00007FF6D44213EF  mov         rcx,rax
00007FF6D44213F2  lea         rdx,[string "2nd calc took " (07FF6D4424450h)]
00007FF6D44213F9  call        std::operator<<<std::char_traits<char> > (07FF6D4421470h)
	const auto dur = sw.elapsed(); // get the elapsed time since the stopwatch was reset
00007FF6D44213FE  sub         rsi,r15

	//-----------------------------------------------------------------

	std::cout
00007FF6D4421401  mov         qword ptr [rbp-79h],rsi
	const auto dur = sw.elapsed(); // get the elapsed time since the stopwatch was reset
00007FF6D4421405  sub         r14,r12

	//-----------------------------------------------------------------

	std::cout
00007FF6D4421408  mov         qword ptr [rbp-71h],r14
	const auto dur = sw.elapsed(); // get the elapsed time since the stopwatch was reset
00007FF6D442140C  sub         rbx,rdi

	//-----------------------------------------------------------------

	std::cout
00007FF6D442140F  mov         qword ptr [rbp-69h],rbx
00007FF6D4421413  lea         rdx,[rbp-79h]
00007FF6D4421417  mov         rcx,rax
00007FF6D442141A  call        boost::chrono::operator<<<char,std::char_traits<char>,__int64> (07FF6D4421690h)
00007FF6D442141F  lea         rdx,[std::endl<char,std::char_traits<char> > (07FF6D4421650h)]
00007FF6D4421426  mov         rcx,rax
00007FF6D4421429  call        qword ptr [__imp_std::basic_ostream<char,std::char_traits<char> >::operator<< (07FF6D4424140h)]
00007FF6D442142F  nop
		<< "1st calc took " << (end - start).count() << std::endl
		<< "2nd calc took " << dur.count() << std::endl;

}
00007FF6D4421430  mov         rcx,qword ptr [rbp+0Fh]
00007FF6D4421434  xor         rcx,rsp
00007FF6D4421437  call        __security_check_cookie (07FF6D4422BF0h)
00007FF6D442143C  lea         r11,[rsp+0E0h]
00007FF6D4421444  mov         rbx,qword ptr [r11+38h]
00007FF6D4421448  mov         rsi,qword ptr [r11+40h]
00007FF6D442144C  mov         rdi,qword ptr [r11+48h]
00007FF6D4421450  movaps      xmm6,xmmword ptr [r11-10h]
00007FF6D4421455  movaps      xmm7,xmmword ptr [r11-20h]
00007FF6D442145A  mov         rsp,r11
00007FF6D442145D  pop         r15
00007FF6D442145F  pop         r14
00007FF6D4421461  pop         r13
00007FF6D4421463  pop         r12
00007FF6D4421465  pop         rbp
00007FF6D4421466  ret
--- No source file -------------------------------------------------------------


*/