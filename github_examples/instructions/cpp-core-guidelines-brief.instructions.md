---
applyTo: "*.cpp,*.h"
description: "C++ source file standards. Apply when writing or reviewing C++ code."
---

# Modern C++ Coding Standards

Target standard: **C++17** (minimum C++17). Follow the zero-overhead principle.

---

## Philosophy

- **P.1** Express ideas directly in code — use `const`, named types, and standard algorithms over raw loops.
- **P.3** Express intent — prefer range-`for`, named algorithms (`std::find`, `std::sort`), and descriptive types.
- **P.4** Be statically type safe — avoid unions (use `std::variant`), minimise casts, avoid array decay (use `std::span`).
- **P.5** Prefer compile-time checking (`static_assert`, `constexpr`, concepts) over run-time checks.
- **P.8** Don't leak any resources — use RAII; no naked `new`/`delete`.
- **P.9** Don't waste time or space — keep data structures compact; avoid gratuitous copies.
- **P.10** Prefer immutable data to mutable data.
- **P.11** Encapsulate messy constructs behind clean interfaces.
- **P.13** Use the Standard Library and well-maintained libraries instead of hand-rolling.

---

## Interfaces

- **I.1** Make interfaces explicit — no hidden global state or side channels.
- **I.2** Avoid non-`const` global variables.
- **I.3** Avoid singletons.
- **I.4** Make interfaces precisely and strongly typed — no `void*`, no bare `bool` flags; use enums and named types.
- **I.5 / I.6** State preconditions; prefer `Expects()`.
- **I.7 / I.8** State postconditions; prefer `Ensures()`.
- **I.9** Document template parameters with concepts.
- **I.10** Use exceptions to signal failure to perform a required task.
- **I.11** Never transfer ownership via raw `T*` or `T&` — use smart pointers or return by value.
- **I.12** Declare pointers that must not be null as `not_null`.
- **I.13** Do not pass an array as a single pointer — use `std::span`.
- **I.23** Keep the number of function arguments low (≤ 4); group related parameters into structs.
- **I.24** Avoid adjacent parameters of the same type that could be swapped silently.
- **I.25** Prefer empty abstract classes as interfaces to class hierarchies with data in the base.
- **I.27** For stable library ABI, consider the Pimpl idiom.

---

## Functions

### Definition

- **F.1** Package meaningful operations as carefully named functions.
- **F.2** A function should perform a single logical operation.
- **F.3** Keep functions short and simple — aim for one screenful (~60 lines).
- **F.4** Declare `constexpr` if a function can be evaluated at compile time.
- **F.5** Declare small, time-critical functions `inline`.
- **F.6** Declare functions that must not throw as `noexcept`.
- **F.7** Take `T*` or `T&` for general use, not smart pointers (unless expressing ownership).
- **F.8** Prefer pure functions.
- **F.9** Leave unused parameters unnamed.
- **F.11** Use an unnamed lambda if you need a simple function object in one place only.

Parameter passing expression rules:

- **F.15** Prefer simple and conventional ways of passing information.
- **F.16** For "in" parameters, pass cheaply-copied types by value and others by reference to `const`.
- **F.17** For "in-out" parameters, pass by reference to non-`const`.
- **F.18** For "will-move-from" parameters, pass by `X&&` and `std::move` the parameter.
- **F.19** For "forward" parameters, pass by `TP&&` and only `std::forward` the parameter.
- **F.20** For "out" output values, prefer return values to output parameters.
* **F.21** To return multiple "out" values, prefer returning a struct.
* **F.60** Prefer `T*` over `T&` when "no argument" is a valid option.


### Parameter passing

| Intent | How to pass |
|---|---|
| **In** (cheap to copy ≤ 2–3 words) | By value |
| **In** (expensive to copy) | `const T&` |
| **In-out** | `T&` |
| **Consume / will-move-from** | `T&&` + `std::move` |
| **Forward** | `TP&&` + `std::forward` |
| **Out** | Prefer return value; for multiple values return a struct or `std::tuple` |

