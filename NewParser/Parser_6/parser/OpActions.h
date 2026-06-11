// OpActions.h
#pragma once
#pragma message( __FILE__ " included")


const CEnumType* GetEnumTypeByName(const std::string& name); //CEnumManager::getInstance()->lookupType(p1->getText());

const plugindef::PlugInDefinition* GetPluginDef(); // lexer->m_pluginManager->lookup($1.GetText());


namespace prophet_parser {

    ////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Expression operators precedence hierarchy (main actions)

    // Binary operators:
    auto expr_lhs_a = [](auto& ctx) {
        // This action is called after successfully matched 1st operand,
        // so we can expect attr to point to a successfully created CFormulaTreeBase object.
        // We store it in the list of nodes in our local rule data storage
        const auto& attr = _attr(ctx);
        auto& loc = _locals(ctx);
        if (attr)
            loc.store(attr);
        else
            _pass(ctx) = false; // it is only reachable if there is an error in our parser
        };

    auto expr_op_a = [](auto& ctx) {
        auto& loc = _locals(ctx);
        loc.store(loc.op);
        };

    auto expr_rhs_a = [](auto& ctx) {
        // we have matched the 2nd operand of a binary operator
        auto& loc = _locals(ctx);
        const auto sz = loc.nodes.size();
        if (sz == 2) {
            // create a binary COperator and return it as _val(ctx)
            auto p1 = loc.nodes[0];
            auto p2 = loc.nodes[1];
            auto op = new COperator(0, p1, p2, loc.operators[0]);
            op->setText(OperatorEnum::getOpText(loc.operators[0]));
            _val(ctx) = op;
            loc.releaseOwnership();
        }
        else if (sz == 1) {
            // check if it is an unary op
            if (!loc.operators.empty()) {
                // create an unary COperator object
                auto p = loc.nodes[0];
                auto op = new COperator(0, p, nullptr, loc.operators[0]);
                op->setText(OperatorEnum::getOpText(loc.operators[0]));
                _val(ctx) = op;
                loc.releaseOwnership();
            }
            else {
                // not sure if we can get here
                // last node is what we want to return
                _val(ctx) = loc.nodes[0];
                loc.releaseOwnership();
            }
        }
        };

