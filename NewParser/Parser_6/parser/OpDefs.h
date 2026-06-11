// OpDefs.h
#pragma once
#pragma message( __FILE__ " included")

namespace prophet_parser {

    auto const expr_1_def =
        expr_2[expr_lhs_a] > (
            (or_op[expr_op_a] > expr_1[expr_rhs_a])
            | bp::eps[expr_leaf_a]
            );

    auto const expr_2_def =
        expr_2a[expr_lhs_a] > (
            (and_op[expr_op_a] > expr_2[expr_rhs_a])
            | bp::eps[expr_leaf_a]
            );

    auto const expr_2a_def =
        (not_op[expr_op_un_a] > expr_2a[expr_rhs_un_a]) // unary opNOT. Can be NOT NOT A
        | expr_3[expr_leaf_un_a] // unary op, so need a special action
        ;

    auto const expr_3_def =
        expr_4[expr_lhs_a] > (
            // check 2-char symbols first
            ((eq_op | ne_op | le_op | ge_op | lt_op | gt_op)[expr_op_a] > expr_3[expr_rhs_a])
            | bp::eps[expr_leaf_a]
            )
        ;

    // Short circuit:
    //auto const expr_4_def = constant | identifier | (open_bracket > expression > close_bracket);

    auto const expr_4_def =
        expr_5[expr_lhs_a] > (
            ((plus_op | minus_op)[expr_op_a] > expr_4[expr_rhs_a]) // opPlus, opMinus
            | bp::eps[expr_leaf_a]
            );

    auto const expr_5_def =
        expr_6[expr_lhs_a] > (
            ((times_op | divide_op | modulus_op)[expr_op_a] > expr_5[expr_rhs_a]) // opTimes, opDivide, opModulus
            | bp::eps[expr_leaf_a]
            );

    auto const expr_6_def =
        expr_6a[expr_lhs_a] > (
            (power_op[expr_op_a] > expr_6[expr_rhs_a]) // opPower
            | bp::eps[expr_leaf_a]
            );

    auto const expr_6a_def =
        expr_7[expr_lhs_a] > (
            (chain_op[expr_op_a] > expr_6a[expr_rhs_a]) // opChain binary op
            | bp::eps[expr_leaf_a]
            );

    auto const expr_7_def =
        minus_op[expr_op_un_a] > expr_7[expr_rhs_un_a] // opUnaryMinus. Can be --X1
        | expr_8[expr_leaf_un_a] // unary op, so need a special action
        ;

        
    auto e8_dot_id_with_args_a = [](auto& ctx) {
        const auto& attr = _attr(ctx);
        auto& loc = _locals(ctx);
        if (attr)
            loc.store(attr);
        else
            _pass(ctx) = false; // it is only reachable if there is an error in our parser
        };

    /*
    
    enum_or_extmem :
	IDENTIFIER '.' IDENTIFIER
	{
		CIdentifier* id = new CIdentifier ($1.GetLineNo(), $1.GetText ());

		// can be enum
		const CEnumType* et = CEnumManager::getInstance()->lookupType($1.GetText());
		if(et)
		{
			// enumeration element
			CEnumElementAccessorRHS* rhs = new CEnumElementAccessorRHS ($3.GetLineNo(),
										$3.GetText (),	// Identifier name
										0);			// Null argument list
			rhs->setCharPos($3.GetCharPos());
			$$.SetNode (new CEnumElementAccessor ($1.GetLineNo(), id, rhs));
		}
		else if (strutils::equalNoCase($1.GetText(), "UDF"))
		{
			std::string compoundName = std::string($1.GetText()) + "." + std::string($3.GetText());
			CIdentifier* id = new CIdentifier ($1.GetLineNo(), compoundName);
			id->setCharPos($1.GetCharPos());
			$$.SetNode(id);
		}
		else
		{
			// extended formula member
			CExtendedMemberRHS* rhs = new CExtendedMemberRHS ($3.GetLineNo(),
										$3.GetText (),	// Identifier name
										0);			// Null argument list
			rhs->setCharPos($3.GetCharPos());
			$$.SetNode (new CExtendedMember ($1.GetLineNo(), id, rhs));
		}
	}

    */

    auto e8_dot_id_a = [](auto& ctx) {
        const auto& attr = _attr(ctx);
        auto& loc = _locals(ctx);
        if (attr) {
            //loc.store(attr);
            auto id = dynamic_cast<CIdentifier>(loc.nodes[0]); // new CIdentifier($1.GetLineNo(), $1.GetText());
            if (id) {
                // can be enum
//                const CEnumType* et = GetEnumType(id->getText()); //CEnumManager::getInstance()->lookupType(id->getText());

                return;
            }
        }
        _pass(ctx) = false; // it is only reachable if there is an error in our parser
        };

    auto e8_colon_id_with_args_a = [](auto& ctx) {
        const auto& attr = _attr(ctx);
        auto& loc = _locals(ctx);
        if (attr)
            loc.store(attr);
        else
            _pass(ctx) = false; // it is only reachable if there is an error in our parser
        };

    auto e8_colon_id_a = [](auto& ctx) {
        const auto& attr = _attr(ctx);
        auto& loc = _locals(ctx);
        if (attr)
            loc.store(attr);
        else
            _pass(ctx) = false; // it is only reachable if there is an error in our parser
        };



        auto const expr_8_def =
        expr_9[expr_lhs_a] > (

            ((dot_op | colon_op)[expr_op_a] > (id_with_args | identifier)[expr_8_rhs_a])
            | bp::eps[expr_leaf_a]
            
            );

            //(dot_op[expr_op_a] > (
            //    id_with_args        // ID1.ID2(indices) or ID1(indices).ID2(indices) -> plugin_or_extmem_withargs CExtendedMember
            //    | identifier        // ID1.ID2 or ID1(indices).ID2 ->  enum_or_extmem
            //    )[dot_expr_rhs_a])

            //| (colon_op[expr_op_a] > (
            //    id_with_args        // LINK:VAR(indices) or LINK(params):VAR(indisec) -> new CModuleOutput ($1.GetLineNo(), id, rhs, lexer->m_moduleOutputs, 0);
            //    | identifier        // LINK:VAR or LINK(params):VAR ->                   new CModuleOutput ($1.GetLineNo(), id, rhs, lexer->m_moduleOutputs, 0)
            //    )[colon_expr_rhs_a])

            //| (bp::eps[expr_leaf_a])
            //
            //);


    /*
    
    auto const expr_8_def =
        expr_9[expr_lhs_a] > (

            dot_op[expr_op_a] > (
                id_with_args[e8_dot_id_with_args_a]   // ID1.ID2(indices) or ID1(indices).ID2(indices) -> plugin_or_extmem_withargs CExtendedMember
                | identifier[e8_dot_id_a]             // ID1.ID2 or ID1(indices).ID2 ->  enum_or_extmem
                )[expr_rhs_a]

            | colon_op[expr_op_a] > (
                id_with_args[e8_colon_id_with_args_a]    // LINK:VAR(indices) or LINK(params):VAR(indisec) -> new CModuleOutput ($1.GetLineNo(), id, rhs, lexer->m_moduleOutputs, 0));
                | identifier[e8_colon_id_a]              // LINK:VAR or LINK(params):VAR -> new CModuleOutput ($1.GetLineNo(), id, rhs, lexer->m_moduleOutputs, 0)
                )[expr_rhs_a]

            | bp::eps[expr_leaf_a]
            
            );

*/


    auto const expr_9_def =
        id_with_args |
        primary_expr; // primary_expr includes identifier


}
