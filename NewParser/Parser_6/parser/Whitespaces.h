// Whitespaces.h
#pragma once
#pragma message( __FILE__ " included")

namespace prophet_parser {

    int line_count = 1;

    auto newline_a = [](auto& /*ctx*/) {
        //auto& glob = _globals(ctx);
        //++glob.line_count;
        ++line_count;
        };

    auto const newline_def = bp::eol[newline_a]; //('\n'_l | '\r')[newline_a];


    auto const prophet_ws_def = '\t'_l | '\v' | '\f' | ' ' | "\xc2\xa0"; // | newline;
    // \v - vertical tab; \f - form feed we probably don't need them
    // \xc2\xa0 non-braking space UTF8
    // bp::blank is equivalent to bp::ws - bp::eol.

    auto const my_prophet_ws_def = bp::omit[prophet_ws | newline];

    auto const ws_next_def = &bp::omit[prophet_ws | newline];

    auto const open_bracket_next_def = &bp::omit[open_bracket];

    auto const ws_or_open_bracket_next_def = &bp::omit[prophet_ws | newline | open_bracket];

    auto const ws_or_close_bracket_next_def = &bp::omit[prophet_ws | newline | close_bracket];

    auto const ws_or_colon_next_def = &bp::omit[prophet_ws | newline | colon| eol_comment];

    auto const ws_or_eoi_next_def = &bp::omit[prophet_ws | newline | bp::eoi];

    auto const ws_or_comma_next_def = &bp::omit[prophet_ws | comma | eol_comment | open_bracket| close_bracket | bp::eoi];

    auto const newlines_def = *newline;

    auto const eol_comment_def = semicolon > *(bp::char_ - (newline | bp::eoi)) > &(newline | bp::eoi);

    auto const eol_skipper_def = underscore > *(bp::char_ - (newline | bp::eoi)) > (*newline | bp::eoi);

	auto const skipper_def = eol_skipper | bp::ws | eol_comment;

    auto const xskipper_def = eol_skipper | (bp::ws - bp::eol) | eol_comment;

}
