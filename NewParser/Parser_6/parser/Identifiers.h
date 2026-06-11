// Identifiers.h
#pragma once
#pragma message( __FILE__ " included")

#include <unordered_set>

namespace prophet_parser {

    namespace bp = ::boost::parser;


    auto const letter =
        bp::char_('A', 'Z') |
        bp::char_('_') |
        bp::char_('a', 'z');

    auto const id_char = letter | bp::digit;

    auto const id_end_next_def = &((bp::char_ - id_char) | bp::eoi);


    bool is_reserved(const std::string& word) {

        static const std::unordered_set <std::string> reserved{
        "IF", "THEN", "ELSE", "ELSEIF", "ENDIF",
        "FOR", "TO", "STEP", "NEXT", "EACH",
        "SWITCH", "CASE", "ENDSWITCH",
        "DO", "WHILE", "LOOP",
        "RETURN",
        "OPTION", "CONSTRAINT", "VARIABLE_CONSTRAINT", "QUIT", "QUITLOOP", "QUITFORMULA",
        "PRIVATE", "PUBLIC", "PERSISTENT", "DYNAMIC_PERSISTENT", "PARAMETER", "LOCAL", "AS",
        "NUMBER", "REAL", "INTEGER", "TEXT",
        "EQ" "NE", "LT", "GT", "LE", "GE",
        "AND", "OR", "NOT",
        "BOOLEAN", "CHAR", "NESTED_PERIOD", "TRUE", "FALSE"
        };

        // "STAT_LIST",

#ifdef _DEBUG
        std::string upperCaseText(word.size(), ' ');
        std::transform(word.begin(), word.end(), upperCaseText.begin(), [](auto c) { return std::toupper(c); });
        _ASSERT(word == upperCaseText);
#endif
        return (reserved.find(word) != reserved.end());
    }


    auto identifier_a = [](auto& ctx) {
        auto& name = _attr(ctx); // identifier text
        std::string upperCaseName(name.size(), ' ');
        std::transform(name.begin(), name.end(), upperCaseName.begin(), [](auto c) { return std::toupper(c); });
        if (is_reserved(upperCaseName)) {
            _pass(ctx) = false;
            return;
        }
        _val(ctx) = new CIdentifier(/*lineNo*/0, /*text*/upperCaseName, /*arguments*/nullptr);
        };

    auto const identifier_def = bp::lexeme[letter >> *(letter | bp::digit)][identifier_a];

    // Dot operator (ID1.ID2 notation for enums, xf/udf/plugin members)

    auto enum_type_a = [](auto& ctx) {
        const auto& attr = _attr(ctx); // identifier text
        auto& loc = _locals(ctx);
        loc.store(attr);
        };

    auto enum_elem_a = [](auto& ctx) {
        auto& attr = _attr(ctx); // enum element id
        auto& loc = _locals(ctx);
        if (loc.nodes.size() == 1)
        {
            auto enum_type_id = loc.nodes[0];
            //const CEnumType* et = CEnumManager::getInstance()->lookupType(enum_type_id->getText());
            //if (et)
            {
                // enumeration element (rhs of enum.elem expression)
                CEnumElementAccessorRHS* rhs = new CEnumElementAccessorRHS(0,
                    attr->getText(),	// Identifier name
                    0);			        // Null argument list
                _val(ctx) = new CEnumElementAccessor(0, enum_type_id, rhs);
                loc.releaseOwnership();
                delete attr; // deleting temporary CIdentifier that we created for enum element id
                return;
            }
        }
        delete attr; // deleting temporary CIdentifier that we created for enum element id
        _pass(ctx) = false;
        };

    auto const enum_elem_def = identifier[enum_type_a] >> dot > identifier[enum_elem_a];

}
