
#include <iostream>
#include <memory>

#ifndef __APPLE__
	#define AVX
	// ALIGNMENT should be a power of 2, typically 32 or 64 bytes for AVX
#define ALIGNMENT 256 // 2^10 = 1024, 2^8 = 256 (0x100), 2^6 = 64, 2^5 = 32
	#if ALIGNMENT>1
		#ifdef _MSC_VER
			#include <cstdlib> // For _aligned_malloc and _aligned_free
			#include <crtdbg.h> // For _aligned_malloc_debug
			//#define ALIGNED_MALLOC(SZ) _aligned_malloc(SZ, ALIGNMENT)
			#define ALIGNED_MALLOC(SZ) _aligned_malloc_dbg(SZ, ALIGNMENT, __FILE__, __LINE__)
/*
_aligned_malloc_dbg is a debug version of the _aligned_malloc function. 

void * _aligned_malloc_dbg(
	size_t size,
	size_t alignment,
	const char *filename, // Pointer to the name of the source file that requested the allocation operation or NULL.
	int linenumber // Line number in the source file where the allocation operation was requested or NULL.
);

When _DEBUG isn't defined, each call to _aligned_malloc_dbg is reduced to a call to _aligned_malloc.
Both _aligned_malloc and _aligned_malloc_dbg allocate a block of memory in the base heap,
but _aligned_malloc_dbg offers several debugging features:
1) buffers on either side of the user portion of the block to test for leaks,
2) and filename/linenumber information to determine the origin of allocation requests.

Tracking specific allocation types with a block type parameter isn't a supported debug 
feature for aligned allocations. Aligned allocations will appear as a _NORMAL_BLOCK block type.

see more info: https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/aligned-malloc-aligned-malloc_dbg?view=msvc-170
*/
			#define ALIGNED_FREE(P) _aligned_free(P)
			#define ALIGNED(P) std::assume_aligned<ALIGNMENT>(P)
//#include <cstdlib> // For std::aligned_alloc and std::free
//#define ALIGNED_MALLOC(SZ) std::aligned_alloc(ALIGNMENT, SZ)
//#define ALIGNED_FREE(P) std::free(P)
//#define ALIGNED(P) std::assume_aligned<ALIGNMENT>(P)
	#else
			#include <cstdlib> // For std::aligned_alloc and std::free
			#define ALIGNED_MALLOC(SZ) std::aligned_alloc(ALIGNMENT, SZ)
			#define ALIGNED_FREE(P) std::free(P)
			#define ALIGNED(P) std::assume_aligned<ALIGNMENT>(P)
		#endif
	#else
		#define ALIGNED_MALLOC(SZ) malloc(SZ)
		#define ALIGNED_FREE(P) free(P)	
		#define ALIGNED(P) (P)
	#endif
#else
	#define ALIGNED_MALLOC(SZ) malloc(SZ)
	#define ALIGNED_FREE(P) free(P)	
	#define ALIGNED(P) (P)
#endif

template<typename T>
T* raw_allocate_n_check(size_t size) {
	// Size must be an integral multiple of ALIGNMENT,
	auto rem = size % ALIGNMENT;
	// adjust the size if it is not 
	if (rem > 0) {
		size += (ALIGNMENT - rem);
	}
	void* raw_ptr = ALIGNED_MALLOC(size);
	if (!raw_ptr) {
		throw std::bad_alloc();
	}
	// check that raw_ptr is aligned to ALIGNMENT
	if (reinterpret_cast<uintptr_t>(raw_ptr) % ALIGNMENT != 0) {
		ALIGNED_FREE(raw_ptr);
		throw std::runtime_error("Memory allocation failed: pointer is not aligned.");
	}
	return static_cast<T*>(raw_ptr);
}

auto aligned_free = [](void* ptr) {
	ALIGNED_FREE(ptr);
};

int main()
{
    std::cout << "UniquePtrAlloc\n";

	// Create a unique_ptr with a custom deleter that allocates memory

	{
		const size_t sz = 12345; // sizeof(uint64_t)* (2000);

		std::unique_ptr<uint64_t, decltype(aligned_free)> ptr1(raw_allocate_n_check<uint64_t>(sz), aligned_free);
		std::unique_ptr<uint64_t, decltype(aligned_free)> ptr2(raw_allocate_n_check<uint64_t>(sz+1), aligned_free);
		std::unique_ptr<uint64_t, decltype(aligned_free)> ptr3(raw_allocate_n_check<uint64_t>(sz+2), aligned_free);
		std::unique_ptr<uint64_t, decltype(aligned_free)> ptr4(raw_allocate_n_check<uint64_t>(sz+3), aligned_free);
		std::unique_ptr<uint64_t, decltype(aligned_free)> ptr5(raw_allocate_n_check<uint64_t>(sz+4), aligned_free);

		auto aligned_ptr1 = ALIGNED(ptr1.get()); // inform the compiler that the pointer is aligned
		auto aligned_ptr2 = ALIGNED(ptr2.get());
		auto aligned_ptr3 = ALIGNED(ptr3.get());
		auto aligned_ptr4 = ALIGNED(ptr4.get());
		auto aligned_ptr5 = ALIGNED(ptr5.get());

		auto max_align_ = alignof(std::max_align_t);

		auto sizeof_ptr = sizeof (void*);

		std::cout << "Allocated memory at: 0x" << std::hex 
			<< static_cast<void*>(aligned_ptr1) 
			<< ", 0x" << static_cast<void*>(aligned_ptr2)
			<< ", 0x" << static_cast<void*>(aligned_ptr3)
			<< ", 0x" << static_cast<void*>(aligned_ptr4)
			<< ", 0x" << static_cast<void*>(aligned_ptr5)
			<< std::dec << ", max_align_ = " << max_align_
			<< ", sizeof(void*) = " << sizeof_ptr
			<< ", ALIGNMENT = " << ALIGNMENT << " (0x" << std::hex << ALIGNMENT << ")"
			<< "\n";


		// The custom deleter will be called automatically when ptr goes out of scope
	}

	return 0;
}


