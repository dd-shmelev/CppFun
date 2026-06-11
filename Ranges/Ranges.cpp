// Ranges.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <ranges>
#include <vector>
#include <iostream>
#include <algorithm> // std::ranges::for_each
#include <numeric> // std::iota
#include <execution> // std::execution::par
#include <functional> // std::multiplies

#include "../Stopwatch/stopwatch.h"

// https://docs.microsoft.com/en-us/cpp/standard-library/ranges?view=msvc-160
// https://mariusbancila.ro/blog/2019/01/20/cpp-code-samples-before-and-after-ranges/


void test_reduce()
{
    // https://blog.tartanllama.xyz/accumulate-vs-reduce/

    auto eval = [](auto fun) {
        const auto t1 = std::chrono::high_resolution_clock::now();
        const auto [name, result] = fun();
        const auto t2 = std::chrono::high_resolution_clock::now();
        const std::chrono::duration<double, std::milli> ms = t2 - t1;
        std::cout << std::fixed << std::setprecision(3) << name << " result "
            << result << " took " << ms.count() << " ms\n";
    };

    {
        const std::vector<double> v(100'000'007, 0.1);

        eval([&v] { return std::pair{ "std::accumulate (double)",
            std::accumulate(v.cbegin(), v.cend(), 0.0) }; });
        eval([&v] { return std::pair{ "std::reduce (seq, double)",
            std::reduce(std::execution::seq, v.cbegin(), v.cend()) }; });
        eval([&v] { return std::pair{ "std::reduce (unseq, double)",
            std::reduce(std::execution::unseq, v.cbegin(), v.cend()) }; });
        eval([&v] { return std::pair{ "std::reduce (par, double)",
            std::reduce(std::execution::par, v.cbegin(), v.cend()) }; });
        eval([&v] { return std::pair{ "std::reduce (par_unseq, double)",
            std::reduce(std::execution::par_unseq, v.cbegin(), v.cend()) }; });
    }
    std::cout << "\n";

    {
        const std::vector<long> v(100'000'007, 1);

        eval([&v] { return std::pair{ "std::accumulate (long)",
            std::accumulate(v.cbegin(), v.cend(), 0) }; });
        eval([&v] { return std::pair{ "std::reduce (seq, long)",
            std::reduce(std::execution::seq, v.cbegin(), v.cend()) }; });
        eval([&v] { return std::pair{ "std::reduce (unseq, long)",
            std::reduce(std::execution::unseq, v.cbegin(), v.cend()) }; });
        eval([&v] { return std::pair{ "std::reduce (par, long)",
            std::reduce(std::execution::par, v.cbegin(), v.cend()) }; });
        eval([&v] { return std::pair{ "std::reduce (par_unseq, long)",
            std::reduce(std::execution::par_unseq, v.cbegin(), v.cend()) }; });
    }
    std::cout << "\n";

    {
        const std::vector<double> v(100'000'007, 0.99999999);

        eval([&v] { return std::pair{ "std::accumulate (double) mult",
            std::accumulate(v.cbegin(), v.cend(), 1.0, std::multiplies()) }; });
        eval([&v] { return std::pair{ "std::reduce (seq, double) mult",
            std::reduce(std::execution::seq, v.cbegin(), v.cend(), 1.0, std::multiplies()) }; });
        eval([&v] { return std::pair{ "std::reduce (unseq, double) mult",
            std::reduce(std::execution::unseq, v.cbegin(), v.cend(), 1.0, std::multiplies()) }; });
        eval([&v] { return std::pair{ "std::reduce (par, double) mult",
            std::reduce(std::execution::par, v.cbegin(), v.cend(), 1.0, std::multiplies()) }; });
        eval([&v] { return std::pair{ "std::reduce (par_unseq, double) mult",
            std::reduce(std::execution::par_unseq, v.cbegin(), v.cend(), 1.0, std::multiplies()) }; });
        eval([&v] { return std::pair{ "std::reduce (par, double) mult<double>",
            std::reduce(std::execution::par, v.cbegin(), v.cend(), 1.0, std::multiplies<double>()) }; });
        eval([&v] { return std::pair{ "std::reduce (par_unseq, double) mult<double>",
            std::reduce(std::execution::par_unseq, v.cbegin(), v.cend(), 1.0, std::multiplies<double>()) }; });
    }
    std::cout << "\n";

}

