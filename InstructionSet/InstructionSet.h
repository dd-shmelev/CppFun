#pragma once

#include <vector>  
#include <bitset>  
#include <array>  
#include <string>  
#ifdef _WIN32
#include <intrin.h>
#else
#include <string.h>
#include <cpuid.h>
#endif

// see https://github.com/cpredef/predef for preprocessor definitions for different platforms

// _WIN32	Defined for both 32-bit and 64-bit environments 1
// _WIN64	Defined for 64-bit environments 1

// __linux__	Defined for GNU Linux 1

// __APPLE__ && __MACH__	Defined for Apple platforms, including macOS and iOS 1


#if defined(_WIN32)
#elif defined(__linux__)
#elif defined(__APPLE__)
#else
#error "Unsupported platform. Currently only _WIN32, __linux__, or __APPLE__ are supported."
#endif

class InstructionSet
{
	// forward declarations  
	class InstructionSet_Internal;

public:
	// getters  
	static std::string Vendor(void) { return CPU_Rep.vendor_; }
	static std::string Brand(void) { return CPU_Rep.brand_; }

	static bool SSE3(void) { return CPU_Rep.SSE3; }
	static bool PCLMULQDQ(void) { return CPU_Rep.PCLMULQDQ; }
	static bool MONITOR(void) { return CPU_Rep.MONITOR; }
	static bool SSSE3(void) { return CPU_Rep.SSSE3; }
	static bool FMA(void) { return CPU_Rep.FMA; }
	static bool CMPXCHG16B(void) { return CPU_Rep.CMPXCHG16B; }
	static bool SSE41(void) { return CPU_Rep.SSE41; }
	static bool SSE42(void) { return CPU_Rep.SSE42; }
	static bool MOVBE(void) { return CPU_Rep.MOVBE; }
	static bool POPCNT(void) { return CPU_Rep.POPCNT; }
	static bool AES(void) { return CPU_Rep.AES; }
	static bool XSAVE(void) { return CPU_Rep.XSAVE; }
	static bool OSXSAVE(void) { return CPU_Rep.OSXSAVE; }
	static bool AVX(void) { return CPU_Rep.AVX; }
	static bool F16C(void) { return CPU_Rep.F16C; }
	static bool RDRAND(void) { return CPU_Rep.RDRAND; }

	static bool MSR(void) { return CPU_Rep.MSR; }
	static bool CX8(void) { return CPU_Rep.CX8; }
	static bool SEP(void) { return CPU_Rep.SEP; }
	static bool CMOV(void) { return CPU_Rep.CMOV; }
	static bool CLFSH(void) { return CPU_Rep.CLFSH; }
	static bool MMX(void) { return CPU_Rep.MMX; }
	static bool FXSR(void) { return CPU_Rep.FXSR; }
	static bool SSE(void) { return CPU_Rep.SSE; }
	static bool SSE2(void) { return CPU_Rep.SSE2; }

	static bool FSGSBASE(void) { return CPU_Rep.FSGSBASE; }
	static bool BMI1(void) { return CPU_Rep.BMI1; }
	static bool HLE(void) { return CPU_Rep.HLE; }
	static bool AVX2(void) { return CPU_Rep.AVX2; }
	static bool BMI2(void) { return CPU_Rep.BMI2; }
	static bool ERMS(void) { return CPU_Rep.ERMS; }
	static bool INVPCID(void) { return CPU_Rep.INVPCID; }
	static bool RTM(void) { return CPU_Rep.RTM; }
	static bool AVX512F(void) { return CPU_Rep.AVX512F; }
	static bool RDSEED(void) { return CPU_Rep.RDSEED; }
	static bool ADX(void) { return CPU_Rep.ADX; }
	static bool AVX512PF(void) { return CPU_Rep.AVX512PF; }
	static bool AVX512ER(void) { return CPU_Rep.AVX512ER; }
	static bool AVX512CD(void) { return CPU_Rep.AVX512CD; }
	static bool SHA(void) { return CPU_Rep.SHA; }

	static bool PREFETCHWT1(void) { return CPU_Rep.PREFETCHWT1; }

