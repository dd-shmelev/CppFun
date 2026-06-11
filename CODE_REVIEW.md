# Code Review — `src/CE/test/siglib/cpsig`

**Reviewer:** GitHub Copilot  
**Date:** 2026-04-15  
**Standard:** C++17, internal C++ Core Guidelines (cpp-core-guidelines-brief.instructions.md)

---

## Summary

The library is a well-structured, performance-oriented C++ implementation of path-signature
mathematics, providing a clean C API surface for use from Python (pySigLib). The code makes
good use of C++17 features (`std::span`, concepts, `if constexpr`), and the vectorised paths
(`#ifdef VEC`) are a clear performance enhancement.  The findings below are grouped by
severity.

---

## Critical

### C-1 · `#pragma once` in a `.cpp` file — `words.cpp` line 16
**Rule:** `#pragma once` is a header guard directive; its presence in an implementation file
is incorrect and non-standard. Compilers silently ignore it, but it indicates a copy-paste
error from a header template and is confusing.

**File:** [words.cpp](words.cpp#L16)

```cpp
// ❌ Current
#pragma once        // ← wrong in a .cpp
#include "cppch.h"

// ✅ Fix: remove the line
#include "cppch.h"
```

---

### C-2 · Missing include guard in `cp_path_transforms.h`
**Rule:** Every header must have a `#pragma once` or equivalent include guard (source-files
section of the guidelines). `cp_path_transforms.h` starts directly with `#include "cppch.h"`
with no guard whatsoever, making it unsafe to include from more than one translation unit.

**File:** [cp_path_transforms.h](cp_path_transforms.h)

```cpp
// ✅ Fix: add at the very top of the file
#pragma once
#include "cppch.h"
```

---

### C-3 · `#pragma pack(push)` without a matching `#pragma pack(pop)` — `cp_path.h`
**Rule:** Every `push` must be balanced by a `pop`. The unbalanced push leaks the modified
alignment state into every translation unit that includes `cp_path.h` *after* the point of
inclusion, silently changing struct layout for all subsequently included headers and classes.

**File:** [cp_path.h](cp_path.h#L19)

```cpp
// ❌ Current (line 19)
#pragma pack(push)
//#pragma pack(1)   // commented out, so the push does nothing useful

// ✅ Fix: either add the matching pop at the end of the file, or remove both lines
// if the packing change is intentionally unused.
#pragma pack(push, 1)  // (if pack(1) is really needed for Point layout)
// ... Point class definitions ...
#pragma pack(pop)
```

---

## High

### H-1 · `CacheFile::write()` and `read()` do not check stream state after open
**Rule:** E.6 / E.7 — failing opens (`std::ofstream`/`std::ifstream`) leave the stream in a
failed state; all subsequent writes/reads silently do nothing or produce garbage. The file is
never confirmed to have opened before data is streamed.

**File:** [log_sig_cache.h](log_sig_cache.h#L76)

```cpp
// ❌ Current
void write(std::unique_ptr<BasisCache>& obj) const {
    std::ofstream out(file_path, std::ios::binary);
    out.write(reinterpret_cast<const char*>(&cache_magic_number), sizeof(cache_magic_number));
    obj->serialize(out);
}

// ✅ Fix
void write(std::unique_ptr<BasisCache>& obj) const {
    std::ofstream out(file_path, std::ios::binary);
    if (!out)
        throw std::filesystem::filesystem_error(
            "Failed to open cache file for writing", file_path,
            std::make_error_code(std::errc::io_error));
    out.write(reinterpret_cast<const char*>(&cache_magic_number), sizeof(cache_magic_number));
    obj->serialize(out);
    if (!out)
        throw std::filesystem::filesystem_error(
            "Failed to write cache file", file_path,
            std::make_error_code(std::errc::io_error));
}
```

The same pattern applies to `read()`.

---

### H-2 · `SparseIntMatrix` violates the Rule of Five — `sparse.h`
**Rule:** C.21 — if any of copy/move/destructor is defined, all five should be defined or
explicitly `=delete`d / `=default`ed.  `SparseIntMatrix` defines a custom move constructor
but does not declare copy constructor, copy assignment, or move assignment; the compiler
silently generates potentially incorrect copies.  Additionally, the move constructor uses
assignment in the body rather than the member-initialiser list, and does not zero-out the
source fields (`other.n`, `other.m`).

**File:** [sparse.h](sparse.h#L42)

```cpp
// ❌ Current move constructor
SparseIntMatrix(SparseIntMatrix&& other) noexcept {
    n = other.n;        // should be in MIL; other.n is not reset
    m = other.m;
    rows.swap(other.rows);
}

// ✅ Fix: use MIL and satisfy Rule of Five
SparseIntMatrix(const SparseIntMatrix&) = default;
SparseIntMatrix& operator=(const SparseIntMatrix&) = default;

SparseIntMatrix(SparseIntMatrix&& other) noexcept
    : n{ std::exchange(other.n, 0) },
      m{ std::exchange(other.m, 0) },
      rows{ std::move(other.rows) } {}

SparseIntMatrix& operator=(SparseIntMatrix&& other) noexcept {
    if (this != &other) {
        n = std::exchange(other.n, 0);
        m = std::exchange(other.m, 0);
        rows = std::move(other.rows);
    }
    return *this;
}
// Destructor is compiler-generated (Rule of Zero for the data members).
```

---

### H-3 · Non-`const` global variables — `disk_cache.h`
**Rule:** I.2 / R.6 — `extern std::filesystem::path cache_dir` and
`extern const char* cache_folder_name` are mutable globals. They create hidden shared state
that is difficult to mock or test and is inherently thread-unsafe on first write.

**File:** [disk_cache.h](disk_cache.h)

**Recommendation:** Expose `cache_dir` only through accessor functions (`get_cache_dir()` /
`set_cache_dir_()`), which are already declared. Store the path in an anonymous-namespace
variable inside `disk_cache.cpp`. Remove the `extern` declarations from the header so
consumers cannot access the raw global directly.

---

## Medium

### M-1 · `SparseIntMatrix` public data members — `sparse.h`
**Rule:** C.9 — data members should be `private`.  `n`, `m`, and `rows` are all `public`,
allowing external code to silently corrupt matrix invariants (e.g., `rows.size() != n`).

**Recommendation:** Make `n`, `m`, `rows` private; add `rows_count()`, `cols_count()`, and
`const auto& row(uint64_t i) const` accessors as needed.  The `static deserialize` factory
can be a `friend` or a static factory function that constructs through private members.

---

### M-2 · `word` passed by value in free functions — `words.cpp`, `words.h`
**Rule:** F.16 — expensive-to-copy types should be passed as `const T&`.
`std::vector<uint64_t>` (aliased as `word`) is passed by value in several places,
causing avoidable heap allocations on every call.

**File:** [words.cpp](words.cpp#L19), [words.h](words.h)

```cpp
// ❌ Current
bool is_lyndon(word w);
word longest_lyndon_suffix_(word w, const std::unordered_set<word, WordHash>&);
word concatenate_words(word& a, word& b);   // also takes non-const refs

// ✅ Fix
bool is_lyndon(const word& w);
word longest_lyndon_suffix_(const word& w, const std::unordered_set<word, WordHash>&);
word concatenate_words(const word& a, const word& b);
```

Additionally, in `all_lyndon_idx`:

```cpp
// ❌ Current — copies every word
for (word w : words)

// ✅ Fix
for (const auto& w : words)
```

---

### M-3 · `multi_threaded_batch_2 / _3 / _4` are near-identical boilerplate — `multithreading.h`
**Rule:** ES.3 — don't repeat yourself. The four `multi_threaded_batch` overloads differ only
in the number of input pointer/stride pairs, producing ~140 lines of mechanically-duplicated
code. A variadic-template or tuple-based approach eliminates this.

**File:** [multithreading.h](multithreading.h#L100)

**Recommendation (sketch):**
```cpp
// Replace the _2/_3/_4 overloads with a single variadic helper
// that bundles each (pointer, stride) as a pair/struct:

struct BatchSpan { void* ptr; uint64_t stride; };

template<typename FN, typename... Ptrs>
void multi_threaded_batch_v(
    FN& func, uint64_t batch_size, uint64_t result_length,
    void* out, uint64_t out_stride, int n_jobs,
    std::tuple<Ptrs...> inputs);
```

---

### M-4 · `SAFE_CALL` macro should be a template function — `macros.h`
**Rule:** ES.31 — don't use macros for function-like constructs.  `SAFE_CALL(expr)` wraps an
expression in a fixed exception-to-integer-code translation. This can be expressed as a
template that accepts a callable, improving debuggability (the macro swallows the call site
in error messages).

**File:** [macros.h](macros.h#L50)

```cpp
// ✅ Replace with a template wrapper (inline, in a header)
template<typename F>
int safe_call(F&& f) noexcept {
    try {
        f();
    }
    catch (const std::bad_alloc&) { std::cerr << "Failed to allocate memory"; return 1; }
    catch (const std::invalid_argument& e) { std::cerr << e.what(); return 2; }
    catch (const std::out_of_range& e)     { std::cerr << e.what(); return 3; }
    catch (const std::filesystem::filesystem_error& e) { std::cerr << e.what(); return 4; }
    catch (const coded_runtime_error& e)   { std::cerr << e.what(); return e.code; }
    catch (const std::runtime_error& e)    { std::cerr << e.what(); return 10; }
    catch (...) { std::cerr << "Unknown exception"; return 11; }
    return 0;
}

// Usage at call sites:
extern "C" CPSIG_API int foo_f(...) noexcept {
    return safe_call([&]{ foo_impl(...); });
}
```

---

### M-5 · `int method` parameter should be a typed enum — `cp_log_signature.h`, `cpsig.h`
**Rule:** I.4 / Enum.1 — use enums instead of bare integral codes.  `method` takes values
0, 1, or 2 encoding three distinct log-signature algorithms, but callers see only `int`.

**File:** [cp_log_signature.h](cp_log_signature.h#L25)

```cpp
// ✅ Prefer
enum class LogSigMethod : int {
    Expanded   = 0,
    LyndonWords = 1,
    LyndonBasis = 2,
};
```

---

### M-6 · `SparseIntMatrix::inverse` heap-allocates per row — `sparse.h`
**Rule:** Per.14 — minimise allocations. The `inverse()` method creates a new
`std::unordered_map<uint64_t, int>` on every loop iteration, incurring `n` heap allocations.

**File:** [sparse.h](sparse.h#L135)

```cpp
// ✅ Declare outside the loop and clear instead of re-constructing
std::unordered_map<uint64_t, int> row_i;
row_i.reserve(16);  // typical row density
for (uint64_t i = 0; i < n; ++i) {
    row_i.clear();
    // ... rest of loop unchanged
}
```

---

### M-7 · `Path` has a virtual destructor with no other virtual functions — `cp_path.h`
**Rule:** C.35 / C.132 — don't make a function virtual without reason. `virtual ~Path() {}`
forces a vtable for the class, adding a pointer per instance and preventing several compile-
time optimisations. The four `PointImpl*` types are friends of `Path` but do not inherit from
it, so there is no polymorphic use-case requiring the virtual destructor.

**File:** [cp_path.h](cp_path.h#L101)

```cpp
// ❌ Current
virtual ~Path() {}

// ✅ Fix: non-virtual default destructor (or omit it if Rule of Zero applies)
~Path() = default;
```

---

### M-8 · `Path` is copy-constructible but copy-assignment is deleted — `cp_path.h`
**Rule:** C.21 — if copy assignment is `=delete`, so should copy construction be, or both
should be available.  Currently the class can be constructed from another `Path` but cannot
be assigned to one, which is asymmetric and surprising (C.11).

**File:** [cp_path.h](cp_path.h#L95)

**Recommendation:** Decide on the ownership model. If `Path` is a non-owning view
(referencing external data via `std::span`), copy-construction is reasonable; then restore
copy-assignment too. If copying should be prohibited, delete the copy constructor as well.

---

## Low / Style

### L-1 · Magic constant in `WordHash` is not named — `words.h`
**Rule:** ES.45 — avoid magic constants.  `0x9e3779b97f4a7c15ULL` is the golden-ratio
Fibonacci constant used to spread hash values.  It appears twice (in `WordHash` and in
`PairHash`) without any label.

```cpp
// ✅ Name it
static constexpr std::size_t kFibHashConst = 0x9e3779b97f4a7c15ULL;
```

---

### L-2 · Signed/unsigned mixing in inner loops — `cp_sig_combine.h`
**Rule:** ES.100 — don't mix signed and unsigned arithmetic. `target_level`,
`left_level`, and `right_level` are `int64_t` loop variables but are used as indices into
`uint64_t` level-index arrays. GCC/Clang emit -Wsign-conversion warnings.

**File:** [cp_sig_combine.h](cp_sig_combine.h#L35)

**Recommendation:** Declare all level loop variables as `uint64_t` and guard the reverse
loop with a sentinel (e.g., loop while `target_level > 0`, decrement at the start, or use
`std::ptrdiff_t` consistently).

---

### L-3 · Inconsistent doc coverage in `cpsig.h`
The main `_f` variants have full Doxygen blocks; corresponding `_d` variants are marked only
`/** @brief */` with no parameter documentation. Consider either adding the same documentation
or directing readers to the `_f` variant with `@copydoc`.

**File:** [cpsig.h](cpsig.h)

---

### L-4 · `cppch.h` uses `#ifndef` guard; all other headers use `#pragma once`
Minor inconsistency: the precompiled-header uses a traditional ifndef guard while everything
else uses `#pragma once`.  Not harmful, but worth unifying.

**File:** [cppch.h](cppch.h#L22)

---

### L-5 · `BasisCache` default constructor should be `= default` — `log_sig_cache.h`
**Rule:** C.80 — use `= default` when requesting default semantics.

**File:** [log_sig_cache.h](log_sig_cache.h#L29)

```cpp
// ❌ Current
BasisCache() {}

// ✅ Fix
BasisCache() = default;
```

---

## Positive observations

The following design decisions are explicitly worth preserving:

- **Overflow-safe arithmetic** throughout (`power()`, `populate_level_index()`,
  `word_to_idx()`) — careful use of UINT64_MAX checks is exemplary.
- **`std::span`** used for the `Path` data view — avoids array decay (I.13 / R.14).
- **`std::floating_point` concept** on all numeric templates — clean use of C++20 concepts
  to document and constrain template parameters.
- **`spawn_batch_threads` exception aggregation** — propagates the first worker exception
  back to the caller correctly.
- **Disk-cache stream validation** in `SparseIntMatrix::deserialize` — size bounds are
  checked and `MAX_CACHE_VECTOR_SIZE` guards against corrupt-file amplification attacks.
- **`FORCE_INLINE` / `RESTRICT` macros** — properly guarded with `#ifdef _MSC_VER` and
  consistent names following ES.32/ES.33.
- Good separation of concerns: path types in `cp_path.h`, multi-threading in
  `multithreading.h`, cache in `log_sig_cache.h` / `disk_cache.h`.

---

## Issue summary

| ID  | Severity | File                      | Rule(s)          | Description                                              |
|-----|----------|---------------------------|------------------|----------------------------------------------------------|
| C-1 | Critical | `words.cpp`               | Source files     | `#pragma once` in `.cpp`                                 |
| C-2 | Critical | `cp_path_transforms.h`    | Source files     | No include guard                                         |
| C-3 | Critical | `cp_path.h`               | —                | Unbalanced `#pragma pack(push)` / no `pop`               |
| H-1 | High     | `log_sig_cache.h`         | E.6, E.7         | Stream open state not checked in `CacheFile::write/read` |
| H-2 | High     | `sparse.h`                | C.21             | `SparseIntMatrix` violates Rule of Five                  |
| H-3 | High     | `disk_cache.h`            | I.2              | Mutable globals `cache_dir`, `cache_folder_name`         |
| M-1 | Medium   | `sparse.h`                | C.9              | Public data members in `SparseIntMatrix`                 |
| M-2 | Medium   | `words.cpp`, `words.h`    | F.16             | `word` passed by value; non-const refs where unneeded    |
| M-3 | Medium   | `multithreading.h`        | ES.3             | `multi_threaded_batch_2/3/4` boilerplate duplication     |
| M-4 | Medium   | `macros.h`                | ES.31            | `SAFE_CALL` macro should be a template function          |
| M-5 | Medium   | `cp_log_signature.h`      | I.4, Enum.1      | `int method` should be a typed enum                      |
| M-6 | Medium   | `sparse.h`                | Per.14           | Per-row `unordered_map` allocation in `inverse()`        |
| M-7 | Medium   | `cp_path.h`               | C.132            | Unnecessary virtual destructor on `Path`                 |
| M-8 | Medium   | `cp_path.h`               | C.11, C.21       | Asymmetric copy semantics on `Path`                      |
| L-1 | Low      | `words.h`                 | ES.45            | Unnamed magic constant in `WordHash`/`PairHash`          |
| L-2 | Low      | `cp_sig_combine.h`        | ES.100           | Signed/unsigned mixing in level-loop variables           |
| L-3 | Low      | `cpsig.h`                 | —                | Incomplete doc on `_d` API variants                      |
| L-4 | Low      | `cppch.h`                 | Source files     | `#ifndef` guard vs `#pragma once` inconsistency          |
| L-5 | Low      | `log_sig_cache.h`         | C.80             | `BasisCache()` should be `= default`                     |
