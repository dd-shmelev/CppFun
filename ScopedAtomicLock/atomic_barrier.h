// atomic_barrier.h
#pragma once
#include <atomic>

struct atomic_barrier final : private std::atomic_flag {

	atomic_barrier() { clear(std::memory_order_release); }

	inline void lock() noexcept {
		while (test_and_set(std::memory_order_acq_rel));
	}

	inline bool try_lock() noexcept {
		return !test_and_set(std::memory_order_acq_rel);
	}

	inline void unlock() noexcept {
		clear(std::memory_order_release);
	}
};
