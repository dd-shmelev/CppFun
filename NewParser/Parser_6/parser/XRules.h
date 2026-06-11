// XRules.h - Extended Formula Rules
#pragma once
#pragma message( __FILE__ " included")

#include "Rules.h"

namespace prophet_parser {

	// Top level rules
	bp::rule<class extended_formula_tag, CFormulaTreeBase*, LocalState> extended_formula = "extended formula";
	bp::rule<class ext_formula_tag, CFormulaTreeBase*, LocalState> ext_formula = "extended formula";

	bp::rule<class parameterised_xf_inst_tag, CFormulaTreeBase*, LocalState> parameterised_xf_inst = "parameterised extended formula instance";

	// Assignment op
	bp::rule<class assign_op_tag> assign_op = "assignment operator";



	/////////////////////////////////////////
	// Conditional Expressions and Statements:

	bp::rule<class ELSEIF_tag> ELSEIF = "ELSEIF";
	bp::rule<class ENDIF_tag> ENDIF = "ENDIF";

	// Extended formula keywords:
	bp::rule<class PUBLIC_tag> PUBLIC = "PUBLIC";
	bp::rule<class PERSISTENT_tag> PERSISTENT = "PERSISTENT";
	bp::rule<class DYNAMIC_PERSISTENT_tag> DYNAMIC_PERSISTENT = "DYNAMIC_PERSISTENT";
	bp::rule<class PRIVATE_tag> PRIVATE = "PRIVATE";
	bp::rule<class PARAMETER_tag> PARAMETER = "PARAMETER";
	bp::rule<class LOCAL_tag> LOCAL = "LOCAL";
	bp::rule<class AS_tag> AS = "AS";


	bp::rule<class VARIABLE_CONSTRAINT_tag> VARIABLE_CONSTRAINT = "VARIABLE_CONSTRAINT";
	bp::rule<class CONSTRAINT_tag> CONSTRAINT = "CONSTRAINT";
	bp::rule<class OPTION_tag> OPTION = "OPTION";
	bp::rule<class QUITLOOP_tag> QUITLOOP = "QUITLOOP";
	bp::rule<class QUITFORMULA_tag> QUITFORMULA = "QUITFORMULA";

	bp::rule<class FOR_tag> FOR = "FOR";
	bp::rule<class EACH_tag> EACH = "EACH";
	bp::rule<class TO_tag> TO = "TO";
	bp::rule<class STEP_tag> STEP = "STEP";

	bp::rule<class NEXT_tag> NEXT = "NEXT";
	bp::rule<class DO_tag> DO = "DO";
	bp::rule<class LOOP_tag> LOOP = "LOOP";
	bp::rule<class WHILE_tag> WHILE = "WHILE";
	bp::rule<class RETURN_tag> RETURN = "RETURN";


	bp::rule<class statement_tag, CFormulaTreeBase*, LocalState> statement = "statement";
	bp::rule<class statement_list_tag, CFormulaTreeBase*, LocalState> statement_list = "statement list";
	//bp::rule<class function_header_tag, CFormulaTreeBase*, LocalState> function_header = "function header";
	bp::rule<class option_tag, CFormulaTreeBase*, LocalState> option = "option";
	bp::rule<class declaration_tag, CFormulaTreeBase*, LocalState> declaration = "declaration";
	bp::rule<class declaration_list_tag, CFormulaTreeBase*, LocalState> declaration_list = "declaration list"; // only used for UDFs



	// Statements:
	bp::rule<class assignment_statement_tag, CFormulaTreeBase*, LocalState> assignment_statement = "assignment statement";
	bp::rule<class for_next_statement_tag, CFormulaTreeBase*, LocalState> for_next_statement = "for next statement";
	bp::rule<class for_each_statement_tag, CFormulaTreeBase*, LocalState> for_each_statement = "for each statement";
	bp::rule<class if_then_else_statement_tag, CFormulaTreeBase*, LocalState> if_then_else_statement = "if then else statement";

	bp::rule<class do_while_loop_statement_tag, CFormulaTreeBase*, LocalState> do_while_loop_statement = "do while loop statement";
	bp::rule<class switch_statement_tag, CFormulaTreeBase*, LocalState> switch_statement = "switch statement";
	bp::rule<class case_statement_list_tag, CFormulaTreeBase*, LocalState> case_statement_list = "case statement list";

	bp::rule<class return_statement_tag, CFormulaTreeBase*, LocalState> return_statement = "return statement";
	bp::rule<class quitloop_statement_tag, CFormulaTreeBase*, LocalState> quitloop_statement = "quitloop statement";
	bp::rule<class quitformula_statement_tag, CFormulaTreeBase*, LocalState> quitformula_statement = "quitformula statement";

	bp::rule<class lvalue_tag, CFormulaTreeBase*, LocalState> lvalue = "lvalue";
	bp::rule<class lvalues_tag, CFormulaTreeBase*, LocalState> lvalues = "lvalues";

	bp::rule<class inner_compound_statement_tag, CFormulaTreeBase*, LocalState> inner_compound_statement = "inner compound statement";
	bp::rule<class inner_statement_list_tag, CFormulaTreeBase*, LocalState> inner_statement_list = "inner statement list";


	bp::rule<class decl_dim_size_list_tag, CFormulaTreeBase*, LocalState> decl_dim_size_list = "decl_dim_size_list";
	bp::rule<class decl_id_with_args_tag, CFormulaTreeBase*, LocalState> decl_id_with_args = "decl_id_with_args";
	bp::rule<class decl_id_tag, CFormulaTreeBase*, LocalState> decl_id = "decl_id";

	bp::rule<class type_modifier_tag, CFormulaTreeBase*, LocalState> type_modifier = "type modifier";
	bp::rule<class constraint_list_tag, CFormulaTreeBase*, LocalState> constraint_list = "constraint list";


//	typespec  ->  x_member_type//
	bp::rule<class x_member_type_tag, CFormulaTreeBase*, LocalState> x_member_type = "x_member_type";

}
