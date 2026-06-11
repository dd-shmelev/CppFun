# Repository skills & areas of expertise

This file documents the primary skills, technologies and conventions expected when contributing to this repository.

## Core languages & standards
- C++ (primary) — Prefer modern idioms (C++17).  
- x86-64 assembly (hand-optimized AVX/AVX2 kernels).

## Concurrency & parallelism
- Threading: `std::thread`, `std::mutex`, `std::unique_lock`, `std::lock_guard`, `std::condition_variable`.  
- Synchronization: `std::atomic` for flags; minimize lock scope; avoid false sharing.  
- Thread-pool design: work queue with `std::deque`, promise/future forwarding, `submit`/`submit_all` APIs, graceful shutdown with optional discard of pending tasks.  
- Best practices:
  - Do not perform blocking I/O (`std::cout`, `ostringstream`) inside worker tasks.
  - Use `c.notify_all()` after batch enqueues instead of looping `notify_one()`.
  - Forward task exceptions to `std::promise` so futures complete with errors.

## Performance engineering
- Vectorization: AVX/AVX2 intrinsics and assembly kernels for hot loops.  
- Memory: reserve container capacity (`reserve()`), write to disjoint/cache-aligned ranges, avoid per-task heap allocations.  
- Loop partitioning: balanced chunking for `pfor` style workloads (ceiling division for chunk size).  
- Profiling: use microbenchmarks (existing `Stopwatch`) and external profilers (ETW / PerfView / VTune) to verify hotspots before optimizing.

## API & library usage
- Containers: `std::vector`, `std::deque`, `std::pair`, `std::tuple`.  
- Tasking: `std::function`, `std::packaged_task`, `std::promise`, `std::future`.  
- Move semantics: prefer `std::move` for callables and results to avoid copies.

## Tooling & environment
- Primary IDE: Visual Studio (solution uses MSVC toolchain).  
- Project standard: set C++ language to `ISO C++17 (/std:c++17)`.  
- Build: ensure release optimizations (`/O2`) for performance testing.  
- Optional: enable appropriate enhanced instruction set per file (e.g., AVX2) only when safe.

## Safety & correctness
- Input validation: always validate indices and steps (`start_index <= end_index`, `step >= 1`, `n_threads >= 1`).  
- Use 64‑bit temporaries for index arithmetic when ranges may be large.  
- Make thread-pool classes non-copyable and non-movable.  
- Catch exceptions in worker threads and forward to promises; do not let exceptions escape.

## Contributing tips
- Keep tasks small and self-contained; prefer returning results and logging on the main thread.  
- Reserve containers before bulk work.  
- When adding or changing threading/shutdown semantics, add comments and tests; prefer conservative changes.  
- For performance-sensitive changes, include microbenchmark results and a short explanation of the expected improvement.

## When to ask for review
- Any change that affects thread-safety, shutdown, or exception behavior.  
- Vectorized or assembly kernels that change numeric results or require alignment guarantees.  
- Changes that affect public APIs in `PForThreadPool`, `thread_safe_queue`, or chunking logic.

## Contact / maintainers
- Leave `// REVIEW:` comments in PRs where subtle concurrency or performance assumptions are made and request human review.

## License / attribution
- Keep changes compatible with the repository license and add attribution when reusing third-party algorithms.