- **F.22** Use `T*` or `owner<T*>` to designate a single object, never an array.
- **F.23** Use `not_null<T>` when null is not a valid value.
- **F.24** Use `std::span<T>` for half-open sequences.
- **F.26** Use `std::unique_ptr<T>` to transfer ownership; **F.27** `std::shared_ptr<T>` to share.
- **F.42** Return `T*` only to indicate a position (never to transfer ownership).
- **F.43** Never return a pointer or reference to a local object.
* **F.44** Return a `T&` when copy is undesirable and "returning no object" isn't needed.
* **F.45** Don't return a `T&&`.
* **F.46** `int` is the return type for `main()`.
* **F.47** Return `T&` from assignment operators.
- **F.48** Don't `return std::move(local)` — let NRVO work.
* **F.49** Don't return `const T`.

### Lambdas

- **F.50** Use lambdas to capture local variables; for reusable logic, give the lambda a name.
- **F.51** Where there is a choice, prefer default arguments over overloading.
- **F.52** Capture by reference in locally used lambdas.
- **F.53** Capture by value in lambdas that escape their scope.
- **F.54** Don't use `[=]` when capturing `this`.
- **F.55** Don't use `va_arg`; prefer variadic templates or `std::initializer_list`.
- **F.56** Avoid unnecessary condition nesting.
```cpp
// Use a guard-clause to take care of exceptional cases and return early.

// ❌ BAD - deep nesting
    void foo() {
        ...
        if (x) {
            computeImportantThings(x);
        }
    }

// ❌ BAD - still a redundant else.
    void foo() {
        ...
        if (!x) {
            return;
        }
        else {
            computeImportantThings(x);
        }
    }

// ✅ GOOD - early return, no redundant else
    void foo() {
        ...
        if (!x)
            return;

        computeImportantThings(x);
    }

// ❌ BAD - unnecessary nesting of conditions
    void foo() {
        ...
        if (x) {
            if (y) {
                computeImportantThings(x);
            }
        }
    }

// ✅ GOOD - merge conditions + return early
    void foo() {
        ...
        if (!(x && y))
            return;

        computeImportantThings(x);
    }
```
---

## Classes and Hierarchies

### Organisation

- **C.1** Organise related data into `struct`/`class`.
- **C.2** Use `class` if the type has an invariant; `struct` if data members vary independently.
- **C.3** Represent the distinction between an interface and an implementation using a class.
- **C.4** Make a function a member only if it needs private access.
- **C.5** Place helper functions in the same namespace as the class they support.
- **C.7** Don't define a class or enum and declare a variable of its type in the same statement.
- **C.8** Use `class` when any member is non-public.
- **C.9** Minimise exposure of members — keep data `private`.

### Concrete types

- **C.10** Prefer concrete types over class hierarchies when polymorphism is not needed.
- **C.11** Make concrete types regular (copyable, equality-comparable, swappable).
- **C.12** Don't make data members `const` or references in a copyable or movable type.

### Special member functions (Rule of Zero / Five)

- **C.20** If you can avoid defining any default operations, do (Rule of Zero).
- **C.21** If you define or `=delete` any of copy/move/destructor, define or `=delete` them all (Rule of Five).
```cpp
// ❌ BAD - incomplete set of copy/move/destructor operations
struct M2 {
public:
    // ...
    // ... no copy or move operations ...
    ~M2() { delete[] rep; }
private:
    pair<int, int>* rep;  // zero-terminated set of pairs
};

void use()
{
    M2 x;
    M2 y;
    // ...
    x = y;   // the default assignment
    // ...
}


// ✅ GOOD - when a destructor needs to be declared just to make it `virtual`, it can be
// defined as defaulted.

    class AbstractBase {
    public:
        virtual void foo() = 0;  // at least one abstract method to make the class abstract
        virtual ~AbstractBase() = default;
        // ...
    };

```
- **C.22** Make default operations consistent with each other.
```cpp
// ❌ BAD - inconsistent copy operations.
    class Silly {
        class Impl {
            // ...
        };
        shared_ptr<Impl> p;
    public:
        Silly(const Silly& a) : p(make_shared<Impl>()) { *p = *a.p; }   // deep copy
        Silly& operator=(const Silly& a) { p = a.p; return *this; }   // shallow copy
        // ...
    };
```

