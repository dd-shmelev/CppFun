// Rules.h
#pragma once
#pragma message( __FILE__ " included")

namespace bp = ::boost::parser;
using namespace bp::literals;

class CFormulaTreeBase;

#include "LocalState.h"
#include "GlobalState.h"

namespace prophet_parser {

	// Top level rules
	bp::rule<class normal_formula_tag, CFormulaTreeBase*, LocalState> normal_formula = "normal formula";
	bp::rule<class expression_tag, CFormulaTreeBase*, LocalState> expression = "expression";


	// Data types
	bp::rule<class integer_tag, int> const integer = "integer";
	bp::rule<class real_tag, double> const real = "real";
	bp::rule<class number_tag, CFormulaTreeBase*> const number = "number";
	bp::rule<class text_tag, CFormulaTreeBase*> const text = "text";



	// Whitespaces
	bp::rule<class newline_tag> const newline = "a newline";
	bp::rule<class prophet_ws_tag> const prophet_ws = "a whitespace";
	// \v - vertical tab; \f - form feed we probably don't need them
	// \xc2\xa0 non-braking space UTF8
	// bp::blank is equivalent to bp::ws - bp::eol.
	bp::rule<class my_prophet_ws_tag> const my_prophet_ws = "a whitespace2";
	bp::rule<class ws_next_tag> const ws_next = "a whitespace next";
	bp::rule<class open_bracket_next_tag> const open_bracket_next = "an open bracket";
	bp::rule<class ws_or_open_bracket_next_tag> const ws_or_open_bracket_next = "a whitespace or an open bracket";
	bp::rule<class ws_or_close_bracket_next_tag> const ws_or_close_bracket_next = "a whitespace or a close bracket";
	bp::rule<class ws_or_colon_next_tag> const ws_or_colon_next = "a whitespace or a colon next";

	bp::rule<class id_end_next_tag> const id_end_next = "end of identifier";

	bp::rule<class ws_or_eoi_next_tag> const ws_or_eoi_next = "a whitespace or an end of input next";
	bp::rule<class ws_or_comma_next_tag> const ws_or_comma_next = "a whitespace or comma next";

	bp::rule<class newlines_tag> const newlines = "newlines";
	bp::rule<class eol_comment_tag> const eol_comment = "end-of-line comment";
	bp::rule<class eol_skipper_tag> const eol_skipper = "end-of-line skipper";
	bp::rule<class skipper_tag> const skipper = "skipper";
	bp::rule<class xskipper_tag> const xskipper = "xskipper";



	// Brackets
	bp::rule<class open_bracket_tag> open_bracket = "an open bracket";
	bp::rule<class close_bracket_tag> close_bracket = "a close bracket";


	// Punctuation
	bp::rule<class colon_tag> const colon = "a colon";
	bp::rule<class semicolon_tag> const semicolon = "a semicolon";
	bp::rule<class underscore_tag> const underscore = "an underscore";
	bp::rule<class dot_tag> const dot = "a dot";
	bp::rule<class comma_tag> const comma = "a comma";
	bp::rule<class backslash_tag> const backslash = "a backslash";
	bp::rule<class forwardslash_tag> const forwardslash = "a forwardslash";


	// Conditional expressions
	bp::rule<class if_expr_tag, CFormulaTreeBase*, LocalState> if_expr = "if-expression";
	bp::rule<class switch_expr_tag, CFormulaTreeBase*, LocalState> switch_expr = "switch-expression";
	bp::rule<class case_clause_list_tag, CFormulaTreeBase*, LocalState>  case_clause_list = "a list of case clauses";


	/////////////////////////////////////////
	// Expressions (binary and unary operators from low to high precedence):

	/* Lowest Precedence */
	bp::rule<class expr_1_tag, CFormulaTreeBase*, LocalState> expr_1 = "logical OR expression";
	bp::rule<class expr_2_tag, CFormulaTreeBase*, LocalState> expr_2 = "logical AND expression";
	bp::rule<class expr_2a_tag, CFormulaTreeBase*, LocalState> expr_2a = "logical NOT expression";
	bp::rule<class expr_3_tag, CFormulaTreeBase*, LocalState> expr_3 = "comparative expression";
	bp::rule<class expr_4_tag, CFormulaTreeBase*, LocalState> expr_4 = "additive expression";
	bp::rule<class expr_5_tag, CFormulaTreeBase*, LocalState> expr_5 = "multiplicative expression"; // opTimes opDivide opModulus
	bp::rule<class expr_6_tag, CFormulaTreeBase*, LocalState> expr_6 = "exponential expression"; // opPower
	bp::rule<class expr_6a_tag, CFormulaTreeBase*, LocalState> expr_6a = "chain expression"; // opChain - special operator \ currently only works with ENUM.ELEM\WARNING
	bp::rule<class expr_7_tag, CFormulaTreeBase*, LocalState> expr_7 = "unary minus expression"; // opUnaryMinus
	bp::rule<class expr_8_tag, CFormulaTreeBase*, LocalState> expr_8 = "dot expression"; // IDENTIFIER '.' IDENTIFIER LPAR RPAR and similar things
	/* Highest Precedence */
	bp::rule<class expr_9_tag, CFormulaTreeBase*, LocalState> expr_9 = "identifier expression";
	bp::rule<class constant_tag, CFormulaTreeBase*, LocalState> constant = "constant"; // number or "string"
	bp::rule<class primary_expr_tag, CFormulaTreeBase*, LocalState> primary_expr = "primary expression";