    auto dot_expr_rhs_a = [](auto& ctx) {
        // we have matched the 2nd operand of a dot operator
        auto& loc = _locals(ctx);
        const auto sz = loc.nodes.size();
        if (sz == 1) {
            // check the nodes types
            auto id1 = dynamic_cast<CIdentifier*>(loc.nodes[0]);
            auto id2 = dynamic_cast<CIdentifier*>(_attr(ctx));
            if (id1 && id2) {
                if (id1->getArgumentCount() == 0 && id2->getArgumentCount() == 0) {
                    // ID1.ID2
                    const CEnumType* et = GetEnumTypeByName(id1->getText()); //CEnumManager::getInstance()->lookupType(id1->getText());
                    if (et)
                    {
                        // enumeration element
                        CEnumElementAccessorRHS* rhs = new CEnumElementAccessorRHS(0,
                            id2->getText(),	// Identifier name
                            0);			// Null argument list
                        //rhs->setCharPos($3.GetCharPos());
                        //id1->clearDelegateChildren();
                        //delete id1;
                        //id2->clearDelegateChildren();
                        delete id2;
                        loc.releaseOwnership();

//                        $$.SetNode(new CEnumElementAccessor($1.GetLineNo(), id, rhs));
                        _val(ctx) = new CEnumElementAccessor(0, id1, rhs);
                    }
                    else if (id1->getText() == "UDF")
                    {
                        std::string compoundName = std::string(id1->getText()) + "." + std::string(id2->getText());
                        CIdentifier* id = new CIdentifier(0, compoundName);
                        //id->setCharPos($1.GetCharPos());
                        //$$.SetNode(id);

                        //id1->clearDelegateChildren();
                        //delete id1;
                        id2->clearDelegateChildren();
                        delete id2;
                        loc.releaseOwnership();
                        _val(ctx) = id;
                    }
                    else
                    {
                        // extended formula member
                        CExtendedMemberRHS* rhs = new CExtendedMemberRHS(0, //$3.GetLineNo(),
                            id2->getText(),	// Identifier name
                            0);			// Null argument list
                        //rhs->setCharPos($3.GetCharPos());
                        //$$.SetNode(new CExtendedMember($1.GetLineNo(), id, rhs));

                        //id1->clearDelegateChildren();
                        //delete id1;
                        id2->clearDelegateChildren();
                        delete id2;
                        loc.releaseOwnership(); // for id1

                        auto xMember = new CExtendedMember(0, id1, rhs);
                        _val(ctx) = xMember;
                    }
                    return;
                } // end of ID1.ID2 case
                else if (id1->getArgumentCount() == 0 && id2->getArgumentCount() > 0) {
                    // ID1.ID2(...) plugin_or_extmem_withargs
                    // PLUGIN_QUALIFIER.PLUGIN_FUNCTION(args) or EF.ARRAY(indexes) in expression

                    const plugindef::PlugInDefinition* plugIn = GetPluginDef(); // lexer->m_pluginManager->lookup($1.GetText());
                    if (plugIn)
                    {
                        CPlugInManager* pluginManager = nullptr;
                        auto rhs = new CPlugInMemberRHS(
                            0,
                            id2->getText(),	// Identifier name
                            *plugIn,
                            id2->getArguments(), // CFormulaTreeBase* arguments
                            pluginManager);	// Argument list
                        //rhs->setCharPos($3.GetCharPos());

                        id2->clearDelegateChildren();
                        delete id2;
						loc.releaseOwnership();

                        //CIdentifier* id = new CIdentifier(0, id1->getText());
                        //id->setCharPos($1.GetCharPos());
                        auto pluginMember = new CPlugInMember(0, id1, rhs);
                        _val(ctx) = pluginMember;
                    }
                    else if (id1->getText() == "UDF")
                    {
                        std::string compoundName = id1->getText() + "." + id2->getText();
                        CIdentifier* id = new CIdentifier(0, compoundName, id2->getArguments());
                        //id->setCharPos($1.GetCharPos());
						delete id1;
						id2->clearDelegateChildren(); // keep arguments
						delete id2;
						loc.releaseOwnership();
                        _val(ctx) = id;
                    }
                    else
                    {
                        CExtendedMemberRHS* rhs = new CExtendedMemberRHS(
                            0, //$3.GetLineNo(),
                            id2->getText(),	// Identifier name
                            id2->getArguments());	// Argument list
                        //rhs->setCharPos($3.GetCharPos());

                        id2->clearDelegateChildren();
                        delete id2;

                        //CIdentifier* id = new CIdentifier(0, id1->getText());
                        //id->setCharPos($1.GetCharPos());
                        //$$.SetNode(new CExtendedMember($1.GetLineNo(), id, rhs));
                        auto xMember = new CExtendedMember(0, id1, rhs);
                        _val(ctx) = xMember;
                        loc.releaseOwnership();
                    }

                    /*
                    plugin_or_extmem_withargs :
	IDENTIFIER '.' IDENTIFIER LPAR argument_list RPAR
	{
		// PLUGIN_QUALIFIER.PLUGIN_FUNCTION(args) or EF.ARRAY(indexes) in expression
		const plugindef::PlugInDefinition* plugIn = lexer->m_pluginManager->lookup($1.GetText());
		if(plugIn)
		{
			CPlugInMemberRHS* rhs = new CPlugInMemberRHS (
												$3.GetLineNo(),
												$3.GetText(),	// Identifier name
												*plugIn,
												$5.GetNode(),
												lexer->m_pluginManager);	// Argument list
			rhs->setCharPos($3.GetCharPos());

			CIdentifier* id = new CIdentifier ($1.GetLineNo(), $1.GetText ());
			id->setCharPos($1.GetCharPos());
			$$.SetNode (new CPlugInMember ($1.GetLineNo(), id, rhs));
		}
		else
		if (strutils::equalNoCase($1.GetText(), "UDF"))
		{
			std::string compoundName = std::string($1.GetText()) + "." + std::string($3.GetText());
			CIdentifier* id = new CIdentifier ($1.GetLineNo(), compoundName, $5.GetNode());
			id->setCharPos($1.GetCharPos());
			$$.SetNode(id);
		}
		else
		{
			CExtendedMemberRHS* rhs = new CExtendedMemberRHS (
												$3.GetLineNo(),
												$3.GetText(),	// Identifier name
												$5.GetNode());	// Argument list
			rhs->setCharPos($3.GetCharPos());

			CIdentifier* id = new CIdentifier ($1.GetLineNo(), $1.GetText ());
			id->setCharPos($1.GetCharPos());
			$$.SetNode (new CExtendedMember ($1.GetLineNo(), id, rhs));
		}
	}

                    */

                }
                else if (id1->getArgumentCount() > 0 && id2->getArgumentCount() == 0) {
                    // ID1(...).ID2
                    // can only be an extended formula member?
                    {
                        // extended formula member
                        CExtendedMemberRHS* rhs = new CExtendedMemberRHS(0, //$3.GetLineNo(),
                            id2->getText(),	// Identifier name
                            0);			// Null argument list
                        //rhs->setCharPos($3.GetCharPos());
                        //$$.SetNode(new CExtendedMember($1.GetLineNo(), id, rhs));

                        //id1->clearDelegateChildren();
                        //delete id1;
                        id2->clearDelegateChildren();
                        delete id2;
                        //loc.releaseOwnership();

                        auto xMember = new CExtendedMember(0, id1, rhs);
                        _val(ctx) = xMember;
                    }
                    return;
                } // end of ID1.ID2 case
                else if (id1->getArgumentCount() > 0 && id2->getArgumentCount() > 0) {
                    // ID1(...).ID2(...) plugin_or_extmem_withargs
                    // PLUGIN_QUALIFIER.PLUGIN_FUNCTION(args) or EF.ARRAY(indexes) in expression

                    const plugindef::PlugInDefinition* plugIn = GetPluginDef(); // lexer->m_pluginManager->lookup($1.GetText());
                    if (plugIn)
                    {
                        CPlugInManager* pluginManager = nullptr;
                        auto rhs = new CPlugInMemberRHS(
                            0,
                            id2->getText(),	// Identifier name
                            *plugIn,
                            id2->getArguments(), // CFormulaTreeBase* arguments
                            pluginManager);	// Argument list
                        //rhs->setCharPos($3.GetCharPos());

                        id2->clearDelegateChildren();
                        delete id2;

                        //CIdentifier* id = new CIdentifier(0, id1->getText());
                        //id->setCharPos($1.GetCharPos());
                        auto pluginMember = new CPlugInMember(0, id1, rhs);
                        _val(ctx) = pluginMember;
                    }
                    else if (id1->getText() == "UDF")
                    {
                        std::string compoundName = id1->getText() + "." + id2->getText();
                        CIdentifier* id = new CIdentifier(0, compoundName, id2->getArguments());
                        //id->setCharPos($1.GetCharPos());
                        //$$.SetNode(id);
                        _val(ctx) = id;
                    }
                    else
                    {
                        CExtendedMemberRHS* rhs = new CExtendedMemberRHS(
                            0, //$3.GetLineNo(),
                            id2->getText(),	// Identifier name
                            id2->getArguments());	// Argument list
                        //rhs->setCharPos($3.GetCharPos());

                        id2->clearDelegateChildren();
                        delete id2;

                        //CIdentifier* id = new CIdentifier(0, id1->getText());
                        //id->setCharPos($1.GetCharPos());
                        //$$.SetNode(new CExtendedMember($1.GetLineNo(), id, rhs));
                        auto xMember = new CExtendedMember(0, id1, rhs);
                        _val(ctx) = xMember;
                        loc.releaseOwnership();
                    }

                        /*
                        plugin_or_extmem_withargs :
        IDENTIFIER '.' IDENTIFIER LPAR argument_list RPAR
        {
            // PLUGIN_QUALIFIER.PLUGIN_FUNCTION(args) or EF.ARRAY(indexes) in expression
            const plugindef::PlugInDefinition* plugIn = lexer->m_pluginManager->lookup($1.GetText());
            if(plugIn)
            {
                CPlugInMemberRHS* rhs = new CPlugInMemberRHS (
                                                    $3.GetLineNo(),
                                                    $3.GetText(),	// Identifier name
                                                    *plugIn,
                                                    $5.GetNode(),
                                                    lexer->m_pluginManager);	// Argument list
                rhs->setCharPos($3.GetCharPos());

                CIdentifier* id = new CIdentifier ($1.GetLineNo(), $1.GetText ());
                id->setCharPos($1.GetCharPos());
                $$.SetNode (new CPlugInMember ($1.GetLineNo(), id, rhs));
            }
            else
            if (strutils::equalNoCase($1.GetText(), "UDF"))
            {
                std::string compoundName = std::string($1.GetText()) + "." + std::string($3.GetText());
                CIdentifier* id = new CIdentifier ($1.GetLineNo(), compoundName, $5.GetNode());
                id->setCharPos($1.GetCharPos());
                $$.SetNode(id);
            }
            else
            {
                CExtendedMemberRHS* rhs = new CExtendedMemberRHS (
                                                    $3.GetLineNo(),
                                                    $3.GetText(),	// Identifier name
                                                    $5.GetNode());	// Argument list
                rhs->setCharPos($3.GetCharPos());

                CIdentifier* id = new CIdentifier ($1.GetLineNo(), $1.GetText ());
                id->setCharPos($1.GetCharPos());
                $$.SetNode (new CExtendedMember ($1.GetLineNo(), id, rhs));
            }
        }

                        */

                }

            }
            _pass(ctx) = false;
            loc.releaseOwnership();
        }
        else if (sz == 1) {
            // check if it is an unary op
            if (!loc.operators.empty()) {
                // create an unary COperator object
                auto p = loc.nodes[0];
                auto op = new COperator(0, p, nullptr, loc.operators[0]);
                op->setText(OperatorEnum::getOpText(loc.operators[0]));
                _val(ctx) = op;
                loc.releaseOwnership();
            }
            else {
                // not sure if we can get here
                // last node is what we want to return
                _val(ctx) = loc.nodes[0];
                loc.releaseOwnership();
            }
        }
        };

