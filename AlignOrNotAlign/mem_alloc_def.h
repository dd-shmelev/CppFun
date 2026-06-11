// mem_alloc_def.h

#pragma once
#include <memory>

// ALIGNMENT should be a power of 2, typically 32 or 64 bytes for AVX
#define ALIGNMENT 1 // 2^10 = 1024 = 0x400, 2^8 = 256 (0x100), 2^6 = 64 = 0x40, 2^5 = 32 = 0x20

#if !(__APPLE__ && __MACH__) && (ALIGNMENT > 1)
	#ifdef _MSC_VER
		#include <cstdlib> // For _aligned_malloc and _aligned_free
		#include <crtdbg.h> // For _aligned_malloc_debug
		#define ALIGNED_MALLOC(SZ) _aligned_malloc_dbg(SZ, ALIGNMENT, __FILE__, __LINE__) 
		// NOTE: When _DEBUG isn't defined, each call to _aligned_malloc_dbg is reduced to a call to _aligned_malloc.
		// See more info: https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/aligned-malloc-aligned-malloc_dbg?view=msvc-170
		#define ALIGNED_FREE(P) _aligned_free(P)
		#define ALIGNED(P) std::assume_aligned<ALIGNMENT>(P)
		#define CHECK_ALIGNED(P) \
			((P && ((reinterpret_cast<uint64_t>(P) & (ALIGNMENT-1)) != 0)) ? throw std::runtime_error("Pointer is not aligned to the required alignment.") : ALIGNED(P))

	#else
		// For GCC, Clang, and other compilers that support C++17 or later			
		#include <cstdlib> // For std::aligned_alloc and std::free
		#define ALIGNED_MALLOC(SZ) std::aligned_alloc(ALIGNMENT, SZ)
		#define ALIGNED_FREE(P) std::free(P)
		#define ALIGNED(P) std::assume_aligned<ALIGNMENT>(P)
		#define CHECK_ALIGNED(P) \
			((P && ((reinterpret_cast<uint64_t>(P) & (ALIGNMENT-1)) != 0)) ? throw std::runtime_error("Pointer is not aligned to the required alignment.") : ALIGNED(P))

	#endif

#else
	#define ALIGNED_MALLOC(SZ) malloc(SZ)
	#define ALIGNED_FREE(P) free(P)	
	#define ALIGNED(P) (P)
	#define CHECK_ALIGNED(P) ALIGNED(P) 

#endif


template<typename T>
T* aligned_alloc_n_check(size_t size) {
	// Size must be an integral multiple of ALIGNMENT,
	auto rem = size % ALIGNMENT;
	// adjust the size if it is not 
	if (rem > 0) {
		size += (ALIGNMENT - rem);
	}
	void* raw_ptr = ALIGNED_MALLOC(size * sizeof(T));
	if (!raw_ptr) {
		throw std::bad_alloc();
	}
	// check that raw_ptr is aligned to ALIGNMENT
	CHECK_ALIGNED(raw_ptr);
	return static_cast<T*>(raw_ptr);
}

namespace {

	auto aligned_free = [](void* ptr) {
		ALIGNED_FREE(ptr);
		};

}

// Usage example:
// std::unique_ptr<double[], decltype(aligned_free)> ptr1(aligned_alloc_n_check<double>(sz), aligned_free);