- **C.80** Use `=default` when explicitly requesting default semantics.
- **C.81** Use `=delete` to disable unwanted default behaviour.
- **C.82** Don't call virtual functions in constructors and destructors.

### Constructors

- **C.40** Define a constructor if the class has an invariant.
- **C.41** A constructor should create a fully initialised object.
- **C.42** If a constructor cannot create a valid object, throw an exception.
- **C.43** Ensure copyable classes have a default constructor.
- **C.45** Don't define a default constructor that just initialises members — use default member initialisers.
- **C.46** Declare single-argument constructors `explicit` by default.
- **C.47** Define and initialise data members in declaration order.
- **C.48** Prefer default member initialisers for constant values.
- **C.49** Prefer initialisation to assignment in constructors.
- **C.50** Use a factory function if you need "virtual behavior" during initialization.
- **C.51** Use delegating constructors for shared initialisation logic.
```cpp
// ✅ GOOD - delegating constructor.
    class Date2 {
        int d;
        Month m;
        int y;
    public:
        Date2(int dd, Month mm, year yy)
            :d{dd}, m{mm}, y{yy}
            { if (!valid(d, m, y)) throw Bad_date{}; }

        Date2(int dd, Month mm)
            :Date2{dd, mm, current_year()} {}
        // ...
    };

// ❌ BAD - repetitive
    class Date {
        int d;
        Month m;
        int y;
    public:
        Date(int dd, Month mm, year yy)
            :d{dd}, m{mm}, y{yy}
            { if (!valid(d, m, y)) throw Bad_date{}; }

        Date(int dd, Month mm)
            :d{dd}, m{mm} y{current_year()}
            { if (!valid(d, m, y)) throw Bad_date{}; }
        // ...
    };

```

- **C.52** Use inheriting constructors to import constructors into a derived class that does not need further explicit initialization.
```cpp
// ✅ GOOD - inheriting constructors.
    class Rec {
        // ... data and lots of nice constructors ...
    };

    class Oper : public Rec {
        using Rec::Rec;
        // ... no data members ...
        // ... lots of nice utility functions ...
    };

// ❌ BAD - the constructor of `Rec2` doesn't call the constructor of `Rec`, so `Rec`'s members are left uninitialised.
    struct Rec2 : public Rec {
        int x;
        using Rec::Rec;
    };

    Rec2 r {"foo", 7};
    int val = r.x;   // uninitialized

```


### Destructors

- **C.30** Define a destructor if a class needs an action at destruction.
- **C.31** All resources acquired by a class must be released by its destructor.
- **C.33** If a class has an owning pointer member, define a destructor.
- **C.35** A base class destructor should be either public+virtual or protected+non-virtual.
- **C.36** A destructor must not fail.
- **C.37** Make destructors `noexcept`.

### Copy & Move

- **C.60** Make copy assignment non-virtual, take `const&`, return non-const `&`.
- **C.61** A copy operation should copy.
- **C.62** Make copy assignment safe for self-assignment.
- **C.63** Make move assignment non-virtual, take `&&`, return non-const `&`.
- **C.64** A move operation should move and leave the source in a valid state.
- **C.65** Make move assignment safe for self-assignment.
- **C.66** Make move operations `noexcept`.
- **C.67** A polymorphic class should suppress public copy/move.

### Swapping & Equality

- **C.83** For value-like types, provide a `noexcept` swap function.
- **C.84** A `swap` must not fail.
- **C.85** Make `swap` `noexcept`.
- **C.86** Make `==` symmetric and `noexcept`.
- **C.87** Beware of `==` on base classes.
- **C.89** Make `hash` `noexcept`.
- **C.90** Rely on constructors and assignment operators, not memset and memcpy.

### Hierarchies (OOP)

