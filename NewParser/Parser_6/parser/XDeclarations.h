// XDeclarations.h
#pragma once
#pragma message( __FILE__ " included")

// declaration_def is at the bottom of the file

namespace prophet_parser {

	auto const decl_dim_size = number | identifier;

	auto dim_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.store(_attr(ctx)); // store CFormulaTreeBase* arguments in elements 1..n of loc.nodes
		};

	auto dim_list_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		auto dimList = new CDimensionList(0, "dimension list");
		for (auto child : loc.nodes)
			dimList->addDelegateChild(child);
		_val(ctx) = dimList;
		loc.releaseOwnership();
		};

	auto const decl_dim_size_list_def = (decl_dim_size[dim_a] % comma)[dim_list_a];

	auto decl_id_with_args_id_a = [](auto& ctx) {
		// We are in decl_id_with_args rule, trying to match id(arg,...)
		// We have matched identifier already - it is in _attr(ctx) now and we put it in loc.nodes[0], so that we can add arguments later
		auto& loc = _locals(ctx);
		loc.store(_attr(ctx));
		};


	auto decl_id_with_args_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		// we have matched identifier (which should be in loc.nodes[0] now) and a list of its arguments (which are in _attr(ctx))
		auto block = dynamic_cast<CCodeBlock*>(_attr(ctx)); // CCodeBlock* args
		// check now if we are dealing with a block of 2 or more args 
		if (block) {
			if (loc.nodes.size() == 1) {
				// ... and we have a CIdentifier object in loc.nodes[0]
				auto id = dynamic_cast<CIdentifier*>(loc.nodes[0]);
				if (id) {
					auto newId = new CIdentifier(0, id->getText(), block);
					_val(ctx) = newId;
					delete id;
					loc.releaseOwnership();
					return;
				}
			}
		}
		else {
			// single argument in _attr(ctx), which is not a code block
			if (loc.nodes.size() == 1) {
				auto id = dynamic_cast<CIdentifier*>(loc.nodes[0]);
				if (id) {
					auto newId = new CIdentifier(0, id->getText(), _attr(ctx));
					_val(ctx) = newId;
					delete id;
					loc.releaseOwnership();
					return;
				}
			}
		}
		_pass(ctx) = false;
		};


	auto const decl_id_with_args_def =
		(identifier[decl_id_with_args_id_a] >> open_bracket >
			decl_dim_size_list >
			close_bracket)[decl_id_with_args_a];

	//auto decl_id_with_args_confirmed_a = [](auto& ctx) {
	//	auto& loc = _locals(ctx);
	//	//loc.store(_attr(ctx)); // store CIdentifier* returned as _attr(ctx) in the first element of loc.nodes
	//	_val(ctx) = _attr(ctx); // return CIdentifier object as _val(ctx)
	//	};
	//
	//auto decl_id_confirmed_a = [](auto& ctx) {
	//	auto& loc = _locals(ctx);
	//	//loc.store(_attr(ctx)); // store CIdentifier* returned as _attr(ctx) in the first element of loc.nodes
	//	_val(ctx) = _attr(ctx); // return CIdentifier object as _val(ctx)
	//	};

	auto const decl_id_def =
		decl_id_with_args  //[decl_id_with_args_confirmed_a]
		//(identifier[id_a] >> open_bracket > decl_dim_size_list > close_bracket)[id_with_args_a] 
		| identifier  //[decl_id_confirmed_a]
		;


	auto decl_id_a = [](auto& ctx) {
		auto& loc = _locals(ctx); // here we should have CDeclaraionModifier object in loc.nodes[0]
		auto attr = _attr(ctx); // we should have CIdentifier object now in _attr(ctx)
		loc.store(attr); // add it to loc.nodes
		};

	//auto decl_id_list_a = [](auto& ctx) {
	//	auto& loc = _locals(ctx);
	//	};

	auto const decl_id_list = (decl_id[decl_id_a] % comma); // [decl_id_list_a] ;



	auto x_member_type_number_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.dataType = DataTypeEnum::dtRealOrInteger;
		auto dataTypeModifier = new CDataTypeModifier(0, "NUMBER");
		_val(ctx) = dataTypeModifier;
		};

	auto x_member_type_integer_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.dataType = DataTypeEnum::dtInteger;
		auto dataTypeModifier = new CDataTypeModifier(0, "INTEGER");
		_val(ctx) = dataTypeModifier;
		};

	auto x_member_type_real_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.dataType = DataTypeEnum::dtReal;
		auto dataTypeModifier = new CDataTypeModifier(0, "REAL");
		_val(ctx) = dataTypeModifier;
		};

	auto x_member_type_text_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.dataType = DataTypeEnum::dtString;
		auto dataTypeModifier = new CDataTypeModifier(0, "TEXT");
		_val(ctx) = dataTypeModifier;
		};

	// typespec -> x_member_type
	auto const x_member_type_def = NUMBER[x_member_type_number_a]
		| INTEGER[x_member_type_integer_a]
		| REAL[x_member_type_real_a]
		| TEXT_[x_member_type_text_a];


	auto x_member_type_a0 = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.store(_attr(ctx));
		};

	auto x_member_type_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		_val(ctx) = loc.nodes[0];
		loc.releaseOwnership();
		};

	auto x_member_constraint_type_a = [](auto& ctx) {

		// attr_{ size = 4 }	std::vector<CFormulaTreeBase*, std::allocator<CFormulaTreeBase*>>*
		//	[capacity]	4	unsigned __int64
		//	+ [0]	 {m_type = 1 }	CFormulaTreeBase* { CLiteral }
		//	+ [1]	 {m_type = 1 }	CFormulaTreeBase* { CLiteral }
		//	+ [2]	 {m_type = 1 }	CFormulaTreeBase* { CLiteral }
		//	+ [3]	 {m_type = 1 }	CFormulaTreeBase* { CLiteral }

		auto& loc = _locals(ctx);
		std::vector<CLiteral*> v;
		auto& nodeVect = _attr(ctx);
		for (auto p : nodeVect) {
			auto lit = dynamic_cast<CLiteral*>(p);
			if (lit)
				v.push_back(lit);
		}
		auto constrList = new CConstraintList(0, v);

		// we should have CDataTypeModifier object stored in loc.nodes[0] by now
		CDataTypeModifier* dataTypeModifier = dynamic_cast<CDataTypeModifier*>(loc.nodes[0]);
		if (dataTypeModifier) {
			dataTypeModifier->setConstraintList(constrList);
			_val(ctx) = dataTypeModifier;
			loc.releaseOwnership();
		}
		};

	auto x_member_constraint_var_type_a = [](auto& ctx) {

		// attr:
		// std::vector< std::variant< std::vector< CFormulaTreeBase* >, CFormulaTreeBase* > >
		// for example
		// Variable_Constraint ( ID1, ID2(DIM, 1), ID3 ) 
		// -> vector{ CIdentifier(ID1), vector{ CIdentifier(ID2), CIdentifier(DIM), CLiteral(1) }, CIdentifier(ID3) }

		auto& loc = _locals(ctx);
		auto& vectOfVariants = _attr(ctx);

		auto constrList = new CConstraintList(0);

		for (auto& var : vectOfVariants) {
			// check if var is a vector of CFormulaTreeBase* or just a single CFormulaTreeBase*
			if (var.index() == 0) {
				// it is a vector, i.e. identifier (the first element) with a list of arguments (staring from the second element)
				auto& v = std::get<0>(var);
				auto id = dynamic_cast<CIdentifier*>(v[0]);
				if (v.size() > 1) {
					CDimensionList* dimList = nullptr; //new CDimensionList(0, "variable_constraint dimension list");
					for (size_t i = 1; i < v.size(); ++i) {
						//dimList->addDelegateChild(v[i]);
						dimList = new CDimensionList(0, v[i]->getText(), dimList);
					}
					auto newId = new CIdentifier(0, id->getText(), dimList);
					delete id;
					id = newId;
				}
				else {

				}

				constrList->addVariableConstraint(id);

			}
			else {
				// it is a pointer to CIdentifier
				CFormulaTreeBase* p = std::get<1>(var);
				auto id = dynamic_cast<CIdentifier*>(p);
				constrList->addVariableConstraint(id);
			}
		}

		// we should have CDataTypeModifier object stored in loc.nodes[0] by now
		CDataTypeModifier* dataTypeModifier = dynamic_cast<CDataTypeModifier*>(loc.nodes[0]);
		if (dataTypeModifier) {
			dataTypeModifier->setConstraintList(constrList);
			_val(ctx) = dataTypeModifier;
			loc.releaseOwnership();
		}
		};

	auto enum_name_a = [](auto& ctx) {
		auto enumIdentifier = _attr(ctx); // CIdentifier
		auto dataTypeModifier =
			new CDataTypeModifier(0, DataTypeEnum::dtEnum, enumIdentifier->getText()); // , attr);
		delete enumIdentifier;
		_val(ctx) = dataTypeModifier;
		};


	auto const type_modifier_def =
		x_member_type[x_member_type_a0] > (
			(VARIABLE_CONSTRAINT > open_bracket >
				(
					(
						(identifier >> open_bracket > (identifier_or_number % comma) > close_bracket)
						| identifier
					) % comma
				) >				
				close_bracket)[x_member_constraint_var_type_a] |
			(CONSTRAINT > open_bracket > (constant % comma) > close_bracket)[x_member_constraint_type_a] |
			(bp::eps[x_member_type_a])
			)
		| identifier[enum_name_a] //for enums
		;



	auto private_persist_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.declType = DeclTypeEnum::DeclTypes::dcPrivate;
		loc.persistentType = DeclTypeEnum::PersistentTypes::ptePersistent;
		};
	auto private_dynpersist_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.declType = DeclTypeEnum::DeclTypes::dcPrivate;
		loc.persistentType = DeclTypeEnum::PersistentTypes::pteDynamicPersistent;
		};
	auto private_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.declType = DeclTypeEnum::DeclTypes::dcPrivate;
		loc.persistentType = DeclTypeEnum::PersistentTypes::pteNonPersistent;
		};
	auto public_persist_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.declType = DeclTypeEnum::DeclTypes::dcPublic;
		loc.persistentType = DeclTypeEnum::PersistentTypes::ptePersistent;
		};
	auto public_dynpersist_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.declType = DeclTypeEnum::DeclTypes::dcPublic;
		loc.persistentType = DeclTypeEnum::PersistentTypes::pteDynamicPersistent;
		};
	auto public_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.declType = DeclTypeEnum::DeclTypes::dcPublic;
		loc.persistentType = DeclTypeEnum::PersistentTypes::pteNonPersistent;
		};
	auto parameter_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.declType = DeclTypeEnum::DeclTypes::dcParameter;
		loc.persistentType = DeclTypeEnum::PersistentTypes::pteNonPersistent;
		};
	auto local_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		loc.declType = DeclTypeEnum::DeclTypes::dcLocal;
		loc.persistentType = DeclTypeEnum::PersistentTypes::pteNonPersistent;
		};

	auto const declaration_modifier =
		PRIVATE >> PERSISTENT[private_persist_a]
		| PRIVATE >> DYNAMIC_PERSISTENT[private_dynpersist_a]
		| PRIVATE[private_a]
		| PUBLIC >> PERSISTENT[public_persist_a]
		| PUBLIC >> DYNAMIC_PERSISTENT[public_dynpersist_a]
		| PUBLIC[public_a]
		| PARAMETER[parameter_a]
		| LOCAL[local_a]
		;

	auto create_decl_modifier_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		auto declModifier = new CDeclarationModifier(0, loc.declType, loc.persistentType);
		loc.store(declModifier);
		};

	auto create_temp_node_to_hold_identifiers_a = [](auto& ctx) {
		auto& loc = _locals(ctx); // we should have CDeclarationModifier and CIdentifier objects in loc.nodes

		// put CIdentifiers into CTemporaryNode here
		if (loc.nodes.size() > 1) {
			auto temp = new CTemporaryNode(0);
			if (temp)
			{
				for (size_t i = 1; i < loc.nodes.size(); ++i) {
					temp->addChildNode(loc.nodes[i]);
				}
				// put new CTemporaryNode back to nodes[1] and replace id-nodes
				loc.nodes.resize(2);
				loc.nodes[1] = temp;
			}
		}
		};

	auto create_type_modifier_a = [](auto& ctx) {
		auto& loc = _locals(ctx);
		//auto typeModifier = new CDataTypeModifier(0, DataTypeEnum::DataTypeToString(loc.dataType));
		auto typeModifier = _attr(ctx);
		loc.store(typeModifier);
		};

	auto decl_finalise_a = [](auto& ctx) {
		auto& loc = _locals(ctx);

		// get nodes from loc.nodes and construct the final CCodeBlock node
		if (loc.nodes.size() == 3 && loc.nodes[2]){
			auto block = new CCodeBlock(0, "declaration");
			block->addDeclarationStatementsFromParseTree(loc.nodes[0], loc.nodes[1], loc.nodes[2]);
			loc.releaseOwnership();
			_val(ctx) = block;
		}
		else {
			_pass(ctx) = false;
		}
		};

	auto const declaration_def =
		(*newline) >>
		(declaration_modifier[create_decl_modifier_a] >
			decl_id_list[create_temp_node_to_hold_identifiers_a] >
			AS > type_modifier[create_type_modifier_a])[decl_finalise_a] > (*newline);


}
