// XDoWhileStmt.h
#pragma once
#pragma message( __FILE__ " included")

namespace prophet_parser {

	auto for_each_id_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.store(_attr(ctx)); // loop variable CIdentifier* - store it in loc.nodes[0]
		};

	auto do_while_loop_a1 = [](auto& ctx) {
		auto& loc = _locals(ctx);
		if (loc.nodes.size() == 2) {
			auto doWhileLoop = new CWhileLoop(0, false,
				loc.nodes[0],	// Test expr
				loc.nodes[1]);	// Body (inner_statement_list)
			_val(ctx) = doWhileLoop;
			loc.releaseOwnership();
		}
		else {
			// error
			_pass(ctx) = false;
		}
		};

	auto do_while_loop_a2 = [](auto& ctx) {
		auto& loc = _locals(ctx);
		auto attr = _attr(ctx);
		if (loc.nodes.size() == 1) {
			auto doWhileLoop = new CWhileLoop(0, true, // Test at end
				attr,	// Test expr
				loc.nodes[0]);	// Body (inner_statement_list)
			_val(ctx) = doWhileLoop;
			loc.releaseOwnership();
		}
		else {
			// error
			_pass(ctx) = false;
		}
		};

	auto const do_while_loop_statement_def = //DO > WHILE
		((+newline) | bp::eps) >>
		DO >> WHILE > expr_1[local_node_a] > newline >
		inner_compound_statement[local_node_a] >
		LOOP[do_while_loop_a1] > ((+newline) | bp::eps)
		| ((+newline) | bp::eps) >>
		DO > inner_compound_statement[local_node_a] >
		LOOP > WHILE > expr_1[do_while_loop_a2] > ((+newline) | bp::eps)
		;

}