	static bool LAHF(void) { return CPU_Rep.LAHF; }
	static bool LZCNT(void) { return CPU_Rep.LZCNT; }
	static bool ABM(void) { return CPU_Rep.ABM; }
	static bool SSE4a(void) { return CPU_Rep.SSE4a; }
	static bool XOP(void) { return CPU_Rep.XOP; }
	static bool TBM(void) { return CPU_Rep.TBM; }

	static bool SYSCALL(void) { return CPU_Rep.SYSCALL; }
	static bool MMXEXT(void) { return CPU_Rep.MMXEXT; }
	static bool RDTSCP(void) { return CPU_Rep.RDTSCP; }
	static bool _3DNOWEXT(void) { return CPU_Rep._3DNOWEXT; }
	static bool _3DNOW(void) { return CPU_Rep._3DNOW; }

private:
	static const InstructionSet_Internal CPU_Rep;

	class InstructionSet_Internal
	{
	public:
		InstructionSet_Internal()
			: nIds_{ 0 },
			nExIds_{ 0 },
			isIntel_{ false },
			isAMD_{ false },
			f_1_ECX_{ 0 },
			f_1_EDX_{ 0 },
			f_7_EBX_{ 0 },
			f_7_ECX_{ 0 },
			f_81_ECX_{ 0 },
			f_81_EDX_{ 0 },
			data_{},
			extdata_{}
		{
			//int cpuInfo[4] = {-1};  
			std::array<int, 4> cpui;

			// Calling __cpuid with 0x0 as the function_id argument  
			// gets the number of the highest valid function ID.  
#ifdef _WIN32
			__cpuid(cpui.data(), 0);
			nIds_ = cpui[0];
#else
			nIds_ = __get_cpuid_max(0, nullptr);
#endif

			for (int i = 0; i <= nIds_; ++i)
			{
#ifdef _WIN32
				__cpuidex(cpui.data(), i, 0);
#else
				uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0;
				__get_cpuid(i, &eax, &ebx, &ecx, &edx);
				cpui = { (int)eax, (int)ebx, (int)ecx, (int)edx };
#endif
				data_.push_back(cpui);
			}

			// Capture vendor string  
			char vendor[32];
			memset(vendor, 0, sizeof(vendor));
			*reinterpret_cast<int*>(vendor) = data_[0][1];
			*reinterpret_cast<int*>(vendor + 4) = data_[0][3];
			*reinterpret_cast<int*>(vendor + 8) = data_[0][2];
			vendor_ = vendor;
			if (vendor_ == "GenuineIntel")
			{
				isIntel_ = true;
			}
			else if (vendor_ == "AuthenticAMD")
			{
				isAMD_ = true;
			}

			// load bitset with flags for function 0x00000001  
			if (nIds_ >= 1)
			{
				f_1_ECX_ = data_[1][2];
				f_1_EDX_ = data_[1][3];
			}

			// load bitset with flags for function 0x00000007  
			if (nIds_ >= 7)
			{
				f_7_EBX_ = data_[7][1];
				f_7_ECX_ = data_[7][2];
			}

			// Calling __cpuid with 0x80000000 as the function_id argument  
			// gets the number of the highest valid extended ID.  
#ifdef _WIN32
			__cpuid(cpui.data(), 0x80000000);
			nExIds_ = cpui[0];
#else
			nExIds_ = __get_cpuid_max(0x80000000, nullptr);
#endif

			char brand[0x41];
			memset(brand, 0, sizeof(brand));

			for (int i = 0x80000000; i <= nExIds_; ++i)
			{
#ifdef _WIN32
				__cpuidex(cpui.data(), i, 0);
#else
				uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0;
				__get_cpuid(i, &eax, &ebx, &ecx, &edx);
				cpui = { (int)eax, (int)ebx, (int)ecx, (int)edx };
#endif
				extdata_.push_back(cpui);
			}

			// load bitset with flags for function 0x80000001  
			if (nExIds_ >= (int)0x80000001)
			{
				f_81_ECX_ = extdata_[1][2];
				f_81_EDX_ = extdata_[1][3];
			}

			// Interpret CPU brand string if reported  
			if (nExIds_ >= (int)0x80000004)
			{
				memcpy(brand, extdata_[2].data(), sizeof(cpui));
				memcpy(brand + 16, extdata_[3].data(), sizeof(cpui));
				memcpy(brand + 32, extdata_[4].data(), sizeof(cpui));
				brand_ = brand;
			}

			// set all flags
			setFlags();
		}

