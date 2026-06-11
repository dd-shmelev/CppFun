#pragma once

#include <cassert>
#include <mutex>
#include <sstream>

template <class BaseHeap, size_t BlockSize>
class free_list_heap : public BaseHeap
{
	struct freeblock
	{
		void* next;
	};

	size_t blocks_allocated;
	freeblock* free_list;
	mutable std::mutex m; //sss::low::criticalsection m_CriticalSection;

public:

	free_list_heap() noexcept
		: blocks_allocated(0),
		free_list(nullptr)
	{
		static_assert(BlockSize >= sizeof(void*));
	}

	virtual ~free_list_heap() noexcept {}

	//virtual void destroy()
	//{
	//	std::lock_guard<decltype(m)> lck(m);
	//	if (BaseHeap::canBeDestroyed)
	//		BaseHeap::destroy();
	//	else
	//	{
	//		void* ptr = free_list;
	//		while (ptr != nullptr)
	//		{
	//			void* oldptr = ptr;
	//			ptr = (void*)((freeblock*)ptr)->next;
	//			BaseHeap::free(oldptr);
	//		}
	//	}
	//}

	virtual void* allocate()
	{
		// 	Object* p = new(heap.allocate()) Object;
		std::lock_guard<decltype(m)> lck(m);
		void* p = free_list;
		if (p)
		{
			free_list = (free_list_heap<BaseHeap, BlockSize>::freeblock*)free_list->next;
		}
		else
		{
			p = BaseHeap::allocate(BlockSize);
			++blocks_allocated; // for testing purposes only
		}
		return p;
	}

	virtual void free(void* p)
	{
		assert(p);
		std::lock_guard<decltype(m)> lck(m);
		((freeblock*)p)->next = free_list;
		free_list = (freeblock*)p;
	}

	virtual void allocateArray(void* pArr[], size_t N)
	{
		// 	Object* p = new(heap.allocate()) Object;
		std::lock_guard<decltype(m)> lck(m);
		for (size_t i = 0; i < N; ++i)
		{
			pArr[i] = free_list;
			if (pArr[i])
			{
				free_list = (free_list_heap<BaseHeap, BlockSize>::freeblock*)free_list->next;
			}
			else
			{
				pArr[i] = BaseHeap::allocate(BlockSize);
				++blocks_allocated; // for testing purposes only
			}
		}
	}

	virtual void freeArray(void* pArr[], size_t N)
	{
		std::lock_guard<decltype(m)> lck(m);
		for (size_t i = 0; i < N; ++i)
		{
			if (pArr[i])
			{
				((freeblock*)pArr[i])->next = free_list;
				free_list = (freeblock*)pArr[i];
			}
		}
	}

	virtual size_t freeMemory(size_t sz = 0)
	{
		size_t freed = 0;
		std::lock_guard<decltype(m)> lck(m);
		while (free_list != nullptr)
		{
			void* p = (void*)free_list;
			free_list = (free_list_heap<BaseHeap, BlockSize>::freeblock*)(free_list->next);
			BaseHeap::free(p);
			freed += BlockSize;
			blocks_allocated--;
			if (freed > sz)
				return freed;
		}
		return freed;
	}

	virtual std::string getInfo()
	{
		std::lock_guard<decltype(m)> lck(m);
		long nBlocks = 0;
		void* p = free_list;
		while (p)
		{
			p = (void*)((freeblock*)p)->next;
			nBlocks++;
		}
		//std::string s("free_list_heap ");
		//char buf[255];
		//s += " BaseHeap=";
		//s += BaseHeap::getInfo();
		//s += " BlockSize=";
		//s += itoa((int)BlockSize,buf,10);
		//s += " BlocksAllocated=";
		//s += itoa((int)blocks_allocated,buf,10);
		//s += " FreeBlocks=";
		//s += itoa((int)nBlocks,buf,10);
		std::ostringstream buf;
		buf << "free_list_heap"
			<< " BlockSize="
			<< BlockSize
			<< " BlocksAllocated="
			<< (unsigned int)blocks_allocated
			<< " FreeBlocks="
			<< nBlocks;
		return buf.str();
	}

	virtual size_t getBlockSize() const
	{
		return BlockSize;
	}

	virtual size_t getBlocksAllocated() const
	{
		std::lock_guard<decltype(m)> lck(m);
		return blocks_allocated;
	}

};


