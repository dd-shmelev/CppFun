#pragma once

#include <cassert>
#include <cstring>
#include <unordered_map>

struct cstring_equal
{
	bool operator()(const char* s1, const char* s2) const
	{
		assert(s1);
		assert(s2);

		if (s1 == s2)
			return true;

		while (*s1)
		{
			if (*s1++ ^ *s2++)
				return false;
		}

		if (*s2)
			return false;
		return true;
	}
};

class cstring_hash_compare
{
public:
	// parameters for hash table
	enum
	{
		bucket_size = 4,    // 0 < bucket_size
		min_buckets = 8     // min_buckets = 2 ^^ N, 0 < N
	};

	cstring_hash_compare() {}

	size_t operator()(const char* _keyval) const {
		auto s = reinterpret_cast<const unsigned char*>(_keyval);
		size_t hash = 5381;
		int c = *s++;
		while (c)
		{
			hash = ((hash << 5) + hash) + c;
			c = *s++;
		}
		return hash;
	}
};

using cstring_cstring_map = const std::unordered_map<const char*, const char*, cstring_hash_compare, cstring_equal>;

