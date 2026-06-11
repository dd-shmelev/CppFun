// FreeListHeap.cpp
//

#include <iostream>
//#include <limits>
#include <list>
#include <vector>
#include <map>
#include <set>
#include <deque>
#include <array>

#include "private_heap.h"
#include "free_list_heap.h"


std::map<size_t, std::shared_ptr<private_heap>> free_list_heaps;


struct S {
    S() : x(0), y(0) {}
    int x;
    int y;
};


free_list_heap<private_heap, sizeof(S)> heapS;

free_list_heap<private_heap, sizeof(__int64)> heapInt64;


// https://en.wikipedia.org/wiki/Memory_management#Fixed-size_blocks_allocation
// 
// https://stackoverflow.com/questions/21081796/why-not-to-inherit-from-stdallocator#:~:text=If%20myallocator%20inherits%20std%3A%3A,type%20when%20it%20is%20overridden.
//
// https://www.codeproject.com/Articles/1089905/A-Custom-STL-std-allocator-Replacement-Improves-Pe
//
// https://en.cppreference.com/w/cpp/memory/allocator



template <typename T>
struct allocr {
    using value_type = T;

    allocr() = default;
    template <class U>
    allocr(const allocr<U>&) {}

    T* allocate(std::size_t n) {
        assert(n == 1);
        if (auto ptr = heapInt64.allocate()) {
            return static_cast<value_type*>(ptr);
        }
        throw std::bad_alloc();
    }

    void deallocate(T* ptr, std::size_t n) {
        assert(n == 1);
        heapInt64.free(ptr);
    }
};

template <typename T, typename U>
inline bool operator == (const allocr<T>&, const allocr<U>&) {
    return true;
}

template <typename T, typename U>
inline bool operator != (const allocr<T>& a, const allocr<U>& b) {
    return !(a == b);
}


int main()
{
    std::cout << "FreeListHeap\n";


    //std::list<int, std::allocator<
    std::allocator<int> al;
    //int* p = al.allocate(10);
    
    {
        std::list<__int64, allocr<__int64> > lst;
        lst.push_back(1);
        lst.push_back(2);
        lst.push_back(3);

        lst.insert(lst.begin(), 120);
        lst.resize(10);
    }

    //{
    //    std::vector<int, allocr<int>> vvv;
    //    vvv.insert(vvv.begin(), 10, 123);
    //}

    {
        //std::set<__int64, std::less<__int64>, allocr<__int64>> sss;
        //sss.insert(123L);
        //sss.insert(124L);
        //sss.insert(125000L); // Errors here!
        //std::set<__int64, std::less<__int64>, allocr<__int64>> sss2;
        //sss2.insert(sss.begin(), sss.end());
    }

    //{
    //    std::deque<int, allocr<int>> qqq;
    //    qqq.insert(qqq.begin(), 123);
    //    qqq.insert(qqq.begin(), 124);
    //    qqq.insert(qqq.begin(), 125);
    //    std::set<int, std::less<int>, allocr<int>> qqq2;
    //    qqq2.insert(qqq.begin(), qqq.end());
    //}

    {
        std::array<int, 10> arr;
        arr[0] = 123;
        arr[1] = 124;
        auto arr2 = std::to_array<int>({ 1, 2, 3 });
        auto szz = arr2.size();
    }

    {
        typedef std::array<std::array<__int8, 10>, 10> matrix_t;

        matrix_t m;
        for (auto& row : m)
            row.fill(100);
            //for (auto& elem : row)
            //    elem = rand();

        free_list_heap<private_heap, sizeof(matrix_t)> matrix_heap;
        auto p = new(matrix_heap.allocate()) matrix_t();
        *p = m; // copy from m

#ifdef _DEBUG
        for (size_t i = 0; i < m.size(); ++i)
            for (size_t j = 0; j < m[i].size(); ++j)
                assert(m[i][j] == (*p)[i][j]);
#endif
        
        p->~matrix_t();
        matrix_heap.free(p);
        
        auto p2 = new(matrix_heap.allocate()) matrix_t();

        assert(p2 == p); // should be the same block of memory

        p2->~matrix_t();
        matrix_heap.free(p2);

    }

    {
        private_heap heap;
        char* p = (char*)heap.allocate(100);
        heap.free(p);
    }

    {
        free_list_heap<private_heap, 100> heap;
        char* p = (char*)heap.allocate();
        heap.free(p);

    }
}