    auto colon_expr_rhs_a = [](auto& ctx) {
        };

    //----------------------------------------------------------------------------------------------

    auto _dot_a00 = [](auto& ctx, CIdentifier* id1, CIdentifier* id2) {
        // ID1.ID2
        auto& loc = _locals(ctx);
        const CEnumType* et = GetEnumTypeByName(id1->getText()); //CEnumManager::getInstance()->lookupType(id1->getText());
        if (et)
        {
            CEnumElementAccessorRHS* rhs = 
                new CEnumElementAccessorRHS(0,
                    id2->getText(),	// Identifier name
                    nullptr);			// null argument list
            delete id2; // delete temporary CIdentifier object
            loc.releaseOwnership();
            _val(ctx) = new CEnumElementAccessor(0, id1, rhs);
        }
        else if (id1->getText() == "UDF")
        {
            std::string compoundName = id1->getText() + "." + id2->getText();
            auto id = new CIdentifier(0, compoundName);
            delete id2; // delete temporary CIdentifier object
            _val(ctx) = id;
        }
        else
        {
            // extended formula member
            auto rhs = 
                new CExtendedMemberRHS(0, //$3.GetLineNo(),
                    id2->getText(),	// Identifier name
                    nullptr);		// null argument list
            //rhs->setCharPos($3.GetCharPos());
            //id2->clearDelegateChildren();
            delete id2;
            loc.releaseOwnership(); // for id1

            auto xMember = new CExtendedMember(0, id1, rhs);
            _val(ctx) = xMember;
        }
        };
    auto _dot_a10 = [](auto& ctx, CIdentifier* id1, size_t n1, CIdentifier* id2) {
        // ID1(...).ID2
        auto& loc = _locals(ctx);

        // can only be an extended formula member?
        {
            // extended formula member
            auto rhs =
                new CExtendedMemberRHS(0, //$3.GetLineNo(),
                    id2->getText(),	// Identifier name
                    nullptr);			// Null argument list
            //rhs->setCharPos($3.GetCharPos());
            delete id2;
            loc.releaseOwnership();

            auto xMember = new CExtendedMember(0, id1, rhs);
            _val(ctx) = xMember;
        }
        return;

        };
    auto _dot_a01 = [](auto& ctx, CIdentifier* id1, CIdentifier* id2, size_t n2) {
        // A.B(C) case
        // ID1.ID2(...) plugin_or_extmem_withargs
        // PLUGIN_QUALIFIER.PLUGIN_FUNCTION(args) or EF.ARRAY(indexes) in expression
        auto& loc = _locals(ctx);
        const plugindef::PlugInDefinition* plugIn = GetPluginDef(); // lexer->m_pluginManager->lookup($1.GetText());
        if (plugIn)
        {
            CPlugInManager* pluginManager = nullptr;
            auto rhs = 
                new CPlugInMemberRHS(
                    0,
                    id2->getText(),	// Identifier name
                    *plugIn,
                    id2->getArguments(), // CFormulaTreeBase* arguments
                    pluginManager);	// Argument list
            //rhs->setCharPos($3.GetCharPos());

            id2->clearDelegateChildren();
            delete id2;
            loc.releaseOwnership();

            auto pluginMember = new CPlugInMember(0, id1, rhs);
            _val(ctx) = pluginMember;
        }
        else if (id1->getText() == "UDF")
        {
            std::string compoundName = id1->getText() + "." + id2->getText();
            auto id = 
                new CIdentifier(0, compoundName, id2->getArguments());
            //id->setCharPos($1.GetCharPos());
            delete id1;
            id2->clearDelegateChildren(); // keep arguments
            delete id2;
            loc.releaseOwnership();
            _val(ctx) = id;
        }
        else
        {
            auto rhs = 
                new CExtendedMemberRHS(
                    0, //$3.GetLineNo(),
                    id2->getText(),	// Identifier name
                    id2->getArguments());
            //rhs->setCharPos($3.GetCharPos());

            id2->clearDelegateChildren();
            delete id2;

            auto xMember =
                new CExtendedMember(0, id1, rhs);
            _val(ctx) = xMember;
            loc.releaseOwnership();
        }
        };
    auto _dot_a11 = [](auto& ctx, CIdentifier* id1, size_t n1, CIdentifier* id2, size_t n2) {
        // ID1(...).ID2(...) plugin_or_extmem_withargs
        // PLUGIN_QUALIFIER.PLUGIN_FUNCTION(args) or EF.ARRAY(indexes) in expression
        auto& loc = _locals(ctx);

        const plugindef::PlugInDefinition* plugIn = GetPluginDef(); // lexer->m_pluginManager->lookup($1.GetText());
        if (plugIn)
        {
            CPlugInManager* pluginManager = nullptr;
            auto rhs = new CPlugInMemberRHS(
                0,
                id2->getText(),	// Identifier name
                *plugIn,
                id2->getArguments(), // CFormulaTreeBase* arguments
                pluginManager);	// Argument list
            //rhs->setCharPos($3.GetCharPos());

            id2->clearDelegateChildren();
            delete id2;

            auto pluginMember = new CPlugInMember(0, id1, rhs);
            _val(ctx) = pluginMember;
        }
        else if (id1->getText() == "UDF")
        {
            // cannot be a UDF as we have arguments UDF(Args)
            _pass(ctx) = false;
            //delete id2;
            //_val(ctx) = id;
        }
        else
        {
            auto rhs = 
                new CExtendedMemberRHS(
                    0, //$3.GetLineNo(),
                    id2->getText(),	// Identifier name
                    id2->getArguments());	// Argument list
            //rhs->setCharPos($3.GetCharPos());

            id2->clearDelegateChildren();
            delete id2;

            auto xMember = new CExtendedMember(0, id1, rhs);
            _val(ctx) = xMember;
            loc.releaseOwnership();
        }

        };

