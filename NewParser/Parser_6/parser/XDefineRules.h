// XDefineRules.h
#pragma once
#pragma message( __FILE__ " included")

namespace bp = ::boost::parser;
using namespace bp::literals;

#include "XRules.h"

namespace prophet_parser {

	// Top level rules
	BOOST_PARSER_DEFINE_RULES(extended_formula, ext_formula);

	BOOST_PARSER_DEFINE_RULES(parameterised_xf_inst);

	// Assignment op
	BOOST_PARSER_DEFINE_RULES(assign_op);


	BOOST_PARSER_DEFINE_RULES(ELSEIF, ENDIF);


	// Extended formula keywords:
	BOOST_PARSER_DEFINE_RULES(
		PUBLIC, PERSISTENT, DYNAMIC_PERSISTENT,
		PRIVATE, PARAMETER, LOCAL, AS);

	BOOST_PARSER_DEFINE_RULES(
		VARIABLE_CONSTRAINT, CONSTRAINT, OPTION,
		QUITLOOP, QUITFORMULA);

	BOOST_PARSER_DEFINE_RULES(FOR, EACH, TO, STEP, NEXT);

	BOOST_PARSER_DEFINE_RULES(DO, LOOP, WHILE);

	BOOST_PARSER_DEFINE_RULES(RETURN);

	BOOST_PARSER_DEFINE_RULES(
		statement, statement_list,
		//function_header,
		option, 
		declaration, declaration_list);

	// Statements:
	BOOST_PARSER_DEFINE_RULES(
		assignment_statement,
		for_next_statement,
		for_each_statement,
		if_then_else_statement,
		do_while_loop_statement,
		switch_statement,
		case_statement_list
	);

	BOOST_PARSER_DEFINE_RULES(
		return_statement,
		quitloop_statement,
		quitformula_statement);


	BOOST_PARSER_DEFINE_RULES(lvalue, lvalues);

	BOOST_PARSER_DEFINE_RULES(inner_compound_statement, inner_statement_list);

	BOOST_PARSER_DEFINE_RULES(decl_dim_size_list, decl_id_with_args, decl_id);

	BOOST_PARSER_DEFINE_RULES(type_modifier);

	BOOST_PARSER_DEFINE_RULES(constraint_list);

	BOOST_PARSER_DEFINE_RULES(
		x_member_type
	);

}