- **C.120** Use hierarchies only for inherent hierarchical concepts.
- **C.121** If a base class is used as an interface, make it a pure abstract class.
- **C.122** Use abstract classes as interfaces when complete separation of interface and implementation is needed
- **C.126** An abstract class typically doesn't need a user-written constructor.
- **C.127** A class with a virtual function should have a virtual or protected destructor.
- **C.128** Virtual functions should specify exactly one of `virtual`, `override`, or `final`.
- **C.129** When designing a class hierarchy, distinguish between implementation inheritance and interface inheritance
- **C.130** For deep copies of polymorphic classes, prefer a virtual `clone()` over public copy ctor.
- **C.131** Avoid trivial getters/setters — expose data directly if there's no invariant.
- **C.132** Don't make a function `virtual` without reason.
- **C.133** Avoid `protected` data.
- **C.134** Ensure all non-`const` data members have the same access level.
- **C.135** Use multiple inheritance to represent multiple distinct interfaces.
- **C.139** Use `final` sparingly.
- **C.146** Use `dynamic_cast` where hierarchy navigation is unavoidable.
- **C.149** Use `unique_ptr`/`shared_ptr` to avoid forgetting to `delete` heap objects.
- **C.150 / C.151** Use `make_unique()` and `make_shared()`.
- **C.153** Prefer virtual functions to casting.

### Overloading

- **C.160** Define operators primarily to mimic conventional usage.
- **C.161** Use non-member functions for symmetric operators.
- **C.164** Avoid implicit conversion operators.
- **C.167** Use an operator for an operation with its conventional meaning.
- **C.170** Prefer a generic lambda over overloading a lambda.

### Unions

- **C.181** Avoid naked `union`s — use `std::variant`.

---

## Enumerations

- **Enum.1** Prefer enumerations over macros.
- **Enum.3** Prefer `enum class` over plain `enum`.
- **Enum.4** Define operations on enumerations for safe use.
- **Enum.5** Don't use `ALL_CAPS` for enumerators (that's for macros).
- **Enum.7** Specify the underlying type only when necessary.

---

## Resource Management

- **R.1** Manage resources automatically using RAII.
- **R.2** In interfaces, use raw pointers to denote individual objects only.
- **R.3** A raw `T*` is non-owning.
- **R.4** A raw `T&` is non-owning.
- **R.5** Prefer scoped (stack) objects — don't heap-allocate unnecessarily.
- **R.6** Avoid non-`const` global variables.

## Allocation and deallocation rule summary:

- **R.10** Avoid `malloc()`/`free()`.
- **R.11** Avoid explicit `new`/`delete` — use smart pointers or containers.
- **R.12** Immediately give the result of explicit allocation to a manager object.
- **R.13** Perform at most one explicit resource allocation per expression statement.
- **R.14** Avoid `[]` parameters, prefer `span`.
- **R.15** Always overload matched allocation/deallocation pairs

## Smart pointers

- **R.20** Use `unique_ptr` or `shared_ptr` to represent ownership.
- **R.21** Prefer `unique_ptr` over `shared_ptr` unless sharing ownership.
- **R.22** Use `make_shared()` to make `shared_ptr`s.
- **R.23** Use `make_unique()` to make `unique_ptr`s.
- **R.24** Use `std::weak_ptr` to break `shared_ptr` cycles.
- **R.30** Take smart pointers as parameters only to express lifetime semantics.
- **R.31** If you have non-`std` smart pointers, follow the basic pattern from `std`.
- **R.32** Take `unique_ptr<T>` to express that a function assumes ownership.
- **R.33** Take a `unique_ptr<widget>&` parameter to express that a function reseats the `widget`.
- **R.34** Take `shared_ptr<T>` to express shared ownership.
- **R.35** Take a `shared_ptr<widget>&` parameter to express that a function might reseat the shared pointer.
- **R.36** Take a `const shared_ptr<widget>&` parameter to express that it might retain a reference count to the object.
- **R.37** Do not pass a pointer or reference obtained from an aliased smart pointer.

---

## Expressions and Statements

### General rules

- **ES.1** Prefer the standard library to other libraries and to "handcrafted code".
```cpp
// ✅ GOOD
    auto sum = accumulate(begin(a), end(a), 0.0);

// ✅ EVEN BETTER - a range version of `accumulate` would be even better:
    auto sum = accumulate(v, 0.0); // better

// ❌ BAD - don't hand-code a well-known algorithm:
    int max = v.size();   // bad: verbose, purpose unstated
    double sum = 0.0;
    for (int i = 0; i < max; ++i)
        sum = sum + v[i];
```

