// Concepts.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <concepts>
#include <vector>
#include <numeric> // accumulate
#include <iostream>


template<typename T>
concept Req1 = requires (T) { requires sizeof(T) == 4; };

template <typename T>
requires Req1<T>
void DoSomething(T param)
{}

//or
template <typename T>
void DoSomething(T param) requires Req1<T>
{}

template <typename T>
requires std::integral<T> || std::floating_point<T>
constexpr double Average(std::vector<T> const& vec) {
    const double sum = std::accumulate(vec.begin(), vec.end(), 0.0);
    return sum / vec.size();
}

////////////////////////////////////////////////////////////////////////////////////
//Core language concepts
//----------------------
//same_as
//derived_from
//convertible_to
//common_reference_with
//common_with
//
//integral
//signed_integral
//unsigned_integral
//floating_point
//
//assignable_from
//swappable
//swappable_with
//destructible
//constructible_from
//default_initializable
//move_constructible
//copy_constructible
//
//Comparison concepts
//-------------------
//equality_comparable
//equality_comparable_with
//totally_ordered
//totally_ordered_with
//
//Object concepts
//---------------
//movable
//copyable
//semiregular - specifies that an object of a type can be copied, moved, swapped, and default constructed
//regular - specifies that a type is regular, that is, it is both semiregularand equality_comparable
//
//Callable concepts
//-----------------
//invocable
//regular_invocable
//predicate
//relation
//equivalence_relation
//strict_weak_order
////////////////////////////////////////////////////////////////////////////////////


int main()
{
    std::cout << "Concepts\n";

    std::vector ints{ 1, 2, 3, 4, 5 };
    std::cout << Average(ints) << '\n';



}

