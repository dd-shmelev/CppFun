// JaggedArrayInfo.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>

#include "Jag.h"


using namespace prtl;

//int const* p1;
//const int* const p2 = nullptr;
//
//
//void f(std::vector<double>& v)
//{
//    std::cout << v.size();
//}

int main()
{
    {
        Jag j(2,2);
        Jag::element_indices_t elem;
        j.first(elem);
        std::cout << elem[0] << "," << elem[1] << "\n";
        while(j.next(elem))
            std::cout << elem[0] << "," << elem[1] << "\n";
        elem = { 1,0 };
        //auto ret = j.next(elem); // out of bounds
        j.print();

        auto pos = j.pos({ 0,100 });

        auto sz1 = j.getDimSize();
        auto sz2_1 = j.getDimSize({ 1 });
        auto sz2_2 = j.getDimSize({ 2 });
        auto sz3_1 = j.getDimSize({ 1, 1 }); // 0, incorrect dim specified by a caller
    }

    {
        Jag j;
        //j = Jag(1,&j); // Assertion failed: j._check(this), file Jag.h, line 54
        //j << &j; // Assertion failed: p != this && p->_check(this), file Jag.h, line 73

        //j = Jag(4.1, 3, 1, 1, 1); // Size should be integral
        j = Jag(4, 3, 1, 1, 1);

        std::cout << std::boolalpha
            << "Is j.arity() noexcept? " << noexcept(j.arity()) << '\n'
            << "Is j.getDimSize() noexcept? " << noexcept(j.getDimSize()) << '\n'
            ;
        
        {
            Jag jj;
            //jj << &j; // cannot add pointer to Jag not allocated dynamically - error on destructing jj
            //j << &jj; // Assertion failed: p != this && p->_check(this), file Jag.h, line 73
            //jj << 0.5; // Jag.h(64, 19) : error C2338 : Size should be integral
        }

        auto s = j.generate();

        Jag j2;
        j2 = std::move(j);
        auto sz0 = j2.getDimSize({ 1,1 });
        auto sz01 = j2.getDimSize();
        auto sz11 = j2.getDimSize({ 1 });

        auto sz2 = j2.getDimSize({ 2,2 });
        //auto sz3 = j2.getDimSize({}, 1); // retruns 0
        //auto sz31 = j2.getDimSize({ 2,2 }, 2); // retruns 0
        //auto sz4 = j2.getDimSize({ 100,2 }, 1); // retruns 0

        //auto sz7 = j2.getDimSize({}, 1); // assert(offs < indices.size());


        j << 3u << 2ul << 1u;
    }

    {
        Jag j0(10,1,4);
        Jag j(Jag(10, 5, 3), std::move(j0), Jag(1,1,2));
        //j << 3 << 2 << (char)1;
        auto total = j.totalNumberOfElements();
        j.print();
    }

    {
        std::vector<std::vector<int>> v = { {1,2,3}, {1,2,4}, {3,4,4} };

        std::vector<std::string> vect;
        auto found = std::find(vect.begin(), vect.end(), "_A");
        if (found != vect.end())
        {

        }

        // Create 1d array
        // {
        //    "Name": "AV_ACCT_BUCKET_COUNT",
        //        "Dimensions" : ["accounts"] ,
        //        "Sizes" : 5
        //}
        Jag ja1d(5);
        ja1d.print();


        // Create 2d jagged array
        Jag ja2d;
        ja2d << 3 << 2 << 1;
        //ja2d << new Jag(1) << new Jag(10);
        ja2d.print();

        std::vector<Jag::index_t> curElem;
        ja2d.first(curElem);
        auto pos1 = ja2d.pos(curElem);

        while ((size_t)pos1 < ja2d.totalNumberOfElements()) {
            ja2d.next(curElem);
            pos1 = ja2d.pos(curElem);
        }

        curElem.clear();
        curElem.push_back(2);
        curElem.push_back(2); // elem[2,2] -> next is [3,1]
        ja2d.next(curElem);
        assert(curElem[0] == 3);
        assert(curElem[1] == 1);

        curElem.clear();
        curElem.push_back(2);
        curElem.push_back(3); // elem[2,3] -> next is [3,1]
        ja2d.next(curElem);
        assert(curElem[0] == 3);
        assert(curElem[1] == 1);

        // if we want to set to curElement or next if curElement does not exist then we can get the one before curElement
        curElem.clear();
        curElem.push_back(3);
        curElem.push_back(1 - 1); // elem[3,0] -> next is [3,1]
        ja2d.next(curElem);
        assert(curElem[0] == 3);
        assert(curElem[1] == 1);


        curElem.clear();
        curElem.push_back(3);
        curElem.push_back(2); // elem[3,2] -> next is false
        auto flag = ja2d.next(curElem); // returns false and sets curElem to {1,1}
        assert(!flag);
        assert(curElem[0] == 1);
        assert(curElem[1] == 1);


        {
            // Create 3d jagged array
            Jag ja3d;
            Jag j2d;
            j2d << 1 << 3 << 10;
            auto s = j2d.generate();
            std::cout << s;
            ja3d << 100 << std::move(j2d);
            //ja3d.first(curElem); // error
        }

        // Create 3d jagged array
        Jag ja3d;
        Jag j2d;
        j2d << 1 << 3 << 10;
        auto s = j2d.generate();
        std::cout << s;
        ja3d << Jag(2,2,5) << std::move(j2d);
        ja3d.first(curElem); // error

        ja3d.next(curElem);
        curElem.clear();
        curElem.push_back(2);
        curElem.push_back(2);
        curElem.push_back(3);  // elem[2,2,3] -> next is [2,3,1]
        ja3d.next(curElem);
        assert(curElem[0] == 2);
        assert(curElem[1] == 3);
        assert(curElem[2] == 1);
        curElem = {2,3,10}; // elem[2,2,3] -> next is false
        flag = ja3d.next(curElem);
        assert(!flag);
        assert(curElem[0] == 1);
        assert(curElem[1] == 1);
        assert(curElem[2] == 1);

        ja3d.print();
        auto s3 = ja3d.generate();
        std::cout << s3;

        // 1 : 100
        // 2 : { 1, 3, 10 }
        // 1,1,1 = 1
        // 1,1,1 = 100
        // 
        // 1
        auto p1 = ja3d.pos({ 1,1,1 }); // 1
        //auto p10 = ja3d.pos({ 1,1 }); // error: too few indices

        auto p2 = ja3d.pos({ 2,2,3 }); // 13

        //auto p3 = ja3d.pos({ 1,100,1 }); // 100
        //auto p31 = ja3d.pos({ 1,100,2 }); // 100
        //auto p30 = ja3d.pos({ 1,100 }); // 100

        auto p4 = ja3d.pos({ 2,1,1 }); // 10
        auto p5 = ja3d.pos({ 2,2,1 }); // 11
        auto p6 = ja3d.pos({ 2,2,3 }); // 13
        auto p7 = ja3d.pos({ 2,3,1 }); // 14
        auto p8 = ja3d.pos({ 2,3,10 }); // 23

        auto p10 = ja3d.pos({ 1,3,9 }); // out of bounds
        auto p11 = ja3d.pos({ 2,3,9 }); // 22
        auto p12 = ja3d.pos({ 1,3,5 }); // 9

        // 1: 
        //  2,
        //  2,
        //  5
        // 2:
        //  1,
        //  3,
        //  10
        //
        {
            Jag _0;
            //Jag _1 << 3 << 2 << 1;

        }

        // Create 4d jagged array
        Jag _2d, _3d, _4d;
        _2d << 3 << 2 << 1;
        _3d << std::move(_2d);
        _2d << 3 << 1 << 3;
        _3d << std::move(_2d);
        _2d << 1 << 2 << 3;
        _3d << std::move(_2d);
        _4d << std::move(_3d);

        _2d << 1 << 2 << 1;
        _3d << std::move(_2d);
        _2d << 2 << 1 << 2;
        _3d << std::move(_2d);
        _2d << 1 << 2;
        _3d << std::move(_2d);
        _4d << std::move(_3d);
        _4d.first(curElem);

        _4d.print();

        Jag j4d;

        //ja2d.v.emplace_back(new Jag({new Jag(3), new Jag(2), new Jag(1)}));
        //ja2d.v.emplace_back(new Jag(2));
        //ja2d.v.emplace_back(new Jag(1));

        Jag j1; j1 << 10 << 2;
        Jag j2; j2 << 5 << 3;
        Jag jj; jj << std::move(j1) << std::move(j2);
    }

}
