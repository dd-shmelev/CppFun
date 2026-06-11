// XSwitchStmt.h
#pragma once
#pragma message( __FILE__ " included")

namespace prophet_parser {


	auto case_stmt_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		const auto& attr = _attr(ctx); // attr = expr that corresponds to the case-value object stored in the last element of loc.nodes 
		auto sz = loc.nodes.size();
		if (sz >= 1 && attr) {
			auto p = new CCaseStatement(0, /*caseValue:*/ loc.nodes.back(), /*code block:*/attr); // attr is a CCodeBlock returned from inner_statement_list
			if (p) {
				loc.nodes.back() = p; // replace the last child with the new CCaseStatement object
			}
		}
		else {
			_pass(ctx) = false;
		}
		};

	auto default_stmt_a = [](auto& ctx) {
		const auto& attr = _attr(ctx);
		auto& loc = _locals(ctx);
		loc.store(attr); // add default expression
		};



	auto case_stmt_list_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		auto cases = new CCaseStmtList(0);
		CFormulaTreeBase* caseElse = nullptr;
		for (auto node : loc.nodes) {
			if (dynamic_cast<CCaseStatement*>(node)) {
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


	auto endswitch_stmt_a = [](auto& ctx) {
		auto attr = dynamic_cast<CCaseStmtList*>(_attr(ctx));
		auto& loc = _locals(ctx);
		size_t sz = loc.nodes.size();
		if (sz == 1) {
			auto expr = loc.nodes[0];
			CFormulaTreeBase* caseElse = attr->popDefaultStmt();
			auto switchStmt = new CSwitchStatement(0, expr, attr, caseElse);
			_val(ctx) = switchStmt;
			loc.releaseOwnership();
		}
		else {
			// error: less than 2 nodes 
			_pass(ctx) = false;
		}
		};



	auto const case_statement =
		(*newline) >>
		CASE > (
			(CASE_ELSE > colon > (*newline) > inner_compound_statement)[default_stmt_a]
			| (case_value[case_value_a] > colon > (*newline) > inner_compound_statement)[case_stmt_a]
			);


	auto const case_statement_list_def = (+case_statement)[case_stmt_list_a];


	//NOTE: switch_a is defined in Conditional.h
	auto const switch_statement_def =
		(*newline) >>
		(
			SWITCH > open_bracket > expression[switch_a] > close_bracket > (+newline) >
			case_statement_list >
			ENDSWITCH
			)[endswitch_stmt_a] > (*newline)
		;

}