    auto _colon_a00 = [](auto& ctx, CIdentifier* id1, CIdentifier* id2) {
        // ID1:ID2
        auto& loc = _locals(ctx);
        auto rhs = new CModuleOutputRHS(
            0,
            id2->getText(),	// Identifier name
            0);				// Null argument list

        delete id2;
        //rhs->setCharPos($3.GetCharPos());
        auto& glob = _globals(ctx);
        auto mo = new CModuleOutput(0, id1, rhs, glob.module_outputs, /*arguments*/ nullptr);
        _val(ctx) = mo;
        loc.releaseOwnership();
        };
    auto _colon_a10 = [](auto& ctx, CIdentifier* id1, size_t n1, CIdentifier* id2) {
        // LINK(params):VAR
        auto& loc = _locals(ctx);
        auto rhs = new CModuleOutputRHS(
            0,
            id2->getText(),	// Identifier name
            nullptr);

        //rhs->setCharPos($3.GetCharPos());
        id2->clearDelegateChildren();
        delete id2;

        auto& glob = _globals(ctx);
        auto mo = new CModuleOutput(0, id1, rhs, glob.module_outputs, /*arguments*/ id1->getArguments());
        _val(ctx) = mo;
        loc.releaseOwnership();
        };
    auto _colon_a01 = [](auto& ctx, CIdentifier* id1, CIdentifier* id2, size_t n2) {
        // LINK:VAR(indices)
        auto& loc = _locals(ctx);
        auto rhs = new CModuleOutputRHS(
            0,
            id2->getText(),	// Identifier name
            id2->getArguments());

        //rhs->setCharPos($3.GetCharPos());
        id2->clearDelegateChildren();
        delete id2;

        auto& glob = _globals(ctx);
        auto mo = new CModuleOutput(0, id1, rhs, glob.module_outputs, /*arguments*/ nullptr);
        _val(ctx) = mo;
        loc.releaseOwnership();
        };
    auto _colon_a11 = [](auto& ctx, CIdentifier* id1, size_t n1, CIdentifier* id2, size_t n2) {
        // LINK(params):VAR(indices)
        auto& loc = _locals(ctx);
        auto rhs = new CModuleOutputRHS(
            0,
            id2->getText(),	// Identifier name
            id2->getArguments());

        //rhs->setCharPos($3.GetCharPos());
        id2->clearDelegateChildren();
        delete id2;

        auto& glob = _globals(ctx);
        auto mo = new CModuleOutput(0, id1, rhs, glob.module_outputs, /*arguments*/ id1->getArguments());
        _val(ctx) = mo;
        loc.releaseOwnership();
        };

