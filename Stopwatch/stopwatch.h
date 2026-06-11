/*
Copyright 2025 Dmitry D Shmelev

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

	http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
*/

// stopwatch.h

#pragma once
#include <chrono>
#include <atomic>

#pragma push_macro("INLINE")

#ifdef _MSC_VER
	#define INLINE __forceinline
#else
	#define INLINE inline __attribute__((always_inline))
#endif


namespace microbenchmarking {

	template <typename _Clock = std::chrono::steady_clock>
	class stopwatch {
	public:
		using clock = _Clock; //std::chrono::high_resolution_clock; or boost::chrono::process_cpu_clock;
		using duration = typename clock::duration;
		using time_point = typename clock::time_point;

		INLINE stopwatch() noexcept { reset(); }
		INLINE stopwatch(const stopwatch& arg) = default;
		INLINE stopwatch(stopwatch&& arg) = default;
		INLINE stopwatch& operator=(const stopwatch& arg) = default;
		INLINE stopwatch& operator=(stopwatch&& arg) = default;
		INLINE virtual ~stopwatch() noexcept {}

		INLINE void reset() noexcept {
			starting_point.store(clock::now(), std::memory_order_release);
		}

		INLINE typename duration elapsed() const noexcept {
			// see https://preshing.com/20140709/the-purpose-of-memory_order_consume-in-cpp11/
			const auto sp = starting_point.load(std::memory_order_acquire);
			return clock::now() - sp;
		}

		template <typename Callable, typename... Args>
		INLINE duration measure_func_exec_time(Callable&& func, Args... args) {
			reset();
			func(std::forward<Args>(args)...);
			return elapsed();
		}

		template <typename Callable, typename... Args>
		INLINE duration measure_func_exec_time(int n_repeats, Callable&& func, Args... args) {
			// n_repeats is the number of times to repeat the function call
			// if n_repeats == 0, it will just call the function once and return the elapsed time
			// if n_repeats == 1, it will do a warm-up call first, then call the function once and return the elapsed time for the last call
			// if n_repeats >= 2, it will do a warm-up call first, then call the function n_repeats times and return the best elapsed time
			if (n_repeats > 0)
				func(std::forward<Args>(args)...); // do a warmup call first
			else
				n_repeats = 1;

			auto best_dur = duration::max();
			for (int i = 0; i < n_repeats; ++i) {
				reset();
				func(std::forward<Args>(args)...);
				auto dur = elapsed();
				if (dur < best_dur)
					best_dur = dur;
			}
			return best_dur;
		}

	protected:
		std::atomic <time_point> starting_point;

	};

}

#undef INLINE
#pragma pop_macro("INLINE")
