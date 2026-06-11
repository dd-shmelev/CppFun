// Keywords.h
#pragma once
#pragma message( __FILE__ " included")

namespace prophet_parser {

    namespace bp = ::boost::parser;


    template<typename R>
    auto keyw_(R&& str) noexcept
    {
        return
            bp::lexeme[
                bp::no_case[bp::string(str)] > &(open_bracket | my_prophet_ws)
            ];
    }


    //bp::rule<class EQ_tag> EQ = "EQ";
    //auto const EQ_def = bp::omit[bp::lexeme[bp::no_case[bp::string("EQ")] > &(open_bracket | my_prophet_ws)]];
    //
    //bp::rule<class EQ_tag> EQ = "EQ";
    //auto const EQ_def = bp::omit[bp::lexeme[bp::no_case[bp::string("EQ")] > &(open_bracket | my_prophet_ws)]];

    auto const EQ = keyw_("eq") | "=";
    auto const NE = keyw_("ne") | "!=" | "<>";
    auto const LT = keyw_("lt") | bp::lexeme[("<" >> &!('='_l | '>'))];
    auto const GT = keyw_("gt") | bp::lexeme[(">" >> &!('='_l))];
    auto const LE = keyw_("le") | "<=";
    auto const GE = keyw_("ge") | ">=";



    /////////////////////////////////////////
    // Data Types:

    //auto const TEXT__def = bp::omit[bp::lexeme[bp::no_case["TEXT"_p]]];
    //auto const NUMBER_def = bp::omit[bp::lexeme[bp::no_case["NUMBER"_p]]];
    //auto const INTEGER_def = bp::omit[bp::lexeme[bp::no_case["INTEGER"_p]]];
    //auto const REAL_def = bp::omit[bp::lexeme[bp::no_case["REAL"_p]]];

    auto const TEXT__def = bp::lexeme[bp::no_case["TEXT"_l >> id_end_next]];
    auto const NUMBER_def = bp::lexeme[bp::no_case["NUMBER"_l >> id_end_next]];
    auto const INTEGER_def = bp::lexeme[bp::no_case["INTEGER"_l >> id_end_next]];
    auto const REAL_def = bp::lexeme[bp::no_case["REAL"_l >> id_end_next]];

    /////////////////////////////////////////
    // Conditional Expressions and Statements:

    auto const IF_def =
        bp::lexeme[bp::no_case["IF"_l] >> id_end_next];

    auto const THEN_def =
        bp::lexeme[bp::no_case["THEN"_l] >> id_end_next];

    auto const ELSE_def =
        bp::lexeme[bp::no_case["ELSE"_l] >> id_end_next];




    auto const SWITCH_def =
        bp::lexeme[bp::no_case["SWITCH"_l] >> ws_or_open_bracket_next];

    auto const CASE_def =
        bp::lexeme[bp::no_case["CASE"_l] >> ws_or_colon_next];

    auto const CASE_ELSE_def = //bp::no_case["ELSE"_l];
        bp::lexeme[bp::no_case["ELSE"_l] >> ws_or_colon_next];

    auto const ENDSWITCH_def = //bp::no_case["ENDSWITCH"_l];
        bp::lexeme[bp::no_case["ENDSWITCH"_l] >> ws_or_eoi_next];

}
