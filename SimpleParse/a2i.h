#pragma once

#include <cstdint>

inline uint64_t a2u64(const char*& p, uint64_t val = 0) noexcept {
	for (char c; (c = *p ^ '0') <= 9; ++p) val = val * 10 + c;
	return val;
}

inline int a2i(const char*& p) noexcept {
	int val = 0;
	for (char c; (c = *p ^ '0') <= 9; ++p) val = val * 10 + c;
	return val;
}