		int nIds_;
		int nExIds_;
		std::string vendor_;
		std::string brand_;
		bool isIntel_;
		bool isAMD_;
	private:
		std::bitset<32> f_1_ECX_;
		std::bitset<32> f_1_EDX_;
		std::bitset<32> f_7_EBX_;
		std::bitset<32> f_7_ECX_;
		std::bitset<32> f_81_ECX_;
		std::bitset<32> f_81_EDX_;
		std::vector<std::array<int, 4>> data_;
		std::vector<std::array<int, 4>> extdata_;

	public:
		bool SSE3 = false;
		bool PCLMULQDQ = false;
		bool MONITOR = false;
		bool SSSE3 = false;
		bool FMA = false;
		bool CMPXCHG16B = false;
		bool SSE41 = false;
		bool SSE42 = false;
		bool MOVBE = false;
		bool POPCNT = false;
		bool AES = false;
		bool XSAVE = false;
		bool OSXSAVE = false;
		bool AVX = false;
		bool F16C = false;
		bool RDRAND = false;

		bool MSR = false;
		bool CX8 = false;
		bool SEP = false;
		bool CMOV = false;
		bool CLFSH = false;
		bool MMX = false;
		bool FXSR = false;
		bool SSE = false;
		bool SSE2 = false;

		bool FSGSBASE = false;
		bool BMI1 = false;
		bool HLE = false;
		bool AVX2 = false;
		bool BMI2 = false;
		bool ERMS = false;
		bool INVPCID = false;
		bool RTM = false;
		bool AVX512F = false;
		bool RDSEED = false;
		bool ADX = false;
		bool AVX512PF = false;
		bool AVX512ER = false;
		bool AVX512CD = false;
		bool SHA = false;

		bool PREFETCHWT1 = false;

		bool LAHF = false;
		bool LZCNT = false;
		bool ABM = false;
		bool SSE4a = false;
		bool XOP = false;
		bool TBM = false;

		bool SYSCALL = false;
		bool MMXEXT = false;
		bool RDTSCP = false;
		bool _3DNOWEXT = false;
		bool _3DNOW = false;

