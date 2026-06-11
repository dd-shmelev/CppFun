// boost_stopwatch.h
#pragma once
#include <boost/chrono/process_cpu_clocks.hpp>
#include <boost/chrono/thread_clock.hpp>
#include <atomic>

#pragma push_macro("INLINE")

#ifdef _MSC_VER
#define INLINE __forceinline
#else
#define INLINE inline __attribute__((always_inline))
#endif


//See also https://www.boost.org/doc/libs/1_88_0/doc/html/chrono/reference.html#chrono.reference.other_clocks
//Boost includes a set of extra clocks :
//- process_real_cpu_clock, captures wall clock CPU time spent by the current process.
//- process_user_cpu_clock, captures user-CPU time spent by the current process.
//- process_system_cpu_clock, captures system-CPU time spent by the current process. A tuple-like class process_cpu_clock, that captures real, user - CPU, and system - CPU process times together.
//- A thread_clock thread steady clock giving the time spent by the current thread(when supported by a platform).


namespace dds {

	class stopwatch {
	public:
		using clock = boost::chrono::process_cpu_clock;
		using duration = typename clock::duration;
		using rep = typename clock::duration::rep;

		INLINE stopwatch() noexcept { reset(); }
		INLINE stopwatch(const stopwatch& arg) = default;
		INLINE stopwatch(stopwatch&& arg) = default;
		INLINE stopwatch& operator=(const stopwatch& arg) = default;
		INLINE stopwatch& operator=(stopwatch&& arg) = default;
		INLINE virtual ~stopwatch() noexcept {}

		INLINE void reset() noexcept {
			starting_point = clock::now();
			barrier.store(1, std::memory_order_release);
		}

		INLINE typename duration elapsed() const noexcept {
			// see https://preshing.com/20140709/the-purpose-of-memory_order_consume-in-cpp11/
			int n [[maybe_unused]] = barrier.load(std::memory_order_acquire);
			return clock::now() - starting_point;
		}

		template <typename Callable, typename... Args>
		INLINE auto measure_func_exec_time(Callable&& func, Args... args) {
			reset();
			func(std::forward<Args>(args)...);
			return elapsed();
		}

		template <typename Callable, typename... Args>
		INLINE auto measure_func_exec_time(int n_repeats, Callable&& func, Args... args) {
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
		boost::chrono::time_point<clock> starting_point;

		std::atomic<int> barrier;

	};


	// Conversion functions

	namespace {
		template <typename _Rep, typename _Period, typename _Duration>
		INLINE static _Rep period(const _Duration d) noexcept {
			return std::chrono::duration<_Rep, _Period>{ d }.count();
		}
	}

	template <typename _Rep = stopwatch::rep, typename _Duration = stopwatch::duration >
	INLINE _Rep ns(const _Duration d) noexcept {
		return period<_Rep, std::chrono::nanoseconds::period, _Duration>(d);
	}

	template <typename _Rep = float, typename _Duration = stopwatch::duration >
	INLINE _Rep us(const _Duration d) noexcept {
		return period<_Rep, std::chrono::microseconds::period, _Duration>(d);
	}

	template <typename _Rep = float, typename _Duration = stopwatch::duration >
	INLINE _Rep ms(const _Duration d) noexcept {
		return period<_Rep, std::chrono::milliseconds::period, _Duration>(d);
	}

	template <typename _Rep = float, typename _Duration = stopwatch::duration >
	INLINE _Rep s(const _Duration d) noexcept {
		return period<_Rep, std::chrono::seconds::period, _Duration>(d);
	}

	template <typename _Rep = float, typename _Duration = stopwatch::duration >
	INLINE _Rep m(const _Duration d) noexcept {
		return period<_Rep, std::chrono::minutes::period, _Duration>(d);
	}

	template <typename _Rep = float, typename _Duration = stopwatch::duration >
	INLINE _Rep h(const _Duration d) noexcept {
		return period<_Rep, std::chrono::hours::period, _Duration>(d);
	}

}

#undef INLINE
#pragma pop_macro("INLINE")
