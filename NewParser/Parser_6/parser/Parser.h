// Parser.h
#pragma once
#pragma message( __FILE__ " included")

#include "GlobalState.h"
#include "LocalState.h"


///////////////////////////
// NORMAL FORMULA PARSER
///////////////////////////

// RULES:
#include "Rules.h"

// DETAILS:
#include "Brackets.h"
#include "Punctuation.h"
#include "Whitespaces.h"

#include "Keywords.h"
#include "Identifiers.h"

#include "Numbers.h"

#include "Operators.h"
#include "Conditional.h"

namespace prophet_parser {

	auto const normal_formula_def = expression;

}

// DEFINE RULES:
#include "DefineRules.h"