		private:
#ifdef __linux__
			// for now only used on Linux
			void cpuid(int32_t out[4], int32_t eax, int32_t ecx) {
#ifdef WIN32
				__cpuidex(out, eax, ecx);
#else
				__cpuid_count(eax, ecx, out[0], out[1], out[2], out[3]);
#endif // WIN32

			}
#endif // __linux__
			void setFlagsFull()
			{
				SSE3 = f_1_ECX_[0];
				PCLMULQDQ = f_1_ECX_[1];
				MONITOR = f_1_ECX_[3];
				SSSE3 = f_1_ECX_[9];
				FMA = f_1_ECX_[12];
				CMPXCHG16B = f_1_ECX_[13];
				SSE41 = f_1_ECX_[19];
				SSE42 = f_1_ECX_[20];
				MOVBE = f_1_ECX_[22];
				POPCNT = f_1_ECX_[23];
				AES = f_1_ECX_[25];
				XSAVE = f_1_ECX_[26];
				OSXSAVE = f_1_ECX_[27];
				AVX = f_1_ECX_[28];
				F16C = f_1_ECX_[29];
				RDRAND = f_1_ECX_[30];

				MSR = f_1_EDX_[5];
				CX8 = f_1_EDX_[8];
				SEP = f_1_EDX_[11];
				CMOV = f_1_EDX_[15];
				CLFSH = f_1_EDX_[19];
				MMX = f_1_EDX_[23];
				FXSR = f_1_EDX_[24];
				SSE = f_1_EDX_[25];
				SSE2 = f_1_EDX_[26];

				FSGSBASE = f_7_EBX_[0];
				BMI1 = f_7_EBX_[3];
				HLE = isIntel_ && f_7_EBX_[4];
				AVX2 = f_7_EBX_[5];
				BMI2 = f_7_EBX_[8];
				ERMS = f_7_EBX_[9];
				INVPCID = f_7_EBX_[10];
				RTM = isIntel_ && f_7_EBX_[11];
				AVX512F = f_7_EBX_[16];
				RDSEED = f_7_EBX_[18];
				ADX = f_7_EBX_[19];
				AVX512PF = f_7_EBX_[26];
				AVX512ER = f_7_EBX_[27];
				AVX512CD = f_7_EBX_[28];
				SHA = f_7_EBX_[29];

				PREFETCHWT1 = f_7_ECX_[0];

				LAHF = f_81_ECX_[0];
				LZCNT = isIntel_ && f_81_ECX_[5];
				ABM = isAMD_ && f_81_ECX_[5];
				SSE4a = isAMD_ && f_81_ECX_[6];
				XOP = isAMD_ && f_81_ECX_[11];
				TBM = isAMD_ && f_81_ECX_[21];

				SYSCALL = isIntel_ && f_81_EDX_[11];
				MMXEXT = isAMD_ && f_81_EDX_[22];
				RDTSCP = isIntel_ && f_81_EDX_[27];
				_3DNOWEXT = isAMD_ && f_81_EDX_[30];
				_3DNOW = isAMD_ && f_81_EDX_[31];
			}
			void setFlags()
			{
				setFlagsFull();
#ifdef __linux__
				// some flags are set incorrectly on Linux so re-read them again
				int32_t info[4];
				cpuid(info, 0, 0);
				int nIds = info[0];

				cpuid(info, 0x80000000, 0);
				uint32_t nExIds = info[0];

				//  Detect Features
				if (nIds >= 0x00000001) {
					cpuid(info, 0x00000001, 0);
					MMX = (info[3] & ((int)1 << 23)) != 0;
					SSE = (info[3] & ((int)1 << 25)) != 0;
					SSE2 = (info[3] & ((int)1 << 26)) != 0;
					SSE3 = (info[2] & ((int)1 << 0)) != 0;

					SSSE3 = (info[2] & ((int)1 << 9)) != 0;
					SSE41 = (info[2] & ((int)1 << 19)) != 0;
					SSE42 = (info[2] & ((int)1 << 20)) != 0;
					AES = (info[2] & ((int)1 << 25)) != 0;

					AVX = (info[2] & ((int)1 << 28)) != 0;
				}
				if (nIds >= 0x00000007) {
					cpuid(info, 0x00000007, 0);
					AVX2 = (info[1] & ((int)1 << 5)) != 0;

					BMI1 = (info[1] & ((int)1 << 3)) != 0;
					BMI2 = (info[1] & ((int)1 << 8)) != 0;
					ADX = (info[1] & ((int)1 << 19)) != 0;
					SHA = (info[1] & ((int)1 << 29)) != 0;
					RDSEED = (info[1] & ((int)1 << 18)) != 0;
					PREFETCHWT1 = (info[2] & ((int)1 << 0)) != 0;

					AVX512F = (info[1] & ((int)1 << 16)) != 0;
					AVX512CD = (info[1] & ((int)1 << 28)) != 0;
					AVX512PF = (info[1] & ((int)1 << 26)) != 0;
					AVX512ER = (info[1] & ((int)1 << 27)) != 0;

					cpuid(info, 0x00000007, 1);
				}
				if (nExIds >= 0x80000001) {
					cpuid(info, 0x80000001, 0);
					ABM = isAMD_ && (info[2] & ((int)1 << 5)) != 0;
					SSE4a = isAMD_ && (info[2] & ((int)1 << 6)) != 0;
					XOP = isAMD_ && (info[2] & ((int)1 << 11)) != 0;
				}
#endif

			}
	};
};


