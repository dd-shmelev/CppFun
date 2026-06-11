// Numbers.h
#pragma once
#pragma message( __FILE__ " included")

//#include "AnalyserClasses.h"

namespace prophet_parser {

    namespace bp = ::boost::parser;
    using namespace bp::literals;


    //bp::rule<class integer_tag, int> const integer = "integer";
    //bp::rule<class real_tag, double> const real = "real";
    //bp::rule<class number_tag, CFormulaTreeBase*> const number = "number";
    //bp::rule<class text_tag, CFormulaTreeBase*> const text = "text";

    auto parse_double = [](auto& ctx) {
        auto const cp_range = _attr(ctx);
        auto cp_first = cp_range.begin();
        auto const cp_last = cp_range.end();
        auto& glob = _globals(ctx);
        std::string str(cp_first, cp_last);
        auto _first = cp_first;

        auto const result = bp::prefix_parse(cp_first, cp_last, bp::double_);
        if (result) {
            _val(ctx) = *result;
        }
        else {
            // This would be more efficient if we used
            // boost::container::small_vector, or std::inplace_vector from
            // C++26.
            std::vector<char> chars(cp_first, cp_last);
            auto const chars_first = &*chars.begin();
            auto chars_last = chars_first + chars.size();
            _val(ctx) = std::strtod(chars_first, &chars_last);
        }
        };

    auto const integer_def = bp::int_;

    auto const real_def = bp::double_;

        //bp::raw[bp::lexeme[-bp::char_('-') >> (
        //    bp::char_('0', '9') >> *bp::digit | bp::char_('0')
        //    ) >>
        //-(bp::char_('.') >> +bp::digit) >>
        //-(bp::char_("eE") >> -bp::char_("+-") >> +bp::digit)
        //]]
        //[parse_double];

    auto number_a = [](auto& ctx) {
        auto const& w = _where(ctx); // returns const std::ranges::subrange<char const *,char const *,1> &
        std::string str(w.begin(), w.end());
        if (str.empty()
            || (str.front() != '.'
                && str.front() != '-'
                && str.front() != '+'
                && (str.front() < '0' || str.front() > '9')
                )) {
            _pass(ctx) = false;
            return;
        }
        auto& val = _val(ctx); // CFormulaTreeBase*
        val = new CLiteral(0, str, DataTypeEnum::dtReal);
        };
    auto const number_def = bp::double_[number_a]; // real[number_a];

    auto text_a = [](auto& ctx) {
        auto const& w = _where(ctx); // returns const std::ranges::subrange<char const *,char const *,1> &
        std::string str(w.begin(), w.end());
        auto& val = _val(ctx); // CFormulaTreeBase*
        val = new CLiteral(0, str, DataTypeEnum::dtString);
        };
    auto const text_def = bp::quoted_string[text_a];

}
