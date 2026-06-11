// XForEachStmt.h
#pragma once
#pragma message( __FILE__ " included")

namespace prophet_parser {

	auto for_each_next_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		if (loc.nodes.size() == 2) {
			//	e.g. 
			// for each C 
			//	body
			// next
			auto forEachLoop = new CForEachLoop(0,
				loc.nodes[0],	// Loop variable (CIdentifier)
				loc.nodes[1]);	// Body (inner_statement_list)
			_val(ctx) = forEachLoop;
			loc.releaseOwnership();
		}
		else {
			// error
			_pass(ctx) = false;
		}

		};


	auto const for_each_statement_def =
		((+newline) | bp::eps) >>
		FOR >> EACH > identifier[local_node_a] > newline >
		inner_compound_statement[local_node_a] >
		NEXT[for_each_next_a] > ((+newline) | bp::eps);
	;

}
