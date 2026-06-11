#include "pch.h"


#include "AnalyserClasses.h"

#include "parser/Parser.h"
#include "parser/XParser.h"

namespace bp = ::boost::parser;
using namespace bp::literals;

prophet_parser::global_state globals;

namespace prophet_parser {
	static auto const _parser = bp::with_globals(normal_formula, globals);
	static auto const xparser = bp::with_globals(extended_formula, globals);
}

CFormulaTreeBase* Parse6(const std::string& s) {
	auto res = bp::parse(s, prophet_parser::_parser, prophet_parser::skipper, bp::trace::off);
	if (res.has_value())
		return res.value();
	return nullptr;
}

CFormulaTreeBase* XParse6(const std::string& s) {
	auto res = bp::parse(s, prophet_parser::xparser, prophet_parser::xskipper, bp::trace::off);
	if (res.has_value())
		return res.value();
	return nullptr;
}

//----------------------------------------------------------------------