    auto expr_8_rhs_a = [](auto& ctx) {
        // SPECIAL CASE for dot and colon.
        // We have matched the 2nd operand of a binary operator dot or colon, but we have not added it to loc.nodes.
        // We now have the 1st operand in loc.nodes[0] and the second in _attr(ctx) 
        auto& loc = _locals(ctx);
        const auto sz = loc.nodes.size();
        if (sz == 1) {

            // check the nodes types
            auto id1 = dynamic_cast<CIdentifier*>(loc.nodes[0]);
            auto id2 = dynamic_cast<CIdentifier*>(_attr(ctx));
            if (id1 && id2) {
                const auto n1 = id1->getArgumentCount();
                const auto n2 = id2->getArgumentCount();

                // check which operator we are dealing with
                if (loc.operators[0] == OperatorEnum::opDot) {
                    // dot
                    if (n1 == 0 && n2 == 0)
                        _dot_a00(ctx, id1, id2);
                    else if (n1 > 0 && n2 == 0)
                        _dot_a10(ctx, id1, n1, id2);
                    else if (n1 == 0 && n2 > 0)
                        _dot_a01(ctx, id1, id2, n2);
                    else //if (n1 > 0 && n2 > 0)
                        _dot_a11(ctx, id1, n1, id2, n2);
                }
                else if (loc.operators[0] == OperatorEnum::opColon) {
                    // colon
                    if (n1 == 0 && n2 == 0)
                        _colon_a00(ctx, id1, id2);
                    else if (n1 > 0 && n2 == 0)
                        _colon_a10(ctx, id1, n1, id2);
                    else if (n1 == 0 && n2 > 0)
                        _colon_a01(ctx, id1, id2, n2);
                    else //if (n1 > 0 && n2 > 0)
                        _colon_a11(ctx, id1, n1, id2, n2);
                }
                else {
                    _pass(ctx) = false;
                    //TODO: error
                    return;
                }
            }
        }
        };