void test_ranges()
{
    // https://brevzin.github.io/c++/2021/02/28/ranges-reference/

    auto const ints = { 0,1,2,3,4,5 };
    auto even = [](int i) { return 0 == i % 2; };
    auto square = [](int i) { return i * i; };

    // "pipe" syntax of composing the views:
    auto r = ints | std::views::filter(even) | std::views::transform(square);

    for (int i : r) {
        std::cout << i << ' ';
    }

    std::cout << '\n';

    // a traditional "functional" composing syntax:
    for (int i : std::views::transform(std::views::filter(ints, even), square)) {
        std::cout << i << ' ';
    }

    /////////////////////////////////////////////////
    std::cout << "\n";
    std::vector vec{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    auto v = vec | std::views::reverse | std::views::drop(2);
    for (auto e : v)
    {
        std::cout << e << " ";
    }

    auto print = [](auto const& e) { std::cout << e << ' '; };

    std::cout << "\n---------\n";
    std::ranges::for_each(std::as_const(vec), print);

    std::cout << "\n---------\n";
    std::ranges::for_each(std::as_const(v), print);

    std::cout << "\n---------\n";
    std::ranges::for_each(vec, print);

    std::cout << "\n---------\n";
    std::ranges::for_each(v, print);

    // calls Sum::operator() for each number
    struct Sum
    {
        void operator()(int n) { sum += n; }
        int sum{ 0 };
    };
    auto [i, s] = std::ranges::for_each(v.begin(), v.end(), Sum());
    //assert(i == nums.end());

    std::cout << "\n---------\n";

    for (auto const e : vec
        | std::views::drop(2) // skip the first two elements of the range
        | std::views::take(4) // take the next 4 elements
        | std::views::filter(even)) // only look at even
    {
        print(e);
    };

    std::cout << "\n---------\n";

    for (int year : std::views::iota(2017)
        | std::views::take_while([](int y) { return y <= 2020; })) {
        std::cout << year << ' ';
    }
    std::cout << '\n';

    const char idea[]{ "Today is yesterday's tomorrow!.." };
    for (char x : std::ranges::take_while_view(idea, [](char c) { return c != '.'; })) {
        std::cout << x;
    }

    std::cout << "\n---------\n";

    std::cout << "std::views::counted(a, 3): ";

    const int a[] = { 1, 2, 3, 4, 5, 6, 7 };
    for (int i : std::views::counted(a, 3))
        std::cout << i << ' ';
    std::cout << '\n';

    std::cout << "std::views::counted(il.begin() + 1, 3): ";

    const auto il = { 1, 2, 3, 4, 5 };
    for (int i : std::views::counted(il.begin() + 1, 3))
        std::cout << i << ' ';
    std::cout << '\n';

    std::cout << "\n---------\n";


    // A range factory that generates a sequence of elements by repeatedly incrementing an initial value.
    // Can be either bounded or unbounded (infinite).
    for (auto n : std::ranges::iota_view(10, 21)) // [10,21)
    {
        print(n);
    }

    std::cout << "\n---------\n";

    auto ten = std::ranges::iota_view(10, 21); // std::iota - The function is named after the integer function from the programming language APL. It was one of the STL components that were not included in C++98, but made it into the standard library in C++11
    for (auto n : ten)
    {
        print(n);
    }

    std::cout << "\n";

    std::iota(vec.begin(), vec.end(), 1);
    for (auto n : vec)
    {
        print(n);
    }

    {
        std::vector<int> v{ 0,1,2,3,4,5 };
        for (int n : v | std::views::take(2)) {
            std::cout << n << ' ';
        }
        for (int n : std::views::all(v) | std::views::take(2)) {
            std::cout << n << ' ';
        }
    }
}

void test_span()
{
    std::vector<int> vec = { 1, 2, 3, 4 };
    std::span<int> spanVec(vec.begin(), 3); // from iterator and count
    for (auto&& v : spanVec)
        v *= v;
    auto fr = spanVec.front();
    std::span<int> fi = spanVec.first(2);

    // we can ommit <int>
    std::vector vec1 = { 1, 2, 3, 4, 5, 6, 7 };

    std::span spanVec1(vec1.data(), 3); // create span from pointer and size
    
    auto it = std::find(vec1.begin(), vec1.end(), 5);
    std::span spanVec2(vec1.begin(), it); // from 2 iterators: [iter, sentinel)

    for (int i = 1; auto& v : std::span(vec1.begin(),5)) {
        v *= i; ++i;
    }
    std::span fi1 = spanVec1.first(2);
    auto ex = fi1.extent;
    auto bk = fi1.back();

}

template <class T = void>
struct op {
    [[nodiscard]] constexpr T operator()(const T& _Left, const T& _Right) const {
        return _Left + _Right;
    }
};

template <>
struct op<void> {
    template <class _Ty1, class _Ty2>
    [[nodiscard]] constexpr auto operator()(_Ty1&& _Left, _Ty2&& _Right) const
        noexcept(noexcept(static_cast<_Ty1&&>(_Left)* static_cast<_Ty2&&>(_Right))) // strengthened
        -> decltype(static_cast<_Ty1&&>(_Left)* static_cast<_Ty2&&>(_Right)) {
        return static_cast<_Ty1&&>(_Left) + static_cast<_Ty2&&>(_Right);
    }

    using is_transparent = int;
};


int main()
{
    test_reduce();

    //test_ranges();

    test_span();

    microbenchmarking::stopwatch<> sw;
    std::vector vec{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    auto s = std::ranges::ssize(vec);

    auto ten = std::ranges::iota_view(10, 21); // std::iota - The function is named after the integer function from the programming language APL. It was one of the STL components that were not included in C++98, but made it into the standard library in C++11
    auto s10 = std::ranges::ssize(ten);

    int sum = std::accumulate(vec.begin(), vec.end(), 0);

    int product = std::accumulate(vec.begin(), vec.end(), 1, std::multiplies<int>());

    int sum_v = std::accumulate(ten.begin(), ten.end(), 0);


    int sum_v2 = std::reduce(std::execution::seq, vec.cbegin(), vec.cend(), 0, std::plus());

    int sum_v3 = std::reduce(std::execution::par, vec.cbegin(), vec.cend(), 0, std::plus());


    {
        std::vector<double> dvec(100'000'000, 0.999999993);
        dvec[11] = 1.11111111;
        dvec[12] = 1.33333333;
        dvec[20] = 0.88888888;
        dvec[21] = 0.77777777;
        microbenchmarking::stopwatch<> sw;

        auto prod_v3 = std::reduce(std::execution::seq, dvec.cbegin(), dvec.cend(), 1.0, std::multiplies());

        auto t = std::chrono::duration_cast<std::chrono::nanoseconds>(sw.elapsed()).count();
        std::cout << std::fixed << std::setprecision(9) << "\nprod_v3=" << prod_v3 << " seq took " << t << " ns";
    }

    {
        std::vector<double> dvec(100'000'000, 0.999999993);
        dvec[11] = 1.11111111;
        dvec[12] = 1.33333333;
        dvec[20] = 0.88888888;
        dvec[21] = 0.77777777;
        microbenchmarking::stopwatch<> sw;

        auto prod_v3 = std::reduce(std::execution::par, dvec.cbegin(), dvec.cend(), 1.0, std::multiplies());

        auto t = std::chrono::duration_cast<std::chrono::nanoseconds>(sw.elapsed()).count();
        std::cout << std::fixed << std::setprecision(9) << "\nprod_v3=" << prod_v3 << " par took " << t << " ns";
    }

    {
        std::vector<double> dvec(100'000'000, 0.999999993);
        microbenchmarking::stopwatch<> sw;

        auto prod_v3 = std::reduce(std::execution::par, dvec.cbegin(), dvec.cend(), 1.0, op<double>());

        auto t = std::chrono::duration_cast<std::chrono::nanoseconds>(sw.elapsed()).count();
        std::cout << std::fixed << std::setprecision(9) << "\nprod_v3=" << prod_v3 << " par took " << t << " ns";
    }
}
