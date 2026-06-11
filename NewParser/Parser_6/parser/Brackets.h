// Brackets.h
#pragma once
#pragma message( __FILE__ " included")

namespace prophet_parser {

    auto const LPAR = bp::char_("([{");
    auto const RPAR = bp::char_(")]}");

    auto open_bracket_a = [](auto& ctx) {
        auto& glob = _globals(ctx);
        ++glob.bracket_count;
        };

    auto close_bracket_a = [](auto& ctx) {
        auto& glob = _globals(ctx);
        --glob.bracket_count;
        };

    //auto const open_bracket_def = bp::omit[LPAR][open_bracket_a];
    auto const open_bracket_def = LPAR[open_bracket_a];

    //auto const close_bracket_def = bp::omit[RPAR][close_bracket_a];
    auto const close_bracket_def = RPAR[close_bracket_a];

    bp::rule<class brackets_test_tag> brackets_test = "brackets test";
    auto const brackets_test_def = open_bracket >> brackets_test > close_bracket
        | open_bracket > close_bracket;

}
