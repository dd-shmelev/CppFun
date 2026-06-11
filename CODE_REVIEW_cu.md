# Code Review — `src/CE/test/siglib/cusig`

**Reviewer:** GitHub Copilot  
**Date:** 2026-04-15  
**Standard:** C++17 / CUDA, internal C++ Core Guidelines (cpp-core-guidelines-brief.instructions.md)

---

## Summary

The `cusig` library is the CUDA counterpart to `cpsig`, providing GPU-accelerated path
signatures via a clean C API.  The device code is well-structured, the `CudaBuf<T>` RAII
wrapper is correct, and kernel launches are properly followed by `check_cuda_kernel_launch()`.
The findings below cover both general C++ issues (several of which mirror `cpsig` findings)
and CUDA-specific concerns.

---

## Critical

### C-1 · Hardcoded warp stride `32` diverges from launch configuration — `cu_path_transforms.cu`
The kernel strides all loops by the literal constant `32` instead of `blockDim.x`:

```cpp
// ❌ Current — kernel body
for (uint64_t i = thread_id; i < path_size; i += 32)
```

The host launches with exactly `32U` threads per block today, so this happens to be correct.
But the launch configuration and the stride are not coupled: changing one without changing the
other silently produces incorrect output.

**Fix:** Replace the magic constant with `blockDim.x` inside the kernel, or define it as a
`constexpr` compile-time block size and pass it as a template parameter so a mismatch is a
compile error.

```cpp
// ✅ Option A — use blockDim.x
for (uint64_t i = thread_id; i < path_size; i += blockDim.x)

// ✅ Option B — compile-time constant bound to launch config
constexpr unsigned int kPathTransformBlockSize = 32u;
// ... launch
transform_path_internal_<<<batch_size, kPathTransformBlockSize>>>(...)
// ... kernel
for (uint64_t i = thread_id; i < path_size; i += kPathTransformBlockSize)
```

---

### C-2 · `std::getenv` result used without null check — `cu_log_sig_cache.h`
**Rule:** ES.65 — don't dereference an invalid pointer.  On macOS and Linux the fallback
cache-directory path wraps `std::getenv("HOME")` in `std::string(...)` without checking for
`nullptr`.  If `$HOME` is unset (container environments, CI runners), this is undefined
behaviour.

