#pragma once

#include "a2i.h"

namespace conv_func_data {
	extern const double a2fData[];
}

bool a2f(const char* str, double& d) noexcept {
	// optional: skip leading whitespace characters
	//while (iswspace(*str))
	//  ++str;

	bool isNegative = false;
	if (*str == '-') {
		isNegative = true;
		++str;
	}

	uint64_t val = a2u64(str);
	int expOffs = 0;
	if (*str == '.') {
		char const* fracs = ++str;
		val = a2u64(str, val);
		expOffs = static_cast<int>(fracs - str);
	}

	if ((*str | ('E' ^ 'e')) == 'e') {
		++str;
		if (*str == '-') {
			expOffs -= a2i(++str);
			if (expOffs < -308)
				return false;
		}
		else {
			if (*str == '+')
				++str;
			expOffs += a2i(str);
			if (expOffs > 308)
				return false;
		}
	}

	// optional: skip trailing whitespace characters
	//while (iswspace(*str))
	//  ++str;

	if (*str != '\0')
		return false;

	if (expOffs < 0)
		d = isNegative ? val / -conv_func_data::a2fData[-expOffs] : val / conv_func_data::a2fData[-expOffs];
	else
		d = isNegative ? val * -conv_func_data::a2fData[expOffs] : val * conv_func_data::a2fData[expOffs];

	if (!std::isfinite(d))
		return false;
	return true;
}
