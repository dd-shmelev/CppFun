// ExtendedFormula.h
#pragma once
#pragma message( __FILE__ " included")

namespace prophet_parser {

	auto local_node_a = [](auto& ctx) {
		_locals(ctx).store(_attr(ctx));
		};

	auto null_local_node_a = [](auto& ctx) {
		_locals(ctx).store(nullptr);
		};


	auto declaration_list_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		if (!loc.nodes.empty()) {
			auto block = new CCodeBlock(0, "declaration list");
			for (auto node : loc.nodes) {
				block->addDelegateChild(node);
			}
			loc.releaseOwnership();
			_val(ctx) = block;
		}
		};


	auto const declaration_list_def = (+declaration[local_node_a])[declaration_list_a];


	auto statement_list_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		if (!loc.nodes.empty()) {
			auto block = new CCodeBlock(0, "statement list");
			for (auto node : loc.nodes) {
				block->addDelegateChild(node);
			}
			loc.releaseOwnership();
			_val(ctx) = block;
		}
		};

	auto option_a = [](auto& ctx) {
		auto id = dynamic_cast<CIdentifier*>(_attr(ctx));
		if (id) {
			auto option_id = new COptionIdentifier(0, id->getText());
			_val(ctx) = option_id;
			id->clearDelegateChildren();
			delete id;
		}
		else {
			_pass(ctx) = false;
		}
		};

	auto const option_def = (OPTION > identifier)[option_a] > (*newline);



	auto const statement_list_def =
		(+(statement | declaration | option)[local_node_a])[statement_list_a];


	auto const constraint_list_def = +(constant % comma);


	auto parameterised_xf_a = [](auto& ctx) {
		auto id = dynamic_cast<CIdentifier*>(_attr(ctx));
		if (id) {
			auto args = id->getArguments();
			auto pxfInst = new CExtendedParamInstance(0, id->getText(), args);
			_val(ctx) = pxfInst;
			id->clearDelegateChildren();
			delete id;
		}
		else {
			_pass(ctx) = false;
		}
		};

	auto const parameterised_xf_inst_def = 
		(*newline) >>
			(('#'_l) > id_with_args)[parameterised_xf_a] >
			(*newline)
		;

	auto const ext_formula_def = // function_header >> statement_list
		parameterised_xf_inst 
		| statement_list
		//| function_header >> statement_list
		//| function_header
		;

}


#include "XDeclarations.h"


namespace prophet_parser {

	auto trace_a = [](auto& ctx) {
		auto attr = _attr(ctx);
		_val(ctx) = attr;
		};

	auto const statement_def =
		assignment_statement[trace_a]
		| for_each_statement[trace_a] // do for_each before for_next as they both start with FOR keyword
		| for_next_statement[trace_a]
		| do_while_loop_statement[trace_a]
		| if_then_else_statement[trace_a]
		| switch_statement[trace_a]
		| return_statement[trace_a]
		| quitloop_statement[trace_a]
		| quitformula_statement[trace_a]
		| (*newline) >> id_with_args[trace_a] > (*newline)
		| (*newline) >> identifier[trace_a] > (*newline)
		| (*newline) >> expr_8[trace_a] > (*newline)
		;


	auto assignment_stmt_a = [](auto& ctx) {
		auto expr = _attr(ctx); // rhs expression
		auto& loc = _locals(ctx);
		if (loc.nodes.size() == 1) { // there should be only 1 child (CTemporaryNode*) that stores all lValues as nodes
			auto tmp = dynamic_cast<CTemporaryNode*>(loc.nodes[0]);
			if (tmp) {
				auto block = new CCodeBlock(0, "list of assignment statements");
				auto& vect = tmp->getChildren();
				for (size_t i = 0; i < vect.size(); ++i) {
					// for each lhs node create a separate CAssignment object
					auto assign = new CAssignment(0, /*lVal*/ vect[i], /*rVal*/expr, /*text*/":=", /*rValIsChild*/(i == 0));
					block->appendStatement(assign);
				}
				tmp->clearDelegateChildren(); // remove nodes but don't delete em!
				delete tmp;
				loc.nodes[0] = block; // replace CTemporary with CCodeBlock
				//loc.releaseOwnership(); we don't call releaseOwnership here because we want tmp object to be deleted when loc is destroyed
				//_val(ctx) = block;
				return;
			}
			else {
				// if there is no CCodeBlock object then error
				_pass(ctx) = false;
			}
		}
		_pass(ctx) = false;
		};