**File:** [cu_log_sig_cache.h](cu_log_sig_cache.h#L540)

```cpp
// ❌ Current
std::string dir_str = std::string(std::getenv("HOME")) + "/Library/Caches";

// ✅ Fix
const char* home = std::getenv("HOME");
if (!home)
    throw default_cache_dir_error("$HOME is not set; cannot determine default cache directory.");
std::string dir_str = std::string(home) + "/Library/Caches";
```

The same pattern applies to the Linux `~/.cache` path.

---

### C-3 · `cu_word_to_idx` missing overflow protection — `cu_log_sig_cache.h`
The cpsig counterpart (`word_to_idx` in `words.cpp`) guards every multiplication against
`UINT64_MAX / dimension`.  The cusig version omits these checks, producing silent wraparound
on high dimensions or long words.

**File:** [cu_log_sig_cache.h](cu_log_sig_cache.h#L110)

```cpp
// ❌ Current — no overflow guard
inline uint64_t cu_word_to_idx(cu_word w, uint64_t dimension) {
    if (!w.size()) return 0;
    uint64_t idx = 0;
    for (uint64_t i : w) {
        idx = idx * dimension + (i + 1);  // can silently overflow
    }
    return idx;
}

// ✅ Fix — mirror cpsig's guards
inline uint64_t cu_word_to_idx(const cu_word& w, uint64_t dimension) {
    uint64_t idx = 0;
    for (uint64_t i : w) {
        if (dimension != 0 && idx > UINT64_MAX / dimension)
            throw std::overflow_error("cu_word_to_idx: index overflow");
        const uint64_t mul = idx * dimension;
        const uint64_t add = i + 1;
        if (mul > UINT64_MAX - add)
            throw std::overflow_error("cu_word_to_idx: index overflow");
        idx = mul + add;
    }
    return idx;
}
```

---

## High

### H-1 · `CuCacheFile::write()` and `read()` do not check stream state — `cu_log_sig_cache.h`
**Rule:** E.6 / E.7.  Identical to finding H-1 in the cpsig review.  The `std::ofstream` /
`std::ifstream` constructors can fail silently; all subsequent I/O then produces garbage or no
data without any exception being thrown.

**File:** [cu_log_sig_cache.h](cu_log_sig_cache.h#L578)

```cpp
// ❌ Current
void write(...) const {
    std::ofstream out(file_path_, std::ios::binary);
    out.write(...);  // stream may be bad
}

// ✅ Fix: check after open
std::ofstream out(file_path_, std::ios::binary);
if (!out)
    throw std::filesystem::filesystem_error(
        "Failed to open CUDA cache file for writing", file_path_,
        std::make_error_code(std::errc::io_error));
```

---

### H-2 · Exceptions caught by non-`const` reference — `cu_macros.h`, `cupch.h`
**Rule:** E.15 — catch by `const` reference.  Both `CUSIG_SAFE_CALL` (in `cu_macros.h`) and
`CUDA_CHECK` call sites (in `cupch.h`) catch standard exceptions by *mutable* reference.
While not a correctness bug, it misleads readers into thinking the catch block might modify
the exception object, and is non-idiomatic.

**File:** [cu_macros.h](cu_macros.h#L38)

```cpp
// ❌ Current
catch (std::bad_alloc&)
catch (std::invalid_argument& e)

// ✅ Fix
catch (const std::bad_alloc&)
catch (const std::invalid_argument& e)
```

---

### H-3 · `CUDALogSigWorkspace` static-global with destructor calls `cudaFree` — `cu_log_signature.cu`
**Rule:** C.36 — destructors must not fail; more specifically, calling CUDA runtime functions
after the CUDA driver has been unloaded (which happens at program exit, potentially before
C++ static destructors run) is undefined behaviour.

The pattern `static CUDALogSigWorkspace g_workspace` inside a `.cu` translation unit means
the destructor may call `cudaFree` on an already-destroyed CUDA context.  CUDA's own
documentation recommends not calling `cudaFree` in static destructors.

**Recommendation:** Convert `g_workspace` to a heap-allocated singleton managed by
`explicit` `initialize` / `destroy` functions that are called from the cusig library's
`clear_cache` path, which already exists as `free_cuda_log_sig_workspace_()`.  Alternatively,
use a `std::unique_ptr` with a custom deleter that checks `cudaGetLastError` for
`cudaErrorCudartUnloading` before freeing.

---

### H-4 · `CuSparseIntMatrix` violates the Rule of Five — `cu_log_sig_cache.h`
**Rule:** C.21.  `CuSparseIntMatrix` defines no copy/move/destructor at all, relying entirely
on the compiler-generated ones.  This is acceptable only if all operations are used
consistently.  However, the `upload_csr_to_gpu_` function passes `CuSparseIntMatrix` by
value to the helper `upload_sparse_matrix_`, which can trigger expensive deep copies of the
`std::vector<std::vector<CuEntry>>` rows.  Additionally, public `n`, `m`, `rows` violate C.9 
(same as cpsig finding M-1).

**Recommendation:** Follow the same Rule-of-Five improvements recommended for `SparseIntMatrix`
in the cpsig review; move-construct/assign rather than copy where the lifetime model permits.

---

## Medium

### M-1 · `cu_log_sig_cache.h` duplicates cpsig's Lyndon word and sparse matrix utilities
**Rule:** ES.3 — don't repeat yourself.  The following types and functions are copy-pasted
from `cpsig` with `Cu` prefixes:
- `cu_word` / `CuWordHash` / `CuPairHash` ← `word` / `WordHash` / `PairHash`
- `CuSparseIntMatrix` / `CuEntry` ← `SparseIntMatrix` / `Entry`
- `cu_is_lyndon`, `cu_all_lyndon_words*`, `cu_word_to_idx`, `cu_all_lyndon_idx`,
  `cu_longest_lyndon_suffix_`, `cu_concatenate_idx`, `cu_lyndon_proj_matrix`

This means any bug fix (e.g., the overflow issue C-3 above) must be applied in two places.

**Recommendation:** Extract the shared host-side types and algorithms into `shared/` (where
`errors.h` and `branched_cache.h` already live), and `#include` them from both `cpsig` and
`cusig`.  CUDA host code can call ordinary C++ functions compiled into the `.cu` TU.

---

### M-2 · `CUSIG_SAFE_CALL` extracts CUDA return code by string parsing — `cu_macros.h`
**Rule:** E.14 — use purpose-designed types as exceptions. The macro detects CUDA errors by
scanning the `std::runtime_error` message for the substring `"CUDA Error ("` and parsing the
integer out of it.  This is brittle: any change to the error-string format in `cupch.h`
silently breaks the code mapping.

**Recommendation:** Introduce a lightweight `CudaRuntimeError` exception that carries the
`cudaError_t` code directly — analogous to `coded_runtime_error` which carries `.code`:

```cpp
struct CudaRuntimeError : public std::runtime_error {
    cudaError_t cuda_code;
    explicit CudaRuntimeError(cudaError_t c)
        : std::runtime_error(std::string("CUDA Error (") +
                             std::to_string(static_cast<int>(c)) + "): " +
                             cudaGetErrorString(c)),
          cuda_code(c) {}
};
```

Replace `throw std::runtime_error("CUDA Error (...)")` in `CUDA_CHECK` with
`throw CudaRuntimeError(err)`.  Then `CUSIG_SAFE_CALL` catches it directly:

```cpp
catch (const CudaRuntimeError& e) {
    std::cerr << e.what();
    return 100000 + static_cast<int>(e.cuda_code);
}
```

---

### M-3 · `CUSIG_SAFE_CALL` macro should be a template function — `cu_macros.h`
**Rule:** ES.31.  Same finding as M-4 in the cpsig review.  The macro can be replaced with a
`template<typename F> int cusig_safe_call(F&&) noexcept` function.

---

### M-4 · `cu_utils.h` `host_sig_length` throws on overflow; cpsig's returns 0 — inconsistency
The overflow contract between the two libraries differs:
- `cu_utils.h`: `host_sig_length` throws `std::overflow_error` on overflow
- `cp_utils.cpp`: `sig_length` returns `0` on overflow

Call sites in `cusig` may assume the return value is always valid since exceptions are
propagated out of `CUSIG_SAFE_CALL`, but any shared caller of both APIs faces a divergent
contract.  Agree on one semantics (preferably throwing, which is clearer) and apply it
consistently.

---

### M-5 · `cu_word` and many Lyndon helpers accept `cu_word` by value — `cu_log_sig_cache.h`
**Rule:** F.16.  Analogous to cpsig finding M-2.  `cu_word` is a `std::vector<uint64_t>`.
Several functions take it by value, incurring heap allocation per call:

```cpp
// ❌ Current
inline bool cu_is_lyndon(cu_word w);
inline cu_word cu_longest_lyndon_suffix_(cu_word w, ...);
inline uint64_t cu_word_to_idx(cu_word w, uint64_t dimension);

// ✅ Fix
inline bool cu_is_lyndon(const cu_word& w);
inline cu_word cu_longest_lyndon_suffix_(const cu_word& w, ...);
inline uint64_t cu_word_to_idx(const cu_word& w, uint64_t dimension);
```

Also, the range-for in `cu_all_lyndon_idx` copies each word:
```cpp
// ❌ Current
for (cu_word w : words)
// ✅ Fix
for (const auto& w : words)
```

---

### M-6 · `cusig.h` does not export symbols on GCC/Linux — `cusig.h`
**Rule:** I.1 — make interfaces explicit.  The `cpsig.h` counterpart correctly defines
`CPSIG_API` as `__attribute__((visibility("default")))` for GCC.  The `cusig.h` definition
produces an empty macro for all non-Windows platforms:

```cpp
// ❌ Current (Linux / GCC)
#else
#define CUSIG_API   // empty — symbols use default visibility of build flags
#endif
```

If the library is built with `-fvisibility=hidden` (common for shared libraries), no `cusig`
symbols will be exported on Linux.

```cpp
// ✅ Fix — mirror cpsig.h
#ifdef CUSIG_EXPORTS
    #if defined(_WIN32)
        #define CUSIG_API __declspec(dllexport)
    #elif defined(__GNUC__)
        #define CUSIG_API __attribute__((visibility("default")))
    #else
        #define CUSIG_API
    #endif
#else
    #if defined(_WIN32)
        #define CUSIG_API __declspec(dllimport)
    #elif defined(__GNUC__)
        #define CUSIG_API
    #else
        #define CUSIG_API
    #endif
#endif
```

---

### M-7 · `inline` functions in `cu_log_sig_cache.h` are very large
**Rule:** F.5 — mark small, time-critical functions `inline`; large functions should not be
`inline`.  Functions such as `prepare_log_sig_cuda_` (~100 lines), `upload_sparse_matrix_`
(~40 lines), and `cu_lyndon_proj_matrix` (~50 lines) are all `inline` in a header.  This
causes code bloat in every `.cu` TU that includes `cu_log_sig_cache.h` and increases
incremental build times.  These should be moved to a new `cu_log_sig_cache.cpp` file with
only their declarations (or the helper `prepare_*` declarations) left in the header.

---

### M-8 · Magic constant `0x9e3779b97f4a7c15ULL` unnamed — `cu_log_sig_cache.h`
**Rule:** ES.45.  Same as cpsig finding L-1.  `CuWordHash` and `CuPairHash` both use the
Fibonacci hash constant without naming it.

```cpp
// ✅ Fix
static constexpr std::size_t kFibHashConst = 0x9e3779b97f4a7c15ULL;
```

---

## Low / Style

### L-1 · `cupch.h` uses `#ifndef` guard; all other headers use `#pragma once`
Minor inconsistency — analogous to cpsig finding L-4.

**File:** [cupch.h](cupch.h#L22)

---

### L-2 · `get_a_b`, `get_a`, `get_b` each recompute `twelth` — `cu_sig_kernel.cu`
**Rule:** Per.11.  The constant `static_cast<T>(1.) / 12` is recomputed three times.  It
should be `constexpr` or computed once before the call sites.

```cpp
// ✅ Replace inline computation with device constant
template<typename T>
__device__ __forceinline__ constexpr T d_twelth() { return static_cast<T>(1.0 / 12.0); }
```

---

### L-3 · `sig_combine_kernel` recomputes `level_index` on thread 0 each launch — `cu_sig_combine.cu`
The `sig_combine_kernel` has thread 0 fill the shared-memory `level_index` at the start of
every kernel invocation.  For repeated calls with the same `(dimension, degree)`, this is
wasted work.  Pre-computing `level_index` on the host and uploading it to device memory
(as is done in `cu_log_sig_cache.h` for the log-sig case) would be more efficient.

---

### L-4 · Inconsistent doc coverage on `_d` variants — `cusig.h`
Same as cpsig finding L-3: `_d` variants are marked `/** @brief */` with no parameter
documentation.

---

### L-5 · `[[nodiscard]]` not applied to C API error-returning functions
All exported `cusig` functions return an `int` error code.  None are marked `[[nodiscard]]`,
so callers can silently ignore failures.

```cpp
// ✅ Add to every exported function in cusig.h
[[nodiscard]] CUSIG_API int signature_cuda_f(...) noexcept;
```

---

## Positive observations

- **`CudaBuf<T>`** is an excellent RAII device-buffer wrapper with correct Rule of Five
  implementation: copy deleted, move and destructor correctly implemented.
- **`CUDA_CHECK` macro** is concise, throws `std::runtime_error` with the error string, and
  keeps error handling at the call site.
- **`check_cuda_kernel_launch()`** is called consistently after every kernel launch,
  preventing silent kernel errors.
- **`myAtomicAdd<double>` CAS fallback** for pre-Pascal GPUs is correct: the `atomicAdd`
  load-then-CAS pattern with bit-level comparison avoids an infinite NaN loop.
- **`CUDALogSigCache` move constructor** explicitly nulls old pointers and preserves the
  correct invariants for the destructor.
- **Anti-diagonal sweep** in `cu_sig_kernel.cu` avoids materialising the full PDE grid;
  the three-diagonal buffer approach is memory-efficient and cache-friendly.
- Security-aware deserialization: `kCuMaxCacheVectorSize` bound and
  `cu_check_stream_has_bytes_` checks mirror the cpsig approach correctly.

---

## Issue summary

| ID  | Severity | File                        | Rule(s)         | Description                                                  |
|-----|----------|-----------------------------|-----------------|--------------------------------------------------------------|
| C-1 | Critical | `cu_path_transforms.cu`     | —               | Hardcoded stride `32` decoupled from launch block size       |
| C-2 | Critical | `cu_log_sig_cache.h`        | ES.65           | `std::getenv` result used without null check (UB on missing $HOME) |
| C-3 | Critical | `cu_log_sig_cache.h`        | ES.103          | `cu_word_to_idx` missing overflow protection vs. cpsig       |
| H-1 | High     | `cu_log_sig_cache.h`        | E.6, E.7        | `CuCacheFile::write`/`read` do not check stream open state   |
| H-2 | High     | `cu_macros.h`               | E.15            | Exceptions caught by non-`const` reference                   |
| H-3 | High     | `cu_log_signature.cu`       | C.36            | `CUDALogSigWorkspace` static-global calls `cudaFree` in destructor after CUDA teardown |
| H-4 | High     | `cu_log_sig_cache.h`        | C.21, C.9       | `CuSparseIntMatrix` violates Rule of Five; public data members |
| M-1 | Medium   | `cu_log_sig_cache.h`        | ES.3            | Duplicates cpsig Lyndon + sparse-matrix utilities wholesale  |
| M-2 | Medium   | `cu_macros.h`               | E.14            | CUDA error code extracted by string-parsing rather than typed exception |
| M-3 | Medium   | `cu_macros.h`               | ES.31           | `CUSIG_SAFE_CALL` macro should be a template function        |
| M-4 | Medium   | `cu_utils.h`                | I.1             | `host_sig_length` overflow contract differs from `cpsig::sig_length` |
| M-5 | Medium   | `cu_log_sig_cache.h`        | F.16            | `cu_word` passed by value; non-const refs where unneeded     |
| M-6 | Medium   | `cusig.h`                   | I.1             | Missing GCC visibility attribute for Linux builds            |
| M-7 | Medium   | `cu_log_sig_cache.h`        | F.5             | Large `inline` helper functions should move to a `.cpp` file |
| M-8 | Medium   | `cu_log_sig_cache.h`        | ES.45           | Unnamed Fibonacci hash constant `0x9e3779b97f4a7c15ULL`      |
| L-1 | Low      | `cupch.h`                   | Source files    | `#ifndef` guard vs. `#pragma once` inconsistency             |
| L-2 | Low      | `cu_sig_kernel.cu`          | Per.11          | `1.0/12.0` recomputed in three separate device functions     |
| L-3 | Low      | `cu_sig_combine.cu`         | Per.11          | `level_index` recomputed in shared memory on every kernel call |
| L-4 | Low      | `cusig.h`                   | —               | Incomplete doc on `_d` API variants                          |
| L-5 | Low      | `cusig.h`                   | —               | `[[nodiscard]]` missing on all error-code-returning functions |
