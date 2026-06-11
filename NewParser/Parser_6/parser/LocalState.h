// LocalState.h
#pragma once
#pragma message( __FILE__ " included")

namespace prophet_parser {

    // LocalState will be default constructed by the rule, and made available
    // within semantic actions used in the rule as _locals(ctx). This gives the rule some local
    // state, if it needs it. The type of LocalState can be anything regular. It could be a single
    // value, a struct containing multiple values, or a tuple, among others.

    // RuleLocalState

    struct LocalState
    {
        LocalState() :
            declType(DeclTypeEnum::DeclTypes::dcUnknown),
            persistentType(DeclTypeEnum::PersistentTypes::pteNonPersistent),
            dataType(DataTypeEnum::dtUnknown),
            op(OperatorEnum::opUnknown)
        {
            //std::cout << "\n*** LocalState c-tor (addr=" << this << ") ";
        }

        ~LocalState() {
            for (auto node : nodes)
                delete node;
            //std::cout << "\n*** LocalState d-tor (addr=" << this << ") ";
        }

        void store(CFormulaTreeBase* attr) {
            nodes.push_back(attr);
        }

        void store(OperatorEnum::Operators op_) {
            operators.push_back(op_);
        }

        void store(CFormulaTreeBase* attr, OperatorEnum::Operators op_) {
            nodes.push_back(attr);
            operators.push_back(op_);
        }

        void releaseOwnership() {
            // Releasing ownership, so that ~LocalState does not delete the nodes
            nodes.clear();
            operators.clear();
        }

        std::vector<CFormulaTreeBase*> nodes;
        std::vector<OperatorEnum::Operators> operators;

        // see DeclTypeEnum namespace 
        DeclTypeEnum::DeclTypes declType;
        DeclTypeEnum::PersistentTypes persistentType;
        DataTypeEnum::DataTypes dataType;
        OperatorEnum::Operators op;
    };


    bool isUnary(OperatorEnum::Operators op_) {
        return op_ == OperatorEnum::opNOT
            || op_ == OperatorEnum::opUnaryMinus
            || op_ == OperatorEnum::opUnaryPlus;
    }

    OperatorEnum::Operators getOp(const std::string& text, bool unary = false) {
        //std::transform(text.begin(), text.end(), text.begin(), [](auto c) { return std::toupper(c); });
        static std::unordered_map<std::string, OperatorEnum::Operators> _unaryOpMap = {
            {"NOT", OperatorEnum::opNOT },
            {"!", OperatorEnum::opNOT },
            {"-", OperatorEnum::opUnaryMinus },
            {"+", OperatorEnum::opUnaryPlus },
        };
        static std::unordered_map<std::string, OperatorEnum::Operators> _binaryOpMap = {
            {"EQ", OperatorEnum::opEQ }, {"=", OperatorEnum::opEQ },
            {"LT", OperatorEnum::opLT }, {"<", OperatorEnum::opLT },
            {"LE", OperatorEnum::opLE }, {"<=", OperatorEnum::opLE },
            {"GT", OperatorEnum::opGT }, {">", OperatorEnum::opGT },
            {"GE", OperatorEnum::opGE }, {">=", OperatorEnum::opGE },
            {"NE", OperatorEnum::opNE }, {"!=", OperatorEnum::opNE }, {"<>", OperatorEnum::opNE },
            {"*", OperatorEnum::opTimes },
            {"/", OperatorEnum::opDivide },
            {"%", OperatorEnum::opModulus },
            {"^", OperatorEnum::opPower },
            {"+", OperatorEnum::opPlus },
            {"-", OperatorEnum::opMinus },
            {"OR", OperatorEnum::opOR }, {"||", OperatorEnum::opOR },
            {"AND", OperatorEnum::opAND }, {"&&", OperatorEnum::opAND },
            {"\\", OperatorEnum::opChain },
            {"->", OperatorEnum::opMap },
            {".", OperatorEnum::opDot },
            {":", OperatorEnum::opColon },
        };
        if (unary) {
            const auto it = _unaryOpMap.find(text);
            if (it == _unaryOpMap.end())
                return OperatorEnum::opUnknown;
            else
                return it->second;
        }
        else {
            const auto it = _binaryOpMap.find(text);
            if (it == _binaryOpMap.end())
                return OperatorEnum::opUnknown;
            else
                return it->second;
        }
    }

}
