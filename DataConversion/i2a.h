#pragma once

#include <cassert>

namespace conv_func_data {
	extern const char* i2aData;
}

template <typename INT_T>
char* i2a(INT_T value, char* buffer, size_t bufferSz) {
	static_assert(std::is_integral<INT_T>::value, "Integral type required.");
	static_assert(std::is_signed<INT_T>::value, "Signed type required.");
	assert(bufferSz >= std::numeric_limits<INT_T>::digits10 + (std::is_signed<INT_T>::value) ? 3 : 2); // Buffer is too small
	bool isNegative = false;
	if (value < 0) {
		isNegative = true;
		value = -value;
	}
	auto p2 = reinterpret_cast<__int16*>(buffer + bufferSz - 1);
	*(buffer + bufferSz - 1) = '\0';
	while (value >= 100) {
		*--p2 = *(reinterpret_cast<const __int16*>(conv_func_data::i2aData) + (value % 100));
		value /= 100;
	}
	if (value < 10) {
		auto p1 = reinterpret_cast<char*>(p2);
		*--p1 = static_cast<char>('0' + value);
		if (isNegative)
			*--p1 = '-';
		return p1;
	}
	*--p2 = *(reinterpret_cast<const __int16*>(conv_func_data::i2aData) + value);
	if (isNegative) {
		auto p1 = reinterpret_cast<char*>(p2);
		*--p1 = '-';
		return p1;
	}
	return reinterpret_cast<char*>(p2);
}

template <typename UINT_T>
char* u2a(UINT_T value, char* buffer, size_t bufferSz) {
	static_assert(std::is_integral<UINT_T>::value, "Integral type required.");
	static_assert(std::is_unsigned<UINT_T>::value, "Unsigned type required.");
	assert(bufferSz >= std::numeric_limits<UINT_T>::digits10 + 2); // Buffer is too small
	auto p2 = reinterpret_cast<__int16*>(buffer + bufferSz - 1);
	*(buffer + bufferSz - 1) = '\0';
	while (value >= 100) {
		*--p2 = *(reinterpret_cast<const __int16*>(conv_func_data::i2aData) + (value % 100));
		value /= 100;
	}
	if (value < 10) {
		auto p1 = reinterpret_cast<char*>(p2);
		*--p1 = static_cast<char>('0' + value);
		return p1;
	}
	*--p2 = *(reinterpret_cast<const __int16*>(conv_func_data::i2aData) + value);
	return reinterpret_cast<char*>(p2);
}
