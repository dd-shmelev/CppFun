#pragma once

#define NOMINMAX
#include <windows.h>
#include <stdexcept>
#include <cassert>

class private_heap
{
	HANDLE h;

public:
	private_heap() : h(nullptr) {
		if ((h = ::HeapCreate(options(), 0x8000/*INIT_SIZE*/, 0/*MAX_SIZE*/)) == nullptr)
		{
			throw std::runtime_error("FAILED_TO_CREATE_HEAP");
		}
	}

	virtual ~private_heap() {
		if (h)
			::HeapDestroy(h);
	}

	virtual int options() const { return HEAP_NO_SERIALIZE; };

	virtual void* allocate(size_t sz)
	{
		assert(h);
		void* ptr = ::HeapAlloc(h, options(), sz);
		if (ptr == nullptr)
			throw std::runtime_error("CANNOT_ALLOCATE_BLOCK");
		return ptr;
	}

	virtual void free(void* ptr)
	{
		assert(h);
		if (ptr == nullptr)
			throw std::runtime_error("ATTEMPT_TO_FREE_NULL");
		// If the specified memory block is invalid, the HeapFree returns zero. 
		// On a system set up for debugging, the HeapFree function then displays 
		// debugging messages, and stops at a hard-coded breakpoint so that you 
		// can examine the system to determine the source of the invalidity.
		else if (!::HeapFree(h, options(), ptr))
			throw std::runtime_error("CANNOT_FREE_BLOCK");
	}

	virtual SIZE_T size(const void* ptr) const
	{
		assert(h);
		assert(ptr);
		SIZE_T sz = ::HeapSize(h, options(), ptr);
		if (sz == (SIZE_T)-1)
			throw std::runtime_error("CANNOT_GET_BLOCK_SIZE");
		return sz;
	}

	// Compacts the heap by coalescing adjacent free blocks of memory and 
	// decommitting large free blocks of memory.
	// The return value is the size, in bytes, of the largest committed 
	// free block in the heap.
	virtual size_t coalesce()
	{
		size_t sz = ::HeapCompact(h, options()); // largest committed free block 
		if (sz == 0)
		{
			int err = ::GetLastError();
			if (err == 0)
				return 0;
			throw std::runtime_error("FAILED_TO_COALESCE_HEAP");
		}
		return sz;
	}

};

