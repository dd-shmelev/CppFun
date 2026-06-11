// XKeywords.h
#pragma once
#pragma message( __FILE__ " included")


namespace bp = ::boost::parser;

namespace prophet_parser {


	/////////////////////////////////////////
	// Data Types:

	//auto const TEXT__def = bp::omit[bp::lexeme[bp::no_case["TEXT"_p]]];
	//
	//auto const NUMBER_def = bp::omit[bp::lexeme[bp::no_case["NUMBER"_p]]];
	//
	//auto const INTEGER_def = bp::omit[bp::lexeme[bp::no_case["INTEGER"_p]]];
	//
	//auto const REAL_def = bp::omit[bp::lexeme[bp::no_case["REAL"_p]]];


	/////////////////////////////////////////
	// Conditional Expressions and Statements:


	auto const ELSEIF_def =
		bp::lexeme[bp::no_case["ELSEIF"_l] > ws_or_open_bracket_next];

	auto const ENDIF_def =
		bp::lexeme[bp::no_case["ENDIF"_l] > ws_or_eoi_next];





	// Extended formula keywords:

	auto const PUBLIC_def = bp::no_case["PUBLIC"_l];

	auto const PERSISTENT_def = bp::no_case["PERSISTENT"_l];

	auto const DYNAMIC_PERSISTENT_def = bp::no_case["DYNAMIC_PERSISTENT"_l];

	auto const PRIVATE_def = bp::no_case["PRIVATE"_l];

	auto const PARAMETER_def = bp::no_case["PARAMETER"_l];

	auto const LOCAL_def = bp::no_case["LOCAL"_l];

	auto const AS_def = bp::lexeme[bp::no_case["AS"_l] > ws_next];


	auto const VARIABLE_CONSTRAINT_def = bp::omit[bp::no_case["VARIABLE_CONSTRAINT"_l]];

	auto const CONSTRAINT_def = bp::no_case["CONSTRAINT"_l];

	auto const OPTION_def = bp::no_case["OPTION"_l];

	auto const QUITLOOP_def = bp::no_case["QUITLOOP"_l];

	auto const QUITFORMULA_def = bp::no_case["QUITFORMULA"_l];


	auto const FOR_def =
		bp::lexeme[bp::no_case["FOR"_l] > ws_next];

	auto const EACH_def =
		bp::lexeme[bp::no_case["EACH"_l] > ws_next];

	auto const TO_def =
		bp::lexeme[bp::no_case["TO"_l] > ws_or_open_bracket_next];

	auto const STEP_def =
		bp::lexeme[bp::no_case["STEP"_l] > ws_or_open_bracket_next];

	//auto tst_a = [](auto& ctx) {
	//    _val(ctx) = new CCodeBlock(0, "tst");
	//    };

	auto const NEXT_def =
		(*bp::eol) >> bp::lexeme[bp::no_case["NEXT"_l]];

	auto const DO_def =
		bp::lexeme[bp::no_case["DO"_l] > ws_next];

	auto const LOOP_def =
		bp::lexeme[bp::no_case["LOOP"_l]];

	auto const WHILE_def =
		bp::lexeme[bp::no_case["WHILE"_l] > ws_next];

	auto const RETURN_def =
		bp::lexeme[bp::no_case["RETURN"_l]];

}
