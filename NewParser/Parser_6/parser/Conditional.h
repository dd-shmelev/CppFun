// Conditional.h
#pragma once
#pragma message( __FILE__ " included")

namespace prophet_parser {

	// when re-entering the rule recursively, only the attribute variable (_attr(ctx) in your semantic actions)
	// is unique to that instance of the rule. All the other state of the uppermost instance of that rule is shared.
	// This includes the value of the rule (_val(ctx)), and the locals and parameters to the rule. In other words,
	// _val(ctx) returns a reference to the same object in every instance of a recursive rule. This is because each
	// instance of the rule needs a place to put the attribute it generates from its parse. However, we only want
	// a single return value for the uppermost rule; if each instance had a separate value in _val(ctx), then it 
	// would be impossible to build up the result of a recursive rule step by step during in the evaluation of 
	// the recursive instantiations.


	auto if_expr_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		const auto& attr = _attr(ctx);
		loc.store(attr);
		};

	auto if_then_else_expr_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		if (loc.nodes.size() == 3) {
			auto condExpr = new CConditionalExpression(0, loc.nodes[0], loc.nodes[1], loc.nodes[2]);
			_val(ctx) = condExpr;
			loc.releaseOwnership();
		}
		else {
			_pass(ctx) = false;
		}
		};

	auto const if_expr_def =
		(IF > expression[if_expr_a]
	> THEN > expression[if_expr_a]
	> ELSE > expression[if_expr_a])
		[if_then_else_expr_a];

	auto const case_value = constant
		| id_with_args
		| enum_elem
		| identifier
		;



	auto case_value_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		const auto& attr = _attr(ctx);
		loc.store(attr); // add temporarily - it will be replaced with CCaseExpression object when we match the corresponding expression
		};

	auto case_expr_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		const auto& attr = _attr(ctx); // attr = expr that corresponds to the case-value object stored in the last element of loc.nodes 
		auto sz = loc.nodes.size();
		if (sz >= 1 && attr) {
			auto p = new CCaseExpression(0, /*caseValue:*/ loc.nodes.back(), /*expr:*/attr);
			if (p) {
				loc.nodes.back() = p; // replace the last child with the new CCaseExpression object
			}
		}
		else {
			_pass(ctx) = false;
		}
		};

	auto default_expr_a = [](auto& ctx) {
		const auto& attr = _attr(ctx);
		auto& loc = _locals(ctx);
		loc.store(attr); // add default expression
		};

	auto const case_expr =
		CASE > (
			(CASE_ELSE > colon > expression)[default_expr_a]
			| (case_value[case_value_a] > colon > expression)[case_expr_a]
			);

	auto case_clause_list_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		auto cases = new CCaseExprList(0);
		CFormulaTreeBase* caseElse = nullptr;
		for (auto node : loc.nodes) {
			if (dynamic_cast<CCaseExpression*>(node)) {
				cases->add(node);
			}
			else {
				if (caseElse) {
					// report error: more than one default expressions
				}
				caseElse = node;
			}
		}
		cases->add(caseElse);
		loc.releaseOwnership();
		_val(ctx) = cases;
		};


	auto const case_clause_list_def = (+case_expr)[case_clause_list_a];

	auto switch_a = [](auto& ctx) {
		const auto& attr = _attr(ctx);
		auto& loc = _locals(ctx);
		loc.store(attr); // add switch expr as the first child to loc.nodes
		};

	auto endswitch_a = [](auto& ctx) {
		auto attr = dynamic_cast<CCaseExprList*>(_attr(ctx));
		auto& loc = _locals(ctx);
		size_t sz = loc.nodes.size();
		if (sz == 1) {
			auto expr = loc.nodes[0];
			CFormulaTreeBase* caseElse = attr->popDefaultExpr();
			auto switchExpr = new CSwitchExpression(0, expr, attr, caseElse);
			_val(ctx) = switchExpr;
			loc.releaseOwnership();
		}
		else {
			// error: less than 2 nodes 
			_pass(ctx) = false;
		}
		};

	auto const switch_expr_def =
		(SWITCH > open_bracket > expression[switch_a] > close_bracket > case_clause_list > ENDSWITCH)[endswitch_a]
		;

}
