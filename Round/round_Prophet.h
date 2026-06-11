#pragma once

#include <cmath>

#define HALF 0.5
#define ALMOST_ONE 0.999999999
#define ALMOST_NONE 0.000000001

namespace prophet {
	inline double __round(double x, int n, double Z)
	{
		if (n == 0)
			return ((x >= 0.0) ? ::floor(x + Z) : -::floor(-x + Z));

		int i;
		if (n > 0)
		{
			for (i = 0; i < n; ++i) x *= 10.0;
			x = (x >= 0.0) ? ::floor(x + Z) : -::floor(-x + Z);
			for (i = 0; i < n; ++i) x *= 0.1;
		}
		else
		{
			for (n = -n, i = 0; i < n; ++i) x *= 0.1;
			x = (x >= 0.0) ? ::floor(x + Z) : -::floor(-x + Z);
			for (i = 0; i < n; ++i) x *= 10.0;
		}
		return x;
	}

	inline double _round_up(double x, double n)
	{
		return __round(x, (int)n, ALMOST_ONE);
	}

	inline double _round_up(double x, int n)
	{
		return __round(x, n, ALMOST_ONE);
	}

	inline double _round_near(double x, double n)
	{
		return __round(x, (int)n, HALF);
	}

	inline double _round_near(double x, int n)
	{
		return __round(x, n, HALF);
	}

	inline double _round_down(double x, double n)
	{
		return __round(x, (int)n, ALMOST_NONE);
	}

	inline double _round_down(double x, int n)
	{
		return __round(x, n, ALMOST_NONE);
	}

	inline double _round(double x) { return __round(x, 0, HALF); }
}
