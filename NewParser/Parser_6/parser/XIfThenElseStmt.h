// XIfThenElseStmt.h
#pragma once
#pragma message( __FILE__ " included")

namespace prophet_parser {


	auto endif_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		if (loc.nodes.size() == 2) {
			auto ifStmt = new CConditionalStatement(0,
				loc.nodes[0],	// if clause
				loc.nodes[1],	// then clause
				"IF-THEN-ENDIF");
			_val(ctx) = ifStmt;
			loc.releaseOwnership();
		}
		else if (loc.nodes.size() == 3) {
			auto ifStmt = new CConditionalStatement(0,
				loc.nodes[0],	// if clause
				loc.nodes[1],	// then clause
				loc.nodes[2],	// else clause
				"IF-THEN-ELSE-ENDIF");
			_val(ctx) = ifStmt;
			loc.releaseOwnership();
		}
		else if (loc.nodes.size() > 3) {
			auto count = loc.nodes.size();
			CConditionalStatement* prev = nullptr;
			CConditionalStatement* last = nullptr;
			// check if we have ELSEIF-THEN-ELSE-ENDIF or ELSEIF-THEN-ENDIF (without ELSE) in the end
			bool elseClausePresent = (count % 2);
			if (elseClausePresent) {
				last = new CConditionalStatement(0,
					loc.nodes[count - 3],	// elseif clause
					loc.nodes[count - 2],	// then clause
					loc.nodes[count - 1],	// else clause
					"ELSEIF-THEN-ELSE-ENDIF");
				count -= 3;
			}
			else {
				last = new CConditionalStatement(0,
					loc.nodes[count - 2],	// elseif clause
					loc.nodes[count - 1],	// then clause
					"ELSEIF-THEN-ENDIF");
				count -= 2;
			}

			while (count > 2) {
				prev = new CConditionalStatement(0,
					loc.nodes[count - 2],	// elseif clause
					loc.nodes[count - 1],	// then clause
					last,
					"ELSEIF-THEN");
				count -= 2;
				last = prev;
			}

			auto ifStmt = new CConditionalStatement(0,
				loc.nodes[0],	// if clause
				loc.nodes[1],	// then clause
				last,				// elseif clause
				"IF-THEN-ENDIF");
			_val(ctx) = ifStmt;
			loc.releaseOwnership();
		}
		else {
			// error
			_pass(ctx) = false;
		}
		};

	auto const if_then_else_statement_def =
		(*newline) >>
		IF > expr_1[local_node_a] >
		THEN > inner_compound_statement[local_node_a] >
		*(ELSEIF > expr_1[local_node_a] >
			THEN > inner_compound_statement[local_node_a]) >
		((ELSE > inner_compound_statement[local_node_a] > ENDIF[endif_a])
			| (ENDIF[endif_a])) >
		(*newline)
		;

}
