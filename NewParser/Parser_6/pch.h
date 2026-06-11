#pragma once


#if (defined(_WIN32) and !defined(_WIN64))
#pragma warning( push )
#pragma warning( disable : 4308 )
#endif

#include <boost/parser/parser.hpp>

#if (defined(_WIN32) and !defined(_WIN64))
#pragma warning( pop )
#endif

#include <boost/parser/detail/text/algorithm.hpp>
#include <boost/parser/transcode_view.hpp>

#include <functional>
#include <iomanip>
#include <memory>
#include <optional>
#include <algorithm>

#include <cassert>
#include <cstring>

#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <climits>

#include <chrono>

namespace bp = boost::parser;
using namespace bp::literals;

