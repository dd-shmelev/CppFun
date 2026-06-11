---
name: prodanalyser-code-review
agent: agent
description: 'Code Review Checklist for CodeGen and ProdAnalyser'
---

# Code Review Checklist for CodeGen and ProdAnalyser

Use this checklist when reviewing C++ contributions to the CodeGen and ProdAnalyser projects. Focus on correctness, thread-safety, performance, and alignment with project conventions.

---

## Code Quality and Readability

- [ ] Is the code well-structured and easy to understand?
- [ ] Are variable, function, and class names self-explanatory? (prefer `snake_case` or `camelCase` consistently with existing code).
- [ ] Is there any redundant, dead, or commented-out code? (remove or move to examples).
- [ ] Are there any areas where code could be simplified or made more idiomatic (C++17)?
- [ ] Does the code avoid C-style casts? (use `reinterpret_cast`, `static_cast`, `const_cast` as appropriate).

## Documentation and Comments

- [ ] Are complex functions, classes, and thread-safety requirements properly documented?
- [ ] Is there sufficient inline commenting for non-obvious logic (especially threading and SIMD)?
- [ ] Are public APIs (thread pool, allocators, compute kernels) well documented with examples?
- [ ] Are any locking strategies, shutdown semantics, or memory invariants explained?

## Functionality and Correctness

- [ ] Does the code perform the intended function or solve the stated problem?
- [ ] Are all edge cases handled properly (empty ranges, step=1, n_threads >= 1)?
- [ ] Is error handling robust and informative (throw exceptions with descriptive messages)?
- [ ] Are test cases present and comprehensive (unit/integration for new public APIs)?
- [ ] For numeric code: are there tests verifying correctness of results (not just performance)?

## Thread-Safety & Concurrency (critical for C++Fun)

- [ ] Are mutexes and locks scoped tightly and held for minimum duration?
- [ ] Are `std::unique_lock` / `std::lock_guard` used correctly (RAII)?
- [ ] Does the code use `std::deque` for task queues where `pop_front` is needed?
- [ ] Are `condition_variable` predicates correct and checked after waking?
- [ ] Is `notify_all()` used instead of loops of `notify_one()` for bulk signaling?
- [ ] Are exceptions inside worker threads caught and forwarded to `std::promise` (not escaped)?
- [ ] Are there no blocking I/O operations (std::cout, ostringstream) inside worker tasks?
- [ ] Is the stopflag / shutdown logic correct? (graceful drain vs. immediate discard option).
- [ ] Are there any potential race conditions (shared state without synchronization)?
- [ ] Is the thread pool non-copyable and non-movable (deleted copy/move operators)?
- [ ] For new synchronization primitives, are they validated with thread sanitizers or stress tests?

## Memory Management & Safety

- [ ] Are raw pointers used only for low-level performance or array indexing? Prefer smart pointers otherwise.
- [ ] Is RAII followed consistently (files, locks, allocations)?
- [ ] Are there any potential memory leaks (especially with exceptions during construction)?
- [ ] For custom allocators, do they meet std::Allocator requirements (handle n > 1)?
- [ ] Is exception safety (strong/basic guarantee) provided where claimed?
- [ ] Are alignment assumptions documented (cache-line, SIMD)?

## Performance & Optimization

- [ ] Is the code optimized only where profiling has identified bottlenecks?
- [ ] Are vector/deque capacities reserved before bulk pushes?
- [ ] Are per-task heap allocations minimized in tight loops?
- [ ] For SIMD/AVX code: are memory writes to disjoint cache-aligned ranges (avoid false sharing)?
- [ ] Is loop unrolling justified and benchmarked if added?
- [ ] Are prefetch patterns documented if used?
- [ ] For numeric kernels: are results validated (correctness before speed)?

## Consistency and Style (per copilot-instructions.md)

- [ ] Is code consistent with project style? (C++17, `#pragma once`, `std::` types, RAII).
- [ ] Are includes minimal (only what's required)?
- [ ] Are magic numbers avoided or documented as named constants?
- [ ] Is spacing and indentation consistent with existing codebase?

## Assembly & SIMD (if applicable)

- [ ] Are assembly kernels well-commented (registers, offsets, unroll factor)?
- [ ] Do intrinsics use portable types (avoid `__int64`, prefer `std::int64_t`)?
- [ ] Is alignment guaranteed or asserted in debug builds?
- [ ] Are results validated against a reference C++17 implementation?
- [ ] Are special instructions (prefetch, non-temporal stores) justified by profiling?

## Testing and Benchmarking

- [ ] Are automated tests present and passing (debug & release builds)?
- [ ] For performance-sensitive changes: are microbenchmarks included and results reported?
- [ ] Is the code tested with thread sanitizer (TSAN) if it involves threading?
- [ ] For new thread-pool methods: are timeout/cancellation scenarios tested?
- [ ] Are edge cases (empty input, n_threads=1, large ranges) covered?

## Build and Warnings

- [ ] Does the code compile without warnings at /W4 (MSVC)?
- [ ] Is C++ standard explicitly set to C++17 (/std:c++17)?
- [ ] For vectorized code: is the appropriate ISA enabled only for that file?
- [ ] Are Visual Studio project settings correct (optimization, instruction set)?

## Blocking Issues (must-fix)

- [ ] No global mutable state without synchronization or clear scoping (thread-safety critical).
- [ ] No exceptions escaping worker threads; all must be forwarded to promises.
- [ ] No blocking I/O inside worker tasks.
- [ ] All public APIs must have documented thread-safety guarantees.
- [ ] No buffer overflows, use-after-free, or double-free in memory operations.

## Suggestions & Summary

- [ ] List any blocking issues that must be fixed before merge.
- [ ] Suggest non-blocking improvements (style, clarity, performance, tests).
- [ ] If changes affect threading or shutdown, request human review with `// REVIEW:` comment.
- [ ] Summarize overall impression and suggested next steps.

---

## Code Quality Sign-Off

Rate the overall code quality by marking ONE:

- `🟢 Great` — Code is robust, clean, thread-safe, and meets all standards.
- `🟡 Good` — Code is solid but has minor improvements recommended (non-blocking).
- `🔴 Not Good` — Code has significant issues (blocking, threading, correctness) that must be addressed.

---

## Quick Reference

- **Refer to**: `.github/instructions/prodanalyser-cpp-standards.instructions.md` and `.github/instructions/cpp-core-guidelines-brief.instructions.md)` for coding rules, thread-safety patterns, and performance guidelines.
- **Refer to**: `.github/skills/**/*.md` for repository skill areas and best practices.
- **Refer to**: `README.md` for contribution guidelines and contact for human review.