- **ES.2** Prefer suitable abstractions to direct use of language features.
- **ES.3** Don't repeat yourself, avoid redundant code.
```cpp
// ❌ BAD - duplicated code.
    void func(bool flag)
    {
        if (flag) {
            x();
            y();
        }
        else {
            x();
            z();
        }
    }

// ✅ BETTER - no duplicated code.
    void func(bool flag)
    {
        x();

        if (flag)
            y();
        else
            z();
    }
```

### Declarations

- **ES.5** Keep scopes small.
```cpp
    void use()
    {
// ❌ BAD - i is needlessly accessible after loop.
        int i;
        for (i = 0; i < 20; ++i) { /* ... */ }
        // no intended use of i here

// ✅ GOOD - i is local to for-loop.
        for (int i = 0; i < 20; ++i) { /* ... */ }

// ✅ GOOD - pc is local to if-statement.
        if (auto pc = dynamic_cast<Circle*>(ps)) {
            // ... deal with Circle ...
        }
        else {
            // ... handle error ...
        }
    }

// ❌ BAD - resources used by `fn` and the file handle held by `is` are retained for much longer than needed.
    void use(const string& name)
    {
        string fn = name + ".txt";
        ifstream is {fn};
        Record r;
        is >> r;
        // ... 200 lines of code without intended use of fn or is ...
    }

// ✅ GOOD - factor out the read:
    Record load_record(const string& name)
    {
        string fn = name + ".txt";
        ifstream is {fn};
        Record r;
        is >> r;
        return r;
    }

    void use(const string& name)
    {
        Record r = load_record(name);
        // ... 200 lines of code ...
    }

```

- **ES.6** Declare names in `for`-statement initialisers and conditions.
- **ES.7** Keep common and local names short, and keep uncommon and non-local names longer.
- **ES.8** Avoid similar-looking names.
- **ES.9** Avoid `ALL_CAPS` names.
- **ES.10** Declare one name per declaration.
- **ES.11** Use `auto` to avoid redundant repetition of type names.
- **ES.12** Do not reuse names in nested scopes.
- **ES.20** Always initialise an object.
- **ES.21** Don't introduce a variable before you need it.
- **ES.23** Prefer `{}` initialisation syntax.
- **ES.24** Use `unique_ptr<T>` to hold pointers.
- **ES.25** Declare objects `const` or `constexpr` unless they must be modified.
- **ES.26** Don't reuse a variable for two unrelated purposes.
- **ES.27** Use `std::array` for stack arrays.
- **ES.28** Use lambdas for complex initialisation, especially of `const` variables.

### Macros

- **ES.30** Don't use macros for program text manipulation.
- **ES.31** Don't use macros for constants or "functions".
- **ES.32** Use `ALL_CAPS` for all macro names.
- **ES.33** If you must use macros, give them unique names.
- **ES.34** Don't define a (C-style) variadic function.

### Expressions

- **ES.40** Avoid complicated expressions.
- **ES.41** If in doubt about operator precedence, parenthesise.
- **ES.42** Keep pointer usage simple and straightforward.
- **ES.43** Avoid expressions with undefined order of evaluation.
- **ES.44** Don't depend on order of evaluation of function arguments.
- **ES.45** Avoid magic constants — use symbolic constants.
- **ES.46** Avoid narrowing conversions.
- **ES.47** Use `nullptr` rather than `0` or `NULL`.
- **ES.48** Avoid casts; 
- **ES.49** if you must, use a named cast (`static_cast`, `dynamic_cast`, etc.).
- **ES.50** Don't cast away `const`.
- **ES.55** Avoid the need for range checking.
- **ES.56** Write `std::move()` only when you need to explicitly move an object.
- **ES.60** Avoid `new`/`delete` outside resource management functions.
- **ES.61** Delete arrays using `delete[]` and non-arrays using `delete`.
- **ES.62** Don't compare pointers into different arrays.
- **ES.63** Don't slice.
- **ES.64** Use the `T{e}` notation for construction.
- **ES.65** Don't dereference an invalid pointer.


### Statements