    //----------------------------------------------------------------------------------------------

    auto expr_leaf_a = [](auto& ctx) {
        // We can get here if we have matched the 1st operand successfully, but could not match 
        // the rest of binary expression (operator and/or the 2nd operand have failed).
        // In that case there is only 1 operand in loc.nodes vector, which we return in _val(ctx)

        auto& loc = _locals(ctx);
        const auto sz = loc.nodes.size();
        if (sz == 0) {
            _val(ctx) = _attr(ctx);
        }
        else if (sz == 1) {
            _val(ctx) = loc.nodes[0];
            loc.releaseOwnership();
        }
        else if (sz == 2) {
            // do nothing here and allow expr_rhs to finish the job? NO - create COperator here and store it in loc.nodes[0]
            auto p1 = loc.nodes[0];
            auto p2 = loc.nodes[1];
            auto op = new COperator(0, p1, p2, loc.operators[0]);
            op->setText(OperatorEnum::getOpText(loc.operators[0]));
            loc.nodes.pop_back();
            loc.nodes[0] = op;
            loc.operators.pop_back();
        }
        else {
            // sz >= 3
            // we have a chain of operators with the same precedence, so we just go from left to right and create COperator objects 
            // it is a binary op
            auto root = new COperator(0, loc.nodes[0], loc.nodes[1], loc.operators[0]);
            loc.nodes[0] = loc.nodes[1] = nullptr;

            // A AND B AND C
            size_t j = 1;
            for (size_t i = 2; i < sz; ++i, ++j) {
                root = new COperator(0, root, loc.nodes[i], loc.operators[j]);
                root->setText(OperatorEnum::getOpText(loc.operators[j]));
            }
            loc.nodes.resize(1);
            loc.nodes[0] = root;
            loc.operators.clear();
        }
        };