	auto assignment_stmt_a1 = [](auto& ctx) { // called on bp::eol
		auto& loc = _locals(ctx);
		if (loc.nodes.size() == 1) {
			_val(ctx) = loc.nodes[0];
			loc.releaseOwnership();
			return;
		}
		_pass(ctx) = false;
		};

	auto const assignment_statement_def = // NOTE that each assignment statement produces a CCodeBlock that has a list of CAssignment's as nodes to cover the case of chained lvalues: X:=Y:=...
		(lvalues[local_node_a] > expr_1[assignment_stmt_a] > (+newline | bp::eoi))[assignment_stmt_a1];


	auto inner_stmt_lst_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		// check if CCodeBlock is needed
		if (loc.nodes.size() > 1) {
			auto block = new CCodeBlock(0, "inner statement list");
			// now transfer each node from loc.nodes to the new block
			for (auto node : loc.nodes)
				block->addDelegateChild(node);
			_val(ctx) = block;
			loc.releaseOwnership();
		}
		else if (loc.nodes.size() == 1) {
			// there is only 1 node, so no need to create a block
			_val(ctx) = loc.nodes[0];
			loc.releaseOwnership();
		}
		else {
			// error
			_pass(ctx) = false;
		}
		};

	auto const inner_statement_list_def =
		(*statement[local_node_a])[inner_stmt_lst_a]; // assuming that each statement should end with bp::eol|bp::eoi

	auto inner_compound_stmt_a = [](auto& ctx) {
		_val(ctx) = _attr(ctx);
		};

	auto const inner_compound_statement_def =
		(*bp::eol) >> inner_statement_list[inner_compound_stmt_a] // skip bp::eol's in the beginning (if any)
		| inner_statement_list[inner_compound_stmt_a];

}

#include "XForNextStmt.h"

#include "XForEachStmt.h"

#include "XIfThenElseStmt.h"

#include "XDoWhileStmt.h"

#include "XSwitchStmt.h"

namespace prophet_parser {

	auto return_expr_a = [](auto& ctx) {
		auto const& attr = _attr(ctx);
		auto& loc = _locals(ctx);
		loc.store(attr);
		};


	auto return_stmt_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		if (loc.nodes.size() == 1) {
			_val(ctx) = new CReturn(0, loc.nodes[0]);
			loc.releaseOwnership();
		}
		else {
			_val(ctx) = new CReturn(0, nullptr);
		}

		};

	auto const return_statement_def =
		(*newline) >>
		RETURN > (-expression[return_expr_a])[return_stmt_a] > (*newline)
		;

	auto quitloop_stmt_a = [](auto& ctx) {
		_val(ctx) = new CQuitloop(0);
		};

	auto const quitloop_statement_def =
		(*newline) >>
		QUITLOOP[quitloop_stmt_a] > (*newline)
		;

	auto quitformula_stmt_a = [](auto& ctx) {
		_val(ctx) = new CQuitloop(0);
		};

	auto const quitformula_statement_def =
		(*newline) >>
		QUITFORMULA[quitformula_stmt_a] > (*newline)
		;


	auto const lvalue_def =
		id_with_args >> assign_op
		| identifier >> assign_op
		;

	auto lvalue_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.store(_attr(ctx)); // store them in loc.nodes
		};

	auto lvalues_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		if (!loc.nodes.empty()) {
			CTemporaryNode* tmp = new CTemporaryNode(0);
			for (auto node : loc.nodes) {
				tmp->addDelegateChild(node); // store nodes as nodes of tmp
			}
			loc.releaseOwnership();
			_val(ctx) = tmp;
			return;
		}
		_pass(ctx) = false;
		};

	auto const lvalues_def = (*lvalue[lvalue_a])[lvalues_a];

	auto std_a = [](auto& ctx) {
		_val(ctx) = _attr(ctx);
		};

	auto const extended_formula_def = ext_formula; // [std_a] ;
}
