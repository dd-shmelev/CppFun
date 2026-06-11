// DefineRules.h
#pragma once
#pragma message( __FILE__ " included")

namespace bp = ::boost::parser;
using namespace bp::literals;

#include "Rules.h"

namespace prophet_parser {

    // Here, we define all the rules we've declared above, which also connects
    // each rule to its _def-suffixed parser.


    // Top level rules
    BOOST_PARSER_DEFINE_RULES(normal_formula, expression);


    // Data types
    BOOST_PARSER_DEFINE_RULES(integer, real, number, text);


    // Whitespaces
    BOOST_PARSER_DEFINE_RULES(
        newline,
        newlines,
        prophet_ws,
        my_prophet_ws,
        ws_next,
        open_bracket_next,
        ws_or_open_bracket_next,
        ws_or_close_bracket_next,
        ws_or_colon_next,
        ws_or_eoi_next,
        ws_or_comma_next,
        id_end_next,
        eol_comment,
        eol_skipper,
        skipper,
        xskipper);


    // Brackets
    BOOST_PARSER_DEFINE_RULES(open_bracket, close_bracket);


    // Punctuation
    BOOST_PARSER_DEFINE_RULES(
        colon,
        semicolon,
        underscore,
        dot,
        comma,
        backslash,
        forwardslash
    );

    // Conditional expressions
    BOOST_PARSER_DEFINE_RULES(if_expr, switch_expr, case_clause_list);


    /////////////////////////////////////////
    // Expressions (binary and unary operators from low to high precedence):

    BOOST_PARSER_DEFINE_RULES(
        /* Lowest Precedence */
        expr_1, expr_2, expr_2a, expr_3, expr_4,
        expr_5, expr_6, expr_6a, expr_7, expr_8,
        /* Highest Precedence */
        expr_9, constant, primary_expr
    );


    /////////////////////////////////////////
    // Operators (symbols):
    BOOST_PARSER_DEFINE_RULES(
        not_op,
        and_op,
        or_op,
        eq_op,
        ne_op,
        lt_op,
        gt_op,
        le_op,
        ge_op,
        minus_op,
        plus_op,
        times_op,
        divide_op,
        modulus_op,
        power_op,
        chain_op,
        map_op,
        dot_op,
        colon_op
    );


    // Identifiers
    BOOST_PARSER_DEFINE_RULES(
        identifier, enum_elem
    );


    /////////////////////////////////////////
    // Identifiers with arguments, extended formulas/plugins/UDFs members, mapped ids, etc:
    BOOST_PARSER_DEFINE_RULES(id_with_args, argument, argument_list);

    BOOST_PARSER_DEFINE_RULES(arg_typespec);

    BOOST_PARSER_DEFINE_RULES(mapped_explicit_index);

    //BOOST_PARSER_DEFINE_RULES(
    //    plugin_or_extmem_withargs,
    //    enum_or_extmem,
    //    extended_member_rhs
    //);


    /////////////////////////////////////////
    // KEYWORDS:

    BOOST_PARSER_DEFINE_RULES(TEXT_, NUMBER, INTEGER, REAL);

    /////////////////////////////////////////
    // Conditional Expressions and Statements:

    BOOST_PARSER_DEFINE_RULES(IF, THEN, ELSE);

    BOOST_PARSER_DEFINE_RULES(SWITCH, CASE, CASE_ELSE, ENDSWITCH);

    // Array and dimensions
    BOOST_PARSER_DEFINE_RULES(
        identifier_dimension_list,
        id_with_or_without_args,
        id_or_num_list
    );

}