	/////////////////////////////////////////
	// Operators (symbols):
	bp::rule<class not_op_tag> not_op = "logical NOT operator";
	bp::rule<class and_op_tag> and_op = "logical AND operator";
	bp::rule<class or_op_tag> or_op = "logical OR operator";

	bp::rule<class eq_op_tag> eq_op = "equality operator";
	bp::rule<class ne_op_tag> ne_op = "inequality operator";
	bp::rule<class lt_op_tag> lt_op = "less than operator";
	bp::rule<class gt_op_tag> gt_op = "greater than operator";
	bp::rule<class le_op_tag> le_op = "less than or equal operator";
	bp::rule<class ge_op_tag> ge_op = "greater than or equal operator";

	bp::rule<class minus_op_tag> minus_op = "minus operator";
	bp::rule<class plus_op_tag> plus_op = "plus operator";

	bp::rule<class times_op_tag> times_op = "times operator";
	bp::rule<class divide_op_tag> divide_op = "divide operator";
	bp::rule<class modulus_op_tag> modulus_op = "modulus operator";

	bp::rule<class power_op_tag> power_op = "power operator";

	bp::rule<class chain_op_tag> chain_op = "chain operator";

	bp::rule<class map_op_tag> map_op = "map operator";

	bp::rule<class dot_op_tag> dot_op = "dot operator";
	bp::rule<class colon_op_tag> colon_op = "colon operator";

	// Identifiers
	bp::rule<class identifier_tag, CFormulaTreeBase*, LocalState> identifier = "identifier";
	bp::rule<class enum_elem_tag, CFormulaTreeBase*, LocalState> enum_elem = "enum element"; // CEnumElementAccessor


	/////////////////////////////////////////
	// Identifiers with arguments, extended formulas/plugins/UDFs members, mapped ids, etc:
	bp::rule<class id_with_args_tag, CFormulaTreeBase*, LocalState> id_with_args = "id with arguments";
	bp::rule<class argument_tag, CFormulaTreeBase*, LocalState> argument = "argument";
	bp::rule<class argument_list_tag, CFormulaTreeBase*, LocalState> argument_list = "argument list"; // returns CCodeBlock*

	bp::rule<class arg_typespec_tag, CFormulaTreeBase*, LocalState> arg_typespec = "argument type";

	bp::rule<class mapped_explicit_index_tag, CFormulaTreeBase*, LocalState> mapped_explicit_index = "mapped explicit index"; // for use in READ_FLEXIBLE_TABLE only

	//bp::rule<class plugin_or_extmem_withargs_tag, CFormulaTreeBase*, LocalState> plugin_or_extmem_withargs = "plugin, UDF or extended formula member with arguments";
	//bp::rule<class enum_or_extmem_tag, CFormulaTreeBase*, LocalState> enum_or_extmem = "enum or extmem";
	//bp::rule<class extended_member_rhs_tag, CFormulaTreeBase*, LocalState> extended_member_rhs = "extended formula member";


	/////////////////////////////////////////
	// KEYWORDS:

	/////////////////////////////////////////
	// Data Types:
	bp::rule<class TEXT__tag> TEXT_ = "TEXT";
	bp::rule<class NUMBER_tag> NUMBER = "NUMBER";
	bp::rule<class INTEGER_tag> INTEGER = "INTEGER";
	bp::rule<class REAL_tag> REAL = "REAL";

	/////////////////////////////////////////
	// Conditional Expressions and Statements:

	bp::rule<class IF_tag> IF = "IF";
	bp::rule<class THEN_tag> THEN = "THEN";
	bp::rule<class ELSE_tag> ELSE = "ELSE";

	bp::rule<class SWITCH_tag> SWITCH = "SWITCH";
	bp::rule<class CASE_tag> CASE = "CASE";
	bp::rule<class CASE_ELSE_tag> CASE_ELSE = "ELSE";
	bp::rule<class ENDSWITCH_tag> ENDSWITCH = "ENDSWITCH";

	bp::rule<class type_spec_tag, CFormulaTreeBase*, LocalState> type_spec = "type spec";

	bp::rule<class identifier_dimension_list_tag, CFormulaTreeBase*, LocalState> identifier_dimension_list = "identifier dimension list";
	bp::rule<class id_with_or_without_args_tag, CFormulaTreeBase*, LocalState> id_with_or_without_args = "identifier and/or dimension";
	bp::rule<class id_or_num_list_tag, CFormulaTreeBase*, LocalState> id_or_num_list = "identifier decl list";

}
