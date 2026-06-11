# Copilot instructions for this repository

# Project: C++Fun
 
## Overview
This solution is a collection of C++ learning test and demo projects.

Purpose
- Short: provide repository-specific guidance for GitHub Copilot so generated code follows the project's idioms, safety rules and performance practices.
- Place this file at `.github/copilot-instructions.md`.

Project summary
- Native C++ code (Visual Studio) that targets modern C++ (project uses features up to C++20).
- Hot code paths use manual performance optimizations (SIMD/AVX in assembly/C++) and careful threading (custom thread pool).
- Key modules: `ThreadPool/*`, performance helpers in `Stopwatch/*`, compute kernels in `AsmFunc/*`.

Coding rules (always apply)
- Language: prefer `C++17`. Set project to `__C/C++ > Language > C++ Language Standard__` = `__ISO C++17 Standard (/std:c++17)__`.
- Formatting: follow existing style: `#pragma once` in headers, `snake_case` or `camelCase` as already used; use `std::` types and RAII.
- Headers: prefer `<vector>`, `<deque>` and standard containers. Use `#include` of only what is required.
- Thread-safety:
  - Hold mutexes only for the minimum duration needed; prefer `unique_lock` or `lock_guard` as appropriate.
  - Use `std::deque` for task queues where `pop_front` is needed.
  - Wake workers with `condition_variable::notify_all()` after batch enqueue; avoid repeated `notify_one()` loops.
  - Never perform blocking I/O in worker threads (no `std::cout` / `ostringstream` inside tasks).
  - Catch and forward exceptions from worker tasks to `std::promise`/`std::future` — do not let exceptions escape worker threads.
  - When implementing shutdown semantics, provide both graceful drain and immediate discard options. On discard, set pending promises to an exception before clearing the queue.
- Performance:
  - Reserve vector/deque capacity before bulk pushes (`reserve`/`_chunks.reserve`).
  - Avoid per-task heap allocations in tight loops; capture plain ints or raw pointers for disjoint range writes.
  - Prefer `notify_all()` for bulk wake-ups; workers will re-check predicates and compete for tasks.
  - For numeric hot loops, prefer vectorization (AVX/Intrinsics) where appropriate. Keep memory writes to disjoint, cache‑aligned ranges to avoid false sharing.
- API and safety:
  - Thread-pool: `start(size_t)`, `stop(bool discard_pending = false)`, `submit(...)`, `submit_all(...)`, `get_chunks_info(...)`, `set_pfor_loop_chunks(...)`.
  - `submit`/`submit_all` must throw if called when pool is stopped.
  - Use `std::move` for movable callables and results to avoid copies.
  - Make thread-pool non-copyable and non-movable.
- Types & sizes:
  - Use 64-bit temporaries for index arithmetic when ranges may be large.
  - Validate inputs (e.g., `start_index <= end_index`, `step >= 1`, `n_threads >= 1`) and return early on invalid input.
- Diagnostics & logging:
  - If debug output is required from workers, accumulate messages in a lock-free buffer or return structured results and log on the main thread after futures complete.

Best practices for generated code
- Keep generated functions small and focused.
- Avoid introducing new global state.
- Follow the existing header guards / `#pragma once` pattern.
- Prefer `constexpr`/`inline` where appropriate for helpers.
- Use `std::pair`, `std::tuple`, or small `struct` return types for multi-value results instead of out-params where clear.

Visual Studio specific
- Recommended build flags:
  - Set `__C/C++ > Language > C++ Language Standard__` to `__ISO C++17 Standard (/std:c++17)__`.
  - Enable optimizations for release: set `__Optimization__` to `__/O2__`.
  - For vectorized code, enable `__Enable Enhanced Instruction Set__` to the appropriate level (e.g., `__AVX2__`), but only for files known to be safe.
- Editor settings: honor repository formatting (if `.clang-format` / `.editorconfig` is added, follow it).

Pull request checklist (Copilot should help author satisfy)
- Build succeeds (debug and release).
- No new warnings at /W4 (or project-equivalent).
- Threading invariants preserved; mutexes only used when necessary.
- No blocking I/O inside worker threads.
- Unit or integration test added for new behavior when meaningful.
- Benchmark or microbenchmark updated when performance-sensitive changes are made.

When in doubt
- Prefer correctness and safety over micro-optimizations.
- If a proposed change affects thread-safety or shutdown semantics, prefer conservative, well-documented implementations and include a short justification comment.

Examples and patterns to follow (brief)
- Forwarding exceptions to promises:
  - Wrap callable in a lambda that `try { p->set_value(func()); } catch (...) { p->set_exception(std::current_exception()); }`.
- Balanced chunks:
  - Compute `n_iterations = ((end - start) / step) + 1; n_chunks = min(n_iterations, n_threads); chunk_iterations = (n_iterations + n_chunks - 1) / n_chunks; chunk_size = chunk_iterations * step`.
- Bulk enqueue:
  - Build vector of wrappers and promises, lock once, move them into the queue, then `c.notify_all()`.

License / attribution
- Keep generated code compatible with the repository license. If code is influenced by third‑party sources, include attribution where required.

Contact / maintainers
- If Copilot is uncertain about threading or performance choices, prefer to add `// REVIEW:` comments and request human review in the PR.
