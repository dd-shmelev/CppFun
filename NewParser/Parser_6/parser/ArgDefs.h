// ArgDefs.h
#pragma once
#pragma message( __FILE__ " included")

namespace prophet_parser {

    auto id_a = [](auto& ctx) {
        auto& loc = _locals(ctx);
        loc.store(_attr(ctx)); // store CIdentifier* returned as _attr(ctx) in the first element of loc.nodes
        };

    auto arg_a = [](auto& ctx) {
        auto& loc = _locals(ctx);
        loc.store(_attr(ctx)); // store CFormulaTreeBase* arguments in elements 1..n of loc.nodes
        };

    auto id_with_args_a = [](auto& ctx) {
        auto const args = _attr(ctx); // CCodeBlock* args
        auto& loc = _locals(ctx);
        const auto sz = loc.nodes.size();
        if (sz == 1) {
            auto id = dynamic_cast<CIdentifier*>(loc.nodes[0]);
            if (id) {
                auto newId = new CIdentifier(0, id->getText(), (args.has_value() ? args.value() : nullptr)); // (args.has_value() ? args : nullptr));
                //newId->addDelegateChild();
                _val(ctx) = newId;
                return;
            }
        }
        _pass(ctx) = false;
        };

    auto arg_typespec_a = [](auto& ctx) {
        //auto& loc = _locals(ctx);
        auto const attr = _attr(ctx); // that's where we get the value returned by prev parser from
        auto const& w = _where(ctx); // returns const std::ranges::subrange<char const *,char const *,1> &
        std::string str(w.begin(), w.end());
        auto id = new CTypeIdentifier(0, str);
        _val(ctx) = id;
        };

// arg_typespec
    auto const arg_typespec_def = (NUMBER | TEXT_ | INTEGER)[arg_typespec_a];

    auto test_arg_a = [](auto& ctx) {
        auto& loc = _locals(ctx);
//        loc.store(_attr(ctx)); // store CFormulaTreeBase* arguments in elements 1..n of loc.nodes
        _val(ctx) = _attr(ctx);
        };

    auto const argument_def =
        arg_typespec//[test_arg_a]
        | mapped_explicit_index//[test_arg_a]
        | expr_1//[test_arg_a]
        ;

    auto argument_list_a = [](auto& ctx) {
        auto& loc = _locals(ctx);
		if (loc.nodes.size() == 1) {
			// don't need a CCodeBlock if there is only 1 arg
			_val(ctx) = loc.nodes[0];

            //auto block = new CCodeBlock(0, "argument list");
            //for (auto child : loc.nodes)
            //    block->addDelegateChild(child);
            //_val(ctx) = block;

        }
		else {
			auto block = new CCodeBlock(0, "argument list");
			for (auto child : loc.nodes)
				block->addDelegateChild(child);
			_val(ctx) = block;
		}
        loc.releaseOwnership();
        };

    auto const argument_list_def = (argument[arg_a] % comma)[argument_list_a]  // or maybe *(argument[arg_a] % comma)[argument_list_a] 
        ;



    auto id_open1 = [](auto& ctx) {
        auto& loc = _locals(ctx);
        //loc.store(_attr(ctx)); // store CIdentifier* returned as _attr(ctx) in the first element of loc.nodes
        };

    auto id_close1 = [](auto& ctx) {
        auto& loc = _locals(ctx);
        //loc.store(_attr(ctx)); // store CIdentifier* returned as _attr(ctx) in the first element of loc.nodes
        };

    auto const id_with_args_def =
        (identifier[id_a]
            >> open_bracket //[id_open1] 
            > (argument_list | bp::eps)
            > close_bracket //[id_close1]
            )[id_with_args_a]
        ;

    auto const plugin_or_extmem_withargs_def =
        identifier >> dot > identifier > open_bracket > argument_list > close_bracket
        ;


    auto const enum_or_extmem_def =
        identifier >> dot > identifier
        ;

    auto mapped_id_lhs_a = [](auto& ctx) {
        auto& loc = _locals(ctx);
        loc.store(_attr(ctx));
        };

    auto mapped_id_rhs_a = [](auto& ctx) {
        auto& loc = _locals(ctx);
        if (loc.nodes.size() == 1) {
            _val(ctx) = new CMappedIdentifier(0, /*literal const*/loc.nodes[0], "map name", /*mapped text*/_attr(ctx));
            loc.releaseOwnership();
        }
        else {
            _pass(ctx) = false;
        }
        };

    auto const mapped_explicit_index_def =
        //| plugin_or_extmem_withargs[mapped_id_lhs_a] >> map_op > text[mapped_id_rhs_a]
        //| enum_or_extmem[mapped_id_lhs_a] >> map_op > text[mapped_id_rhs_a]
        id_with_args[mapped_id_lhs_a] >> map_op > text[mapped_id_rhs_a]
        | identifier[mapped_id_lhs_a] >> map_op > text[mapped_id_rhs_a]
        | constant[mapped_id_lhs_a] >> map_op > text[mapped_id_rhs_a] // do identifiers before constants
        ;


    // returns CIdentifier* or CLiteral*
    auto const identifier_or_number =
        //INTEGER_NUMBER
        //| REAL_NUMBER
        //| '-' INTEGER_NUMBER
        //| '-' REAL_NUMBER
        identifier
        | number
        ;


    auto const id_or_num_list_def = (identifier_or_number % comma); // returns std::vector< CFormulaTreeBase* >

    
    auto _a1 = [](auto& ctx) {
        auto& loc = _locals(ctx);
        auto dimList = new CDimensionList(0, "argument list");
        for (auto child : loc.nodes)
            dimList->addDelegateChild(child);
        _val(ctx) = dimList;
        loc.releaseOwnership();
        };

    // returns CIdentifier*
    auto const id_with_or_without_args_def =
        (identifier >> open_bracket > id_or_num_list > close_bracket)[_a1] // VAR ( DIM1, 2, DIM3 )
        | identifier;



    //auto const identifier_dimension_list_def = (id_with_or_without_args[arg_a] % comma)[id_dim_list_a];
    auto const identifier_dimension_list_def = (id_with_or_without_args % comma); // returns std::vector<CFormulaTreeBase*>


} // end of namespace

