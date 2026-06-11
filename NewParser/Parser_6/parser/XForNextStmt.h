// XForNextStmt.h
#pragma once
#pragma message( __FILE__ " included")

namespace prophet_parser {


	//#define DEBUG_FOR_NEXT

#ifdef DEBUG_FOR_NEXT

	auto for_lvalue_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.store(_attr(ctx)); // loop variable CIdentifier* - store it in loc.nodes[0] // add_node_a
		};

	auto for_from_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.store(_attr(ctx)); // first value. Could be CLiteral=0, for example - store it in loc.nodes[1] // add_node_a
		};

	auto for_to_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.store(_attr(ctx)); // last value. Could be CLiteral=10 - store it in loc.nodes[2] // add_node_a
		};

	auto for_step_a0 = [](auto& ctx) {
		auto& loc = _locals(ctx);
		// nothing here
		};

	auto for_step_a1 = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.store(_attr(ctx)); // step - store it in loc.nodes[3] // local_node_a null_local_node_a
		};

	auto for_step_a2 = [](auto& ctx) {
		auto& loc = _locals(ctx);
		//loc.store(_attr(ctx)); // step - store it in loc.nodes[3]
		};

	auto for_nostep_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.store(nullptr); // step - store it in loc.nodes[3]
		};

	auto for_body_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.store(_attr(ctx)); // loop body CCodeBlock* // rename this action into add_node_a
		};

	auto for_next_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		if (loc.nodes.size() == 5) {
			//	e.g. for i := 1 to 10 step 2 \n x := x + i \n next
			auto forLoop = new CForLoop(0,
				loc.nodes[0],	// i Loop variable (lvalue CIdentifier)
				loc.nodes[1],	// 1 First value
				loc.nodes[2],	// 10 Last value
				loc.nodes[3],	// 2 Step (can be nullptr)
				loc.nodes[4]);	// Body (inner_statement_list)
			_val(ctx) = forLoop;
			loc.releaseOwnership();
		}
		else {
			// error
			_pass(ctx) = false;
		}
		};

	auto const for_next_statement_def =
		(*newline) >>
		FOR >> lvalue[for_lvalue_a] > expr_4[for_from_a] >
		TO > expr_4[for_to_a] > (
			STEP[for_step_a0] > expr_4[for_step_a1]
			| bp::eps[for_nostep_a]
			)[for_step_a2] > newline >
		inner_compound_statement[for_body_a] >
		NEXT[for_next_a] > (*newline);
	;


#else // DEBUG_FOR_NEXT

	auto for_next_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		if (loc.nodes.size() == 5) {
			//	e.g. for i := 1 to 10 step 2 \n x := x + i \n next
			auto forLoop = new CForLoop(0,
				loc.nodes[0],	// i Loop variable (lvalue CIdentifier)
				loc.nodes[1],	// 1 First value
				loc.nodes[2],	// 10 Last value
				loc.nodes[3],	// 2 Step (can be nullptr)
				loc.nodes[4]);	// Body (inner_statement_list)
			_val(ctx) = forLoop;
			loc.releaseOwnership();
		}
		else {
			// error
			_pass(ctx) = false;
		}
		};

	auto const for_next_statement_def =
		(*newline) >>
		FOR >> lvalue[local_node_a] > expr_4[local_node_a] >
		TO > expr_4[local_node_a] > (
			STEP > expr_4[local_node_a]
			| bp::eps[null_local_node_a]
			) > newline >
		inner_compound_statement[local_node_a] >
		NEXT[for_next_a] > (*newline);
	;


#endif // DEBUG_FOR_NEXT

}