- **ES.70** Prefer `switch` to `if`/`else` chains when there is a clear choice set.
- **ES.71** Prefer range-`for` to index-based `for`.
- **ES.72** Prefer a `for`-statement to a `while`-statement when there is an obvious loop variable.
- **ES.73** Prefer a `while`-statement to a `for`-statement when there is no obvious loop variable.
- **ES.74** Declare loop variable in the `for` initialiser.
- **ES.75** Avoid `do`-statements.
- **ES.76** Avoid `goto`.
- **ES.77** Minimize the use of `break` and `continue` in loops.
- **ES.78** Don't rely on implicit fallthrough in `switch` — use `[[fallthrough]]`.
- **ES.79** Use `default` to handle common cases only.
- **ES.84** Don't try to declare a local variable with no name.
- **ES.85** Make empty statements visible.
- **ES.86** Avoid modifying loop control variables inside the body of raw `for`-loops.
- **ES.87** Don't add redundant `==` or `!=` to boolean conditions.

### Arithmetic

- **ES.100** Don't mix signed and unsigned arithmetic.
- **ES.101** Use unsigned types for bit manipulation.
- **ES.102** Use signed types for arithmetic.
- **ES.103** Don't overflow.
- **ES.104** Don't underflow.
- **ES.105** Don't divide by integer zero.
- **ES.106** Don't use `unsigned` to avoid negative values — use assertions/contracts.
- **ES.107** Don't use `unsigned` for subscripts — prefer `gsl::index` or signed types.

---

## Performance

- **Per.1** Don't optimise without reason.
- **Per.2** Don't optimise prematurely.
- **Per.3** Don't optimise non-critical code paths.
- **Per.4** Don't assume complicated code is faster than simple code.
- **Per.6** Don't make performance claims without measurements.
- **Per.7** Design to enable optimisation — value semantics, contiguous storage, small objects.
- **Per.10** Rely on the static type system.
- **Per.11** Move computation from run time to compile time (`constexpr`, templates).
- **Per.14** Minimise allocations and deallocations.
- **Per.16** Use compact data structures.
- **Per.17** Declare the most used member of a time-critical struct first.
- **Per.19** Access memory predictably (sequential > random).

---

## Concurrency and Parallelism

- **CP.1** Assume your code will run in a multi-threaded program.
- **CP.2** Avoid data races.
- **CP.3** Minimise explicit sharing of writable data.
- **CP.4** Think in terms of tasks, not threads.
- **CP.8** Don't use `volatile` for synchronisation.
- **CP.20** Use RAII for locks — never plain `lock()`/`unlock()`.
- **CP.21** Use `std::scoped_lock` to acquire multiple mutexes.
- **CP.22** Never call unknown code while holding a lock.
- **CP.23** Think of a joining `thread` as a scoped container.
- **CP.26** Don't `detach()` a thread.
- **CP.31** Pass small data between threads by value.
- **CP.32** Use `shared_ptr` for shared ownership between unrelated threads.
- **CP.40** Minimize context switching.
- **CP.41** Minimize thread creation and destruction.
- **CP.42** Don't `wait` without a condition.
- **CP.43** Minimise time in critical sections.
- **CP.44** Name your `lock_guard`s and `unique_lock`s.
- **CP.50** Define a `mutex` together with the data it guards.

### Coroutines

- **CP.51** Do not use capturing lambdas as coroutines.
- **CP.52** Do not hold locks across suspension points.
- **CP.53** Do not pass parameters to coroutines by reference.

### Lock-free

- **CP.100** Don't use lock-free programming unless absolutely necessary.
- **CP.110** Do not write your own double-checked locking — use `std::call_once` or a local `static`.

---

## Error Handling