    // Unary operators:
    auto expr_op_un_a = [](auto& ctx) {
        // this action is called when we have matched an unary op
        auto& loc = _locals(ctx);
        if (loc.op == OperatorEnum::opMinus)
            loc.store(OperatorEnum::opUnaryMinus);
        else if (loc.op == OperatorEnum::opPlus)
            loc.store(OperatorEnum::opUnaryPlus);
        else
            loc.store(loc.op); // opNOT
        };

    auto expr_rhs_un_a = [](auto& ctx) {
        // we have matched an operand of an unary operator
        auto& loc = _locals(ctx);
        const auto sz = loc.nodes.size();
        if (sz == 1) {
            // for all operators in loc.operators starting from the last
            auto& ops = loc.operators;
            CFormulaTreeBase* node = loc.nodes[0];
            while (!ops.empty()) {
                auto lastOp = ops.back();
                if (!isUnary(lastOp))
                    break;
                node = new COperator(0, node, nullptr, lastOp);
                node->setText(OperatorEnum::getOpText(lastOp));
                ops.pop_back();
            }
            _val(ctx) = node;
            loc.releaseOwnership();
        }
        };

    auto expr_leaf_un_a = [](auto& ctx) {
        // For unary op we can get here 
        //  - if we don't have an operator match, then we shall just pass _attr(ctx) to _val(ctx) 
        //  - if we have matched the operator symbol.
        //    In that case there should be no nodes in loc.nodes vector (as we are dealing with an unary op)
        //    and loc.lastOpText should not be empty. Then we just add _attr(ctx) to nodes
        auto& loc = _locals(ctx);
        if (loc.operators.empty() && loc.nodes.empty()) {
            // don't have an unary op matched, so just return _attr(ctx) in _val(ctx)
            _val(ctx) = _attr(ctx);
        }
        else {
            // we have a prefix unary op matched, so add _attr(ctx) to loc.nodes, so that we can create COperator later if we match rhs operand
            loc.store(_attr(ctx));
        }
        };

    ////////////////////////////////////////////////////////////////////////////////////////////////////////
}
