// OpRules.h
#pragma once
#pragma message( __FILE__ " included")

namespace prophet_parser {

	/////////////////////////////////////////
	// Operators (symbols):
	auto not_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opNOT; };
	auto const not_op_def = bp::lexeme[bp::no_case["NOT"_l] | ('!' > &!('='_l))][not_op_a];

	auto and_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opAND; };
	auto const and_op_def = bp::lexeme[bp::no_case["AND"_l] | "&&"][and_op_a];

	auto or_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opOR; };
	auto const or_op_def = bp::lexeme[bp::no_case["OR"_l] | "||"][or_op_a];

	
	auto eq_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opEQ; };
	auto const eq_op_def = EQ[eq_op_a];

	auto ne_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opNE; };
	auto const ne_op_def = NE[ne_op_a];

	auto lt_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opLT; };
	auto const lt_op_def = LT[lt_op_a];

	auto gt_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opGT; };
	auto const gt_op_def = GT[gt_op_a];

	auto le_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opLE; };
	auto const le_op_def = LE[le_op_a];

	auto ge_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opGE; };
	auto const ge_op_def = GE[ge_op_a];


	auto minus_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opMinus; };
	auto const minus_op_def = ('-'_l >> &!('>'_l))[minus_op_a]; // make sure it is not map_op

	auto plus_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opPlus; };
	auto const plus_op_def = ('+'_l)[plus_op_a];


	auto times_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opTimes; };
	auto const times_op_def = ('*'_l >> &!('>'_l))[times_op_a];

	auto divide_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opDivide; };
	auto const divide_op_def = ('/'_l)[divide_op_a];

	auto modulus_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opModulus; };
	auto const modulus_op_def = ('%'_l)[modulus_op_a];


	auto power_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opPower; };
	auto const power_op_def = ('^'_l)[power_op_a];


	auto chain_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opChain; };
	auto const chain_op_def = "\\"_l[chain_op_a];


	auto map_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opMap; };
	auto const map_op_def = "->"_l[map_op_a];

	auto dot_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opDot; };
	auto const dot_op_def = "."_l[dot_op_a];

	auto colon_op_a = [](auto& ctx) { _locals(ctx).op = OperatorEnum::opColon; };
	auto const colon_op_def = ":"_l[colon_op_a];


	//-------------------------------------------------------

	auto const assign_op_def = ":="_l;

	auto const expression_def = if_expr | switch_expr | expr_1;

	auto const constant_def = number | text;

	auto const primary_expr_def = identifier // do identifiers first
		| constant
		| open_bracket >> expression > close_bracket;

}