- **E.1** Develop an error-handling strategy early in a design.
- **E.2** Throw an exception to signal that a function can't perform its task.
- **E.3** Use exceptions for error handling only — not for control flow.
- **E.4** Design error handling around invariants.
- **E.5** Let a constructor establish an invariant; throw if it cannot.
- **E.6** Use RAII to prevent leaks.
- **E.7** State your preconditions.
- **E.8** State your postconditions.
- **E.12** Use `noexcept` when throwing is impossible or unacceptable.
- **E.13** Never throw while being the direct owner of an unmanaged resource.
- **E.14** Use purpose-designed user-defined types as exceptions (not `int` or `std::string`).
- **E.15** Throw by value, catch by `const` reference.
- **E.16** Destructors, deallocation, `swap`, and exception type copy/move must never fail.
- **E.17** Don't try to catch every exception in every function.
- **E.18** Minimise explicit `try`/`catch`.
- **E.19** Use a `final_action` object to express cleanup if no suitable resource handle is available.
- **E.25** If you can't throw exceptions, simulate RAII for resource management.
- **E.26** If you can't throw exceptions, consider failing fast.
- **E.27** If you can't throw exceptions, use error codes systematically.
- **E.28** Avoid error handling based on global state (e.g. `errno`).
- **E.30** Don't use exception specifications (use `noexcept` only).
- **E.31** Order `catch` clauses from most derived to base.
```cpp
// ❌ BAD - catch order is wrong.
    try {
        // ...
    }
    catch (const std::exception& e) {
        // ... handle all exceptions ...
    }
    catch (const std::runtime_error& e) {
        // ... handle runtime errors ...
    }
```

---

## Constants and Immutability

- **Con.1** By default, make objects immutable (`const`, `constexpr`).
- **Con.2** By default, make member functions `const`.
```cpp
    class Point {
        int x, y;
    public:
// ❌ BAD - should be const as it doesn't modify the object's state.
        int getx() { return x; }
        // ...
    };

    void f(const Point& pt)
    {
        int x = pt.getx();          // ERROR, doesn't compile because getx was not marked const
    }
```
- **Con.3** By default, pass pointers and references to `const`.
- **Con.4** Use `const` to define objects with values that do not change after construction.
- **Con.5** Use `constexpr` for values that can be computed at compile time.

---

## Templates and Generic Programming

- Prefer concepts (C++20 `requires` clauses) to document and constrain template parameters.
- Use templates for type-safe generic containers and algorithms.
- Prefer `constexpr if` over tag-dispatch and SFINAE when branching on type properties.
- Avoid deep template metaprogramming when simpler alternatives exist.
- Keep template definitions in headers (or use explicit instantiation).

---

## Source Files

- Use header files (`.h`) for declarations and inline/template definitions.
- Use implementation files (`.cpp`) for non-template, non-inline definitions.
- Use `#pragma once` or include guards in every header.
- Don't put `using namespace` directives in header files.
- Include what you use — don't rely on transitive includes.

---

## Standard Library Preferences

| Avoid | Prefer |
|---|---|
| C arrays | `std::array`, `std::vector` |
| `malloc`/`free` | `new`/`delete` → smart pointers → containers |
| C strings (`char*`) | `std::string`, `std::string_view` |
| `printf`/`scanf` | `std::format` (C++20), `<iostream>` |
| `NULL`, `0` for null | `nullptr` |
| `#define` constants | `constexpr` / `const` |
| `void*` | templates, `std::variant`, `std::any` |
| raw `new`/`delete` | `std::make_unique`, `std::make_shared`, containers |
| manual mutex management | `std::scoped_lock`, `std::unique_lock` |

---

## Naming and Layout

- Use meaningful, descriptive names; avoid abbreviations except for small scopes.
- Keep common and local names short; keep uncommon and non-local names longer.
- Don't use `ALL_CAPS` except for macros.
- Avoid similar-looking names that differ only in case or a single character.
- Declare one name per declaration.

---

## Code Review Checklist

When reviewing C++ code, verify:

1. **Resource safety** — RAII used consistently; no naked `new`/`delete`; no resource leaks.
2. **Type safety** — No unsafe casts; `std::variant` over `union`; `nullptr` over `0`/`NULL`.
3. **Const correctness** — `const`/`constexpr` applied everywhere possible.
4. **Initialisation** — All variables initialised; prefer `{}` syntax; no use-before-init.
5. **Ownership** — Clear ownership via smart pointers; raw pointers are non-owning observers.
6. **Error handling** — Exceptions for errors; RAII for cleanup; no ignored error codes.
7. **Concurrency** — No data races; locks held briefly; RAII lock guards used.
8. **Simplicity** — Functions short; single responsibility; no premature optimisation.
9. **Modern idioms** — Range-`for`; `auto`; structured bindings; `std::optional`; concepts.
10. **No UB** — No signed overflow, dangling references, null dereferences, or buffer overruns.
