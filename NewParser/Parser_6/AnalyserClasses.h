#pragma once

#include <string>
#include <vector>
#include <iostream>
#include <list> 


class CValue;
class CFormulaTreeBase;
class CCodeBlock;

class CDeclarationModifier;
class CTemporaryNode;
class CDataTypeModifier;
class CEnumType;
class CModuleOutputRHS;
class CModuleOutput;
class ModuleOutputReference;
typedef std::unordered_set<std::shared_ptr<ModuleOutputReference>> ModuleOutputReferenceBag;

typedef std::list<CFormulaTreeBase*> FormulaList;

// Helper funcs
const CEnumType* GetEnumTypeByName(const std::string& name); //CEnumManager::getInstance()->lookupType(p1->getText());

namespace plugindef {
    class PlugInDefinition;
}

class CPlugInManager;

const plugindef::PlugInDefinition* GetPluginDef(); // lexer->m_pluginManager->lookup($1.GetText());


class CLiteral;
class CIdentifier;
typedef std::vector<CLiteral*> ConstraintVector;                          // Placed here for easy access
typedef std::vector<CIdentifier*>          IdentifierVector;             // Placed here for easy access

namespace DeclTypeEnum
{
    //             Your actual types
    enum DeclTypes
    {
        dcUnknown = 0,
        dcPublic = 1,
        dcPrivate = 2,
        dcLocal = 3,
        dcParameter = 4,
        dcGlobal = 5
    };

    enum PersistentTypes
    {
        pteNonPersistent = 0,
        ptePersistent = 1,
        pteDynamicPersistent = 2
    };

    inline std::string DeclTypeToString(DeclTypeEnum::DeclTypes dc)
    {
        switch (dc)
        {
        case dcUnknown:
            return "";
        case dcPublic:
            return "public";
        case dcPrivate:
            return "private";
        case dcLocal:
            return "local";
        case dcParameter:
            return "parameter";
        case dcGlobal:
            return "global";
        default:
            //throw prtl::exception("Invalid declaration type");
            ;
        }
    }

} // namespace


// Enum of data types and associated functions
class DataTypeEnum
{
public:

    //             Your actual data types
//#include <codegen/DataType.h>
    typedef unsigned int DataTypes;
    enum /*DataTypeEnum*/
    {
        dtReal = 0,
        dtString = 1,
        dtBool = 2,
        dtInteger = 3,
        dtUnknown = 4,
        dtRealOrInteger = 5,
        dtVoid = 6,
        dtEnum = 7
    };


//             Legality of conversion, e.g. assining an int into a double
    enum CompatibilityLevels
    {
        clFine = 0,                                        // No worries
        clDataLoss = 1,                                        // Precision or sign loss (e.g. real into int)
        clIllegal = 2,                                        // Complete mismatch
        clUnknown = 3                                                          // Complete error
    };

private:
    //             Prevent creation
    DataTypeEnum() = delete;

    //             Initialise the map
    static void LoadUp();

public:

    //             Tidy up on shutdown
    static void Destroy();

    //             Convert a string to the corresponding enum
    static DataTypes StringToDataType(std::string asString) {
        if (asString == "UNKNOWN") return DataTypeEnum::dtUnknown;
        if (asString == "NUMBER") return DataTypeEnum::dtRealOrInteger;
        if (asString == "TEXT") return DataTypeEnum::dtString;
        if (asString == "REAL") return DataTypeEnum::dtReal;
        if (asString == "VOID") return DataTypeEnum::dtVoid;
        if (asString == "BOOL") return DataTypeEnum::dtBool;
        if (asString == "INTEGER") return DataTypeEnum::dtInteger;
        if (asString == "ENUM") return DataTypeEnum::dtEnum;
        return DataTypeEnum::dtUnknown;
    }

    //             Convert a enum to the corresponding string
    static std::string DataTypeToString(DataTypes dt) {
        switch (dt) {
        case DataTypeEnum::dtUnknown:return "UNKNOWN";
        case DataTypeEnum::dtRealOrInteger:return "NUMBER";
        case DataTypeEnum::dtString:return "TEXT";
        case DataTypeEnum::dtReal:return "REAL";
        case DataTypeEnum::dtVoid:return "VOID";
        case DataTypeEnum::dtBool:return "BOOL";
        case DataTypeEnum::dtInteger:return "INTEGER";
        case DataTypeEnum::dtEnum:return "ENUM";
        default:return "UNKNOWN";
        }
    }

    //             See if its okay to say something like lhs = rhs
    static CompatibilityLevels GetAssignmentCompatibility
    (
        DataTypes          lhs,
        DataTypes          rhs,
        bool               allowUnknowns                              // If one of the types is unknown, do we allow them as compatible
    );

    // Gets the type most compatible with the two types passed in, particularly with respect to their comparability.
    // Returns 'unknown' if there is no suitable type.
    static DataTypes getCompatibleType(DataTypes dt1, DataTypes dt2)
    {
        if (dt1 == dt2)
            return dt1;

        switch (dt1)
        {
        case dtRealOrInteger:
            switch (dt2)
            {
            case dtRealOrInteger: return dtRealOrInteger;
            case dtReal: return dtReal;
            case dtString: return dtUnknown;
            case dtInteger: return dtRealOrInteger;
            }
            break;
        case dtReal:
            switch (dt2)
            {
            case dtRealOrInteger: return dtReal;
            case dtReal: return dtReal;
            case dtString: return dtUnknown;
            case dtInteger: return dtReal;
            }
            break;
        case dtString:
            switch (dt2)
            {
            case dtRealOrInteger: return dtUnknown;
            case dtReal: return dtUnknown;
            case dtString: return dtString;
            case dtInteger: return dtUnknown;
            }
            break;
        case dtInteger:
            switch (dt2)
            {
            case dtRealOrInteger: return dtRealOrInteger;
            case dtReal: return dtReal;
            case dtString: return dtUnknown;
            case dtInteger: return dtInteger;
            }
            break;
        }

        return DataTypeEnum::dtUnknown;
    }

    //             Is it a real or an int (for now)
    static bool IsNumeric(DataTypes type) { return type == dtReal || type == dtInteger || type == dtRealOrInteger; }

    //             Get the C++ type as a string (with slightly different rules for extended formulae)
    static std::string GetCPPType(DataTypes type, bool forExtForm = false);

    //             Get a C++ type when used as a function parameter
    static std::string GetCPPParameterType(DataTypes type);

    //             Get the enum as a string
    static std::string GetCPPEnumValue(DataTypes type);

    //             Get an initial value as a C++ string
    static std::string GetDefaultCPPValue(DataTypes type, bool forExtForm = false);

    //             Does the data type have a default constructor in C++
    static bool        HasDefaultConstructor(DataTypes type);

//    static DataTypes PlugInDataTypeToDataType(plugindef::DataType plugInDataType);
};//DataTypeEnum


//enum OperatorEnum::Operators

// Enum of declaration types, and associated functions
class OperatorEnum
{
public:
    //             Your actual operators
    enum Operators
    {
        opUnknown,
        opEQ,
        opLT,
        opLE,
        opGT,
        opGE,
        opNE,
        opTimes,
        opDivide,
        opModulus,
        opPower,
        opPlus,
        opMinus,
        opOR,
        opAND,
        opNOT,
        opUnaryMinus,
        opUnaryPlus,
        opChain,
        opMap,
        opDot,
        opColon
    };

    static const auto& getUnaryOpMap() {
        static const std::unordered_map<std::string, OperatorEnum::Operators> _unaryOpMap = {
            {"NOT", OperatorEnum::opNOT },
            {"!", OperatorEnum::opNOT },
            {"-", OperatorEnum::opUnaryMinus },
            {"+", OperatorEnum::opUnaryPlus },
        };
        return _unaryOpMap;
    }
   
    static const auto& getBinaryOpMap() {
        static const std::unordered_map<std::string, OperatorEnum::Operators> _binaryOpMap = {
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
        return _binaryOpMap;
    }

    static OperatorEnum::Operators getOp(const std::string& text, bool unary = false) {
        //std::transform(text.begin(), text.end(), text.begin(), [](auto c) { return std::toupper(c); });
        if (unary) {
            const auto& _unaryOpMap = OperatorEnum::getUnaryOpMap();
            const auto it = _unaryOpMap.find(text);
            if (it == _unaryOpMap.end())
                return OperatorEnum::opUnknown;
            else
                return it->second;
        }
        else {
            const auto& _binaryOpMap = OperatorEnum::getBinaryOpMap();
            const auto it = _binaryOpMap.find(text);
            if (it == _binaryOpMap.end())
                return OperatorEnum::opUnknown;
            else
                return it->second;
        }
    }

    static const char* getOpText(OperatorEnum::Operators op) {
        switch (op) {
        case opUnknown: return "Unkown";
        case opEQ: return "EQ";
        case opLT: return "LT";
        case opLE: return "LE";
        case opGT: return "GT";
        case opGE: return "GE";
        case opNE: return "NE";
        case opTimes: return "*";
        case opDivide: return "/";
        case opModulus: return "%";
        case opPower: return "^";
        case opPlus: return "+";
        case opMinus: return "-";
        case opOR: return "OR";
        case opAND: return "AND";
        case opNOT: return "NOT";
        case opUnaryMinus: return "-";
        case opUnaryPlus: return "+";
        case opChain: return "\\";
        case opMap: return "->";
        case opDot: return ".";
        case opColon: return ":";
        default: return "Error";
        }
    
    }

    static bool isUnary(OperatorEnum::Operators op) {
        return op == OperatorEnum::opNOT
            || op == OperatorEnum::opUnaryMinus
            || op == OperatorEnum::opUnaryPlus;
        //const auto it = _unaryOpMap.find(text);
        //if (it == _unaryOpMap.end())
    }


    //private:
    //    //             Cannot create objects
    //    OperatorEnum() = delete;
    //
    //    //             Load up the maps
    //    static void LoadUp();
    //
    //public:
    //    //             Tidy up on shutdown
    //    static void Destroy();
    //
    //    //             Get the enum from the name
    //    static Operators   StringToOpType(const std::string& asString);
    //
    //    //             Get the name form the enum
    //    static std::string OpTypeToString(Operators op);
    //
    //    //             Get the enum from the symbol
    //    static std::string OpTypeToSymbol(Operators op);
};//OperatorEnum




class CFormulaTreeBase;

class CVariableHandle;
class CDeclaration;
class CParamExtFormInstanceVisitor;
class IInternalVariableVisitor;
class COperator;

enum Parentage { peFirstChildBad, peGood, peBad, peFirstChildGood };

class CFormulaTreeBase;
typedef std::vector<CFormulaTreeBase*> CChildVector;

class CFormulaTreeBase
{
    friend class CFormulaTreeGarbageTracker;	// In case the parser leaks
    friend class CTemporaryNode;

private:
    int m_lineNo;

    std::string			m_ExpressionText;		// Text of the expression represented
    int					m_PositionInFormula;	// Position of that text in the whole formula

    bool m_IsInArrayFunction;

    //	Default primitive step for the typeCouldBe () template method
//    virtual bool doTypeCouldBe(DataTypeEnum::DataTypes /*type*/) const { return false; }

//    ReferencedVariables m_ReferencedVariables;

public:
    void addDelegateChild(CFormulaTreeBase* child)
    {
        //             Pop them in the list
        if (child)
            m_Children.push_back(child);
    }

    void clearDelegateChildren()
    {
        m_Children.clear();
    }

protected:
    //	List of direct children. Set up by derived class. 
    //	Just here for ease of applying generic functions such as delegation and final deletion
    CChildVector	m_Children;

    //	Protected to ensure abstractness
    CFormulaTreeBase(int lineNo, const std::string& text = "") : m_lineNo(lineNo), m_ExpressionText(text) {
        //std::cout << "CFormulaTreeBase c-tor " << m_ExpressionText << "\n";
    }

    mutable const CVariableHandle* m_CompileTimeValueVariable;

    //    mutable CValueSet m_ValueSet;

public:
    //ReferencedVariables* getReferencedVariablesPtr() { return &m_ReferencedVariables; }
    //const ReferencedVariables& getReferencedVariables() const { return m_ReferencedVariables; }

    inline int GetLineNo() const { return m_lineNo; }

    //    void setInAccumulationAndChildren();
    inline bool getInAccumulation() const { return m_IsInArrayFunction; }

    virtual ~CFormulaTreeBase() {
        //std::cout << "~CFormulaTreeBase d-tor " << m_ExpressionText << "\n";
    }

    //	Access methods
    inline void	setText(const std::string& text) { m_ExpressionText = text; }
    inline const std::string& getText() const { return m_ExpressionText; }

    inline void setCharPos(int pos) { m_PositionInFormula = pos; }
    inline int  getCharPos() const { return m_PositionInFormula; }

    inline const CChildVector& getChildren() const { return m_Children; }
    inline void removeChild(CFormulaTreeBase* ch) {
        CChildVector newVect;
        for (auto c : m_Children)
            if (c != ch)
                newVect.push_back(c);
        m_Children.swap(newVect);
    }
};

class CFormulaTreeNode : public CFormulaTreeBase
{
public:
    CFormulaTreeNode() : CFormulaTreeBase(0, "Default Node") {
        //std::cout << "\nCFormulaTreeNode default c-tor (addr=" << this << ")";
    }
    CFormulaTreeNode(int lineNo, std::string text) : CFormulaTreeBase(lineNo, text) {
        //std::cout << "\nCFormulaTreeNode c-tor (" << text << ") ";
    }
    ~CFormulaTreeNode() noexcept override {
        //std::cout << "\n~CFormulaTreeNode d-tor (" << getText() << ")\n";
        deleteChildren();
    }

    void deleteChildren() {
        //std::cout << "Deleting children (" << m_Children.size() << "):\n";
        for (auto child : m_Children) {
            if (child)
                delete child;
        }
    }
};


class CExpression : public CFormulaTreeBase {
public:
    CExpression(int lineNo, const std::string& text) : CFormulaTreeBase(lineNo, text)
    {
        //std::cout << " CExpression ctor (" << text << ")";
    }

    ~CExpression() override
    {
        //std::cout << " CExpression dtor (" << getText() << ")";
    }
};

class CLiteral : public CExpression {

private:
    //CDeclaration	m_Details;		// Details of the type etc of the literal
    //mutable CValue* m_Stored;		// Converted form of value if there is special formatting

    int m_type = 0;
public: 
    CLiteral(int lineNo, const std::string& text, /*DataTypeEnum::DataTypes*/ int type) : m_type(type), CExpression(lineNo, text) {
        //if (m_type == DataTypeEnum::dtReal)
        //    std::cout << " CLiteral ctor (" << text << ")";
    }
    ~CLiteral() override {
        //if (m_type == DataTypeEnum::dtReal)
        //    std::cout << " ~CLiteral d-tor (" << getText() << ")";
    }

};

//class CDimensionUser : public CExpression {
//public: CDimensionUser(int lineNo, const std::string& text) : CExpression(lineNo, text) {}
//};
//
//
//class CIdentifier : public CDimensionUser {
//public: CIdentifier(int lineNo, const std::string& text) : CDimensionUser(lineNo, text) {}
//};
//




// A TemporaryNode used used as a container during parsing only, and should not be used by any
// of the visitors.
class CTemporaryNode : public CFormulaTreeBase
{
public:
    explicit CTemporaryNode(int lineNo) : CFormulaTreeBase(lineNo) {}

    CTemporaryNode(int lineNo, CFormulaTreeBase* child) : CFormulaTreeBase(lineNo) { addDelegateChild(child); }

    ~CTemporaryNode() override {}

    void addChildNode(CFormulaTreeBase* child) { addDelegateChild(child); }

    static CTemporaryNode* toObject(CFormulaTreeBase* obj) { return dynamic_cast<CTemporaryNode*>(obj); }

    static const CTemporaryNode* toObject(const CFormulaTreeBase* obj) { return dynamic_cast<const CTemporaryNode*>(obj); }

    typedef std::vector<CFormulaTreeBase*> NodeList;
    void convertToList(NodeList& flatTree)
    {
        std::vector<CFormulaTreeBase*>::const_iterator iter = m_Children.begin();
        while (iter != m_Children.end())
        {
            CFormulaTreeBase* child = *iter;
            CTemporaryNode* tempNode = toObject(child);

            if (tempNode == NULL)
            {
                flatTree.push_back(child);
            }
            else
            {
                tempNode->convertToList(flatTree);
                delete tempNode;
            }

            ++iter;
        }

        clearDelegateChildren(); // remove our children but dont delete em!
    }

    // Overrides
public:
    //             Standard leaf node accept. Any delegation is left to the visitor itself   
//    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

    //             Get the data type of the expression
//    DataTypeEnum::DataTypes getReturnType() const override { return DataTypeEnum::dtUnknown; }

    // No compile time value
 //   const CValue* getCompiletimeValue() const override { return NULL; }
};



// A DeclarationModifier is used to specifiy additional properties for a declaration,
// for example PUBLIC, PRIVATE etc.
class CDeclarationModifier : public CTemporaryNode
{
private:
    DeclTypeEnum::DeclTypes       m_Declaration;
    DeclTypeEnum::PersistentTypes m_Persistent;

public:

    DeclTypeEnum::PersistentTypes getPersistent() const { return m_Persistent; }
    DeclTypeEnum::DeclTypes getDeclaration() const { return m_Declaration; }

    CDeclarationModifier(int lineNo, DeclTypeEnum::DeclTypes Declaration, DeclTypeEnum::PersistentTypes Persistent)
        : CTemporaryNode(lineNo), m_Declaration(Declaration), m_Persistent(Persistent)
    {
    }
};



class CConstraintList;


// A DataTypeModifier is used to specifiy additional properties for a data type,
// for example CONSTRAINT.
class CDataTypeModifier : public CTemporaryNode
{
private:
    DataTypeEnum::DataTypes m_dataType;                                                           // Text, real etc.

    CConstraintList* m_constraintList;

    std::string m_enumIdentifier;

public:

    void setConstraintList(CConstraintList* lst) {
        m_constraintList = lst;
    }

    CDataTypeModifier(int lineNo, const std::string& dataType, CFormulaTreeBase* constraintListNode = NULL)
        : CTemporaryNode(lineNo),
        m_dataType(DataTypeEnum::StringToDataType(dataType))
    {
        if (constraintListNode)
        {
            //CConstraintList* constraintListNodeAsConstraintList = dynamic_cast<CConstraintList*>(constraintListNode);
            //if (constraintListNodeAsConstraintList)
            //{
            //    m_constraintList = constraintListNodeAsConstraintList;
            //}
            //else
            //{
            //    m_constraintList = new CConstraintList(GetLineNo());

            //    CTemporaryNode* tempNode = CTemporaryNode::toObject(constraintListNode);
            //    if (tempNode)
            //    {
            //        // Convert the temporary-node tree into a list.
            //        CTemporaryNode::NodeList nodeList;
            //        tempNode->convertToList(nodeList);

            //        // Add each id_with_or_without_args to m_constraintList's variable constraints
            //        CTemporaryNode::NodeList::iterator iter = nodeList.begin();
            //        while (iter != nodeList.end())
            //        {
            //            CIdentifier* ident = dynamic_cast<CIdentifier*>(*iter);
            //            if (ident != NULL)
            //            {
            //                m_constraintList->addVariableConstraint(ident);
            //            }
            //            ++iter;
            //        }
            //        delete tempNode;
            //    }
            //}
            ////	Hand over responsibility for deletion etc. to base class
            //addDelegateChild(m_constraintList);
        }
        else
        {
            m_constraintList = nullptr;
        }
    }


    CDataTypeModifier(int lineNo, DataTypeEnum::DataTypes dataType, const std::string& enumIdentifier) :
        CTemporaryNode(lineNo),
        m_dataType(dataType),
        m_constraintList(NULL),
        m_enumIdentifier(enumIdentifier)
    {
        int iii = 0;
    }

    virtual ~CDataTypeModifier()
    {

    }


    CDataTypeModifier(const CDataTypeModifier&) = delete;
    CDataTypeModifier& operator=(const CDataTypeModifier&) = delete;

    DataTypeEnum::DataTypes getDataType() const { return m_dataType; }

    CConstraintList* getConstraintList() { return m_constraintList; }

    const std::string& getEnumName() const { return m_enumIdentifier; }
};


// Abstract syntax tree base class for anything which does not return a value
class CStatement : public CFormulaTreeBase
{
protected:
    //             P{rotected to ensure abstractness
    explicit CStatement(int lineNo, const std::string& text = "") : CFormulaTreeBase(lineNo, text) {}

public:
    ~CStatement() override {}

    //             Defining quality of a statement is that it returns void
//    DataTypeEnum::DataTypes getReturnType() const override { return DataTypeEnum::dtVoid; }

    //             Has no value, compiletime or otherwise
//    const CValue* getCompiletimeValue() const override { return nullptr; }
};


class CIdentifier;
class CEnumElementAccessorRHS;
class CEnumType;


class DimSpecification
{
public:
    DimSpecification() : isEnum(false), dimSize(-1), enumType(-1) {}

    void SetNumber(int num) { isEnum = false; dimSize = num; enumName.clear(); }
    void SetEnum(const std::string& name);
    bool isDimEnum() const { return isEnum; }
    int getDimSize() const { return dimSize; }
    std::string getEnumName() const { return enumName; }
    int getEnumType() const { return enumType; }

    void SetEnumSize(int size) { dimSize = size; }

    bool operator==(const DimSpecification& other) const
    {
        return (isEnum == other.isEnum && dimSize == other.dimSize && enumName == other.enumName && enumType == other.enumType);
    }

private:
    bool isEnum;
    int dimSize;
    std::string enumName;
    int enumType;
};




typedef std::vector <DimSpecification> DimensionVector;



// Class storing details of a variable declaration
class CDeclaration
{
private:
    CDeclaration()
        : 
        m_Type((DataTypeEnum::DataTypes)-1), m_Declaration(DeclTypeEnum::dcUnknown), 
        m_Constant(false), m_Value(nullptr), m_EnumType(nullptr), m_isUdfParameter(false), m_validValues(nullptr),
        m_hasArrayVariableConstraint(false), m_DataType((DataTypeEnum::DataTypes)-1), 
        m_IsGlobalTime(false), m_IsIgnore(false), m_Persistent(DeclTypeEnum::pteNonPersistent), m_TOffset(-1)
    {
    }
    friend class CVariableHandle;

    std::string					m_VariableName;		// Name of it
    DataTypeEnum::DataTypes		m_Type;				// Text, real etc.
    DeclTypeEnum::DeclTypes		m_Declaration;		// Public, private etc.
    DimensionVector				m_Dimensions;		// Dimensions if an array
    std::vector<std::string>	m_DimensionNames;	// Names of dimension
    bool						m_Constant;			// Can it be changed?
    CValue*                     m_Value;			// Value (if appropriate)
    const CEnumType*            m_EnumType;
    std::string					m_EnumName;
    bool						m_isUdfParameter;	// local name would be different



    // Possible values the variable can take
    // Maybe something like:
    ConstraintVector*       m_validValues;		// owners pointers
    bool					m_hasArrayVariableConstraint;


    //DDS:
    mutable DataTypeEnum::DataTypes	m_DataType;			// Text, real etc.
    //DDS: min and max values will be used in future for more aggressive optimisations
    //CValue*						m_Min;
    //CValue*						m_Max;

    bool						m_IsGlobalTime;		// Is this the famous 'T' (as opposed to just a local 'T')
    bool						m_IsIgnore;			// Is this a stand in for a variable as yet undefined
    DeclTypeEnum::PersistentTypes	m_Persistent;		// All values retained in memory.  For EF members only.
    // 0 - non-persistent, 1 - persistent, 2 - dynamic persistent

    int							m_TOffset;


public:

    //	Construct for variable
//	Construct for variable
    CDeclaration(const std::string& identifier,
        DeclTypeEnum::DeclTypes	declType,
        const std::string& dataType,
        bool isUdfParmameter = false,
        DeclTypeEnum::PersistentTypes	persistent = DeclTypeEnum::pteNonPersistent);

    CDeclaration(const std::string& identifier,
        DeclTypeEnum::DeclTypes	declType,
        DataTypeEnum::DataTypes	dataType,
        bool isUdfParmameter = false,
        DeclTypeEnum::PersistentTypes	persistent = DeclTypeEnum::pteNonPersistent);

    //	Construct for literal (delcaration type is implicit
    CDeclaration(const std::string& value,
        DataTypeEnum::DataTypes	dataType,
        bool isUdfParmameter = false,
        DeclTypeEnum::PersistentTypes	persistent = DeclTypeEnum::pteNonPersistent);

    CDeclaration(const CDeclaration& decl)
    {
        *this = decl;
    }
    //    CDeclaration& operator=(const CDeclaration& src);

    virtual ~CDeclaration() {}

    void initDataType() const
    {
        if (m_Type >= DataTypeEnum::dtEnum) // variables declared as Enums should as Enums
            m_DataType = m_Type;
        else if (!m_Constant && m_Declaration != DeclTypeEnum::dcGlobal && m_Declaration != DeclTypeEnum::dcParameter && m_Type == DataTypeEnum::dtReal) // NUMBER
            m_DataType = DataTypeEnum::dtRealOrInteger;
        else
            m_DataType = m_Type;
    }

    const CEnumType* getEnumType() const { return m_EnumType; }
    void setEnumType(const CEnumType* et) { m_EnumType = et; }

    const std::string& getEnumName() const { return m_EnumName; }
    void setEnumName(const std::string& name) { m_EnumName = name; }

    //	Add another dimension of the given size and optional name
    void addDimension(int size, const std::string& name = "", const std::string& enumName = "");

    //	Ditch all the dimensions
    void resetDimensions();

    //	Copy over a whole list of dimensions
    template <typename InputIterator>
    void setDimensions(InputIterator first, InputIterator last)
    {
        //m_Dimensions.clear();
        //std::copy(first, last, std::back_inserter(m_Dimensions));
    }

    // Copy over a whole list of constraints
    // Note CDeclaration takes ownership of the CLiteral objects.
    void setConstraints(const ConstraintVector::const_iterator& first, const ConstraintVector::const_iterator& last, bool hasArrayVariableConstraint);

    //	Access methods
 /*   void setIsGlobalTime(bool isGlobalTime) { m_IsGlobalTime = isGlobalTime; }
    bool isGlobalTime() const { return m_IsGlobalTime; }

    const DimensionVector& getDimensions() const { return m_Dimensions; }
    int getDimensionSize(int dim) const { return m_Dimensions[dim].getDimSize(); }
    const std::vector<std::string>& getDimensionNames() const { return m_DimensionNames; }
    const std::string& getName() const { return m_VariableName; }
    void setName(const std::string& newName) { m_VariableName = newName; }*/

    //DataTypeEnum::DataTypes getDeclaredDataType() const {
    //    return m_Type;
    //}

    //DataTypeEnum::DataTypes getDataType() const {
    //    if (m_Type == DataTypeEnum::dtReal && m_DataType == DataTypeEnum::dtInteger)
    //        return DataTypeEnum::dtInteger;
    //    return m_Type;
    //}

    //std::string getResultsDataType() const
    //{
    //    switch (getDataType())
    //    {
    //    case DataTypeEnum::dtString:
    //        return "res::StringDataType";
    //    case DataTypeEnum::dtReal:
    //        return "res::DoubleDataType";
    //    case DataTypeEnum::dtInteger:
    //        return "res::IntDataType";
    //    default:
    //        if (getDataType() >= DataTypeEnum::dtEnum)
    //            return "res::IntDataType";
    //        else
    //            return "(res::DataType)-1";
    //    }
    //}

//    DeclTypeEnum::DeclTypes getDeclType() const { return m_Declaration; }

    const CValue* getValue() const { return m_Value; }

    const ConstraintVector* getValidValues() const { return m_validValues; }
    bool getHasArrayVariableConstraint() const { return m_hasArrayVariableConstraint; }

    bool isValueAcceptable(const CValue& value) const;

    bool isConstant() const { return m_Constant; }

    //    bool isIgnore() const { return m_IsIgnore; }
    //    void setIsIgnore(bool is) { m_IsIgnore = is; }
    bool getIsUdfParameter() const { return m_isUdfParameter; }

    void setDataType(DataTypeEnum::DataTypes dataType) { m_Type = dataType; }
    void setFinalDetectedDataType(DataTypeEnum::DataTypes dataType) const { m_DataType = dataType; }

    DataTypeEnum::DataTypes getDetectedDataType() const { return m_DataType; }


    //DeclTypeEnum::PersistentTypes getPersistent() const
    //{
    //    // Use this code if you want all declarations to be persistent...
    //    //if (m_Declaration == DeclTypeEnum::dcParameter)
    //    //	return false;
    //    //else
    //    //	return true;
    //    return m_Persistent;
    //}

    int getTOffset() const { return m_TOffset; }

    //    void save(FILE* f) const;
};



// Class representing a local variable declaration in an Extended Formula
class CDeclarationStatement : public CStatement
{
private:

    CDeclaration m_Details;                                                         // Details of declaration
    CFormulaTreeBase* m_Dimensions;                                              // Dimensions as generated by parser

    CConstraintList* m_ConstraintList;
    //std::shared_ptr<CErrorLog>     m_ConstraintErrors;

public:

    //             Constructor for non-array
    CDeclarationStatement(int lineNo,
        const std::string& identifier,
        int charPos,
        CDeclarationModifier& modify,
        CDataTypeModifier& dataTypeModifier,
        const std::string& text);// : CStatement(lineNo){}

    //             Constructor for array
    CDeclarationStatement(int lineNo,
        const std::string& identifier,
        int charPos,
        CDeclarationModifier& modify,
        CDataTypeModifier& dataTypeModifier,
        CFormulaTreeBase* dimensions,
        const std::string& text);
    //: CStatement(lineNo) {}

    ~CDeclarationStatement() override {}

    //             Standard leaf node accept. Any delegation is left to the visitor itself   
 //    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

     //             Access methods

 //    const CDeclaration& getDetails() const { return m_Details; }

 //    std::shared_ptr<CErrorLog> getConstraintErrors() const { return m_ConstraintErrors; }

 //    void updateDataType(DataTypeEnum::DataTypes type) {
 //        m_Details.setDataType(type);
 //        m_Details.setFinalDetectedDataType(type);
 //    }

 //    CFormulaTreeBase* getDimensions() const { return m_Dimensions; }

     //             Pull dimensions in from child to local vector
 //    void condenseDimensions();

     //             Pull constraints in from child to local vector
 //    void condenseConstraints(const std::string& formulaText);
};



// Class representing a collection of statements in an Extended Formula
class CCodeBlock : public CStatement
{
public:

    CCodeBlock(int lineNo, const std::string& text) : CStatement(lineNo, text)
    {}
    ~CCodeBlock() override {}

    ////             Standard leaf node accept. Any delegation is called explictly the visitor itself
    //void accept(IInternalVariableVisitor& visitor) override;

    //             Add a statement (appended in execution order)
    void appendStatement(CFormulaTreeBase* statement) {
        addDelegateChild(statement);
    }

    //             Absorb any children which are also (directly) code blocks into this one to flatten out the structure
    void condenseChildren() {

    }

    //    Parentage isBadParent() const override { return (getText() != "argument list") ? peBad : peGood; }

        //             Number of statements
    size_t getStatementCount() const { return m_Children.size(); }

    //             Get nth statement
    CFormulaTreeBase* getStatement(size_t n) const { return m_Children[n]; }

    //             Converts the given identifier tree into CAssignment objects and then adding to this code block
    void addAssignmentsFromIdentifierTree(CFormulaTreeBase* identifierTree, CFormulaTreeBase* expression) {
        //TODO:
    }

    // Converts the given parse tree into CDeclarationStatement objects + adds them to this code block
    void addDeclarationStatementsFromParseTree(CFormulaTreeBase* modifierNode, CFormulaTreeBase* identifierTree, CFormulaTreeBase* typeModifierNode);

};



class COperator : public CFormulaTreeBase {
private:

    OperatorEnum::Operators			m_Operator;	// The operator symbol

    CFormulaTreeBase* m_LHS;		// Left or only argument
    CFormulaTreeBase* m_RHS;		// Optional right argument

public:
    COperator(int i, int j, int k, OperatorEnum::Operators op, const std::string& text) : m_Operator(op), CFormulaTreeBase(i, text) {
    }
    COperator(int lineNo, CFormulaTreeBase* lVal, CFormulaTreeBase* rVal, OperatorEnum::Operators op) : m_LHS(lVal), m_RHS(rVal), m_Operator(op), CFormulaTreeBase(lineNo, "") {
        //std::cout << " COperator ctor (" 
        //    << (lVal ? lVal->getText() : "") << ", " 
        //    << (rVal ? rVal->getText() : "")
        //    << ")";
        addDelegateChild(lVal);
        addDelegateChild(rVal);
    }
    ~COperator() override {
        //std::cout << " COperator dtor (" << getChildren()[0]->getText() << ", " << getChildren()[1]->getText() << ")";
    }
};


// Base class for all syntax nodes which have dimensions or arguments

class CDimensionUser : public CExpression
{
private:
    mutable CFormulaTreeBase* m_Arguments;                 // Single argument or a code block of several

public:
    CDimensionUser(int lineNo, const std::string& text, CFormulaTreeBase* arguments) 
        : CExpression(lineNo, text), m_Arguments(arguments) {
        //	Hand over responsibility for deletion etc. to base class
        addDelegateChild(m_Arguments);
    }
//    CDimensionUser(CDimensionUser& du) {}
    ~CDimensionUser() override {}

    size_t getArgumentCount() const
    {
        const CCodeBlock* codeBlock = NULL;

        if (getChildren().size() > 0)
            m_Arguments = getChildren()[0];
        else
            m_Arguments = NULL;

        codeBlock = dynamic_cast <const CCodeBlock*> (m_Arguments);

        if (codeBlock)
            return codeBlock->getStatementCount();		// Arguments are in the code block
        else if (m_Arguments)
            return 1;									// Not a block, so it's the argument
        else
            return 0;									// No argument at all
        //if
    }//CDimensionUser::getArgumentCount

    CFormulaTreeBase* getArgument(size_t i) const { return m_Arguments; }
    bool isArgumentOkay(size_t i) const {}

    CFormulaTreeBase* getArguments() { return m_Arguments; }


    void removeChildren(bool andKillThem = true) {}
};


class CEnumIdentifier;
class CEnumElementIdentifier;
class CIdentifierBodyBase;
class CDeclaration;
class CDimensionIdentifier;
class CGlobalVariableIdentifier;
class CFunctionIdentifier;
class CLocalVariableIdentifier;
class CInnerVariableManager;
class CVariableHandle;
class CPlugInIdentifier;
class CPlugInFunctor;

// Abstract syntax tree node representimg any identifier.
// May have parameters or indexers. Acts as a handle to a body representing
// the actual type of the identifier (function, variable etc)
class CIdentifier : public CDimensionUser
{
public:
    //             Type to indicate whether we can determine one and only one body

    enum BodyCount {
        bdUnknown,                              // Body not yet looked for
        bdNone,                                              // No body can be found
        bdOne,                                 // Extactly one body found
        bdTooMany
    };                     // More than one possible body found

private:

//    BodyCount m_BodyCount;                // Indicator of the state of our body
    bool m_LHSOfExtended;      // Does this identifier feature on the left hand side of a dot
    bool m_LHSOfModuleOutput;// Does this identifier feature on the left hand side of a colon
    
//    CIdentifierBodyBase* m_Body;                                                             // Body could be function, local variable, dimension or global variable
    
//    bool m_IsT;                                                  // This identifier is T (i.e.) time
    //DataTypeEnum::DataTypes m_DataType;                                    // Only used for VAR_NAME
    ////             See if we could be a variable reference and return it or NULL
    //CGlobalVariableIdentifier* tryGlobalBody(const CInnerVariableManager* library) const;
    ////             See if we could be a function call and return it or NULL
    //CIdentifierBodyBase* tryFunctionBody(const CInnerVariableManager* library) const;
    ////             See if we could be a local variable reference and return it or NULL       
    //CLocalVariableIdentifier* tryLocalBody(const CDeclaration* decl) const;
    ////             See if we could be a dimension reference and return it or NULL            
    //CDimensionIdentifier* tryDimensionBody(const CInnerVariableManager* library) const;
    //CEnumIdentifier* tryEnumBody(const CInnerVariableManager* library) const;
    //CEnumElementIdentifier* tryEnumElementBody(const CInnerVariableManager* library) const;
    //CPlugInIdentifier* tryPlugInBody() const;                  // const CInnerVariableManager* library) const;

public:
    CIdentifier(int lineNo, const std::string& text, CFormulaTreeBase* arguments = NULL) : CDimensionUser(lineNo, text, arguments)
    {
    }
    ~CIdentifier() override 
    {
    }

    //             Standard leaf node accept. Any delegation is left to the visitor itself   
//    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

    //             Get the data type of the identifier
//    DataTypeEnum::DataTypes getReturnType() const override;

    //             Get the data type of the identifier
    //virtual void setReturnType(DataTypeEnum::DataTypes dataType)
    //{
    //    PRTL_ASSERT(getFunctor() && getFunctor()->getFunctionName() == "VAR_NAME"); // only for VAR_NAME
    //    PRTL_ASSERT(dataType != DataTypeEnum::dtUnknown);
    //    m_DataType = dataType;
    //}

    //             If we can determine our arguments, set them in the vector and return success
//    bool getCompiletimeArguments(CFunctionDefinition::ValueArgumentList& args) const;

    //             Return the compiletime value, if any, otherwise NULL
//    const CValue* getCompiletimeValue() const override;
//    std::string generateCode(const CFunctionCallContext& context); // const;

    //             Sets up the body for function, local variable or global variable.
    //             AllowHiding means that multiple declarations are valid and the one at closest scope will be used
//    BodyCount determineBody(const CDeclaration* decl, const CInnerVariableManager* library);

    //             Return the cahced values of body count
//    BodyCount getBodyCount() const { PRTL_ASSERT(m_BodyCount != bdUnknown); return m_BodyCount; }
    //             Ditch the body
//    void loseBody();
//    CIdentifierBodyBase* getBody() { return m_Body; }
//    const CIdentifierBodyBase* getBodyConst() const { return m_Body; }

    //             Get the variable handle (or NULL if it's not a variable)
//    const CVariableHandle* getGlobalVariable() const;

    //             Get the functor (or NULL if it's not a function)
//    virtual const CFunctionDefinition* getFunctor() const;
//    virtual void clearFunctor() const;
    //             Get the local variable body (or NULL)  
//    const CLocalVariableIdentifier* getLocalVariable() const;

    //             Access methods
//    void setLHSOfExtended() { m_LHSOfExtended = true; }
//    bool getLHSOfExtended() const { return m_LHSOfExtended; }

//    void setLHSOfModuleOutput() { m_LHSOfModuleOutput = true; }
//    bool getLHSOfModuleOutput() const { return m_LHSOfModuleOutput; }

//    bool isT() const override { return m_IsT; }
//    void setIsT() { m_IsT = true; }

    //             Can the identifier be assigned into
//    bool isLVal(const CVariableHandle* thisVar) const override;

    //             If the body is a local variable, get its declaration
//    const CDeclaration* getLocalDeclaration() const override;

//    void CreateResolvedDimension(int value);
//    void CreateResolvedExtFormParameter(const CValue* value);
//    void CreatePluginFunction(const CPlugInFunctor* func, const CIdentifier* ownerNode);
//    bool optimisedFor() override;

//    static bool isIdentifier(const CFormulaTreeBase* node, const std::string& name);


//    virtual bool isFunctionIdentifier() const;

//protected:
//    void setBody(CFunctionIdentifier* body);
};




// Syntax node representing a list of dimensions

class CDimensionList : public CFormulaTreeBase
{
private:
     
    DimensionVector m_Dimensions;                          // The dimensions as a simple flat list
    CFormulaTreeBase* m_NextDimension;                       // Built up by parser (which constructs them as a linked list), but may be null later

public:

    CDimensionList(int lineNo, const std::string& intAsString, CFormulaTreeBase* nextDim = 0);
    ~CDimensionList() override;

    //             Access methods
//    const DimensionVector& getDimensions() const { return m_Dimensions; }
//    CFormulaTreeBase* getNextDimension() const { return              m_NextDimension; }

    //             Standard leaf node accept. Any delegation is left to the visitor itself   
 //   void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

    //  Compress chained dimensions into single layer
//    void condenseDimensions();

    //             Meaningless, really
//    DataTypeEnum::DataTypes getReturnType() const override { return DataTypeEnum::dtUnknown; }

    //             Has no value, compiletime or otherwise
//    const CValue* getCompiletimeValue() const override { return NULL; }
};







// If/else section from an Standard Formula
class CConditionalExpression : public CExpression
{
public:
    enum  CondExprBrunchType { cebtUNKNOWN = 0, cebtT_GT_DUR_M = 1, cebtUNREACHABLE = 2 };

private:

    CFormulaTreeBase* m_Test;                                               // Boolean (hopefully) expression to test

    CFormulaTreeBase* m_TrueValue;   // What to return if it's true
    CFormulaTreeBase* m_FalseValue; // What to return if it's not

    // The following flags are set by IfStmtAnalysingVisitor
    // and used by SequenceVisitor
    int m_TrueValueFlags;
    int m_FalseValueFlags;

    bool m_isEmbedded;             // Is this expression is embedded in another non-conditional expression

public:
    CConditionalExpression(int lineNo, CFormulaTreeBase* test, CFormulaTreeBase* trueAction, CFormulaTreeBase* falseAction) : 
        CExpression(0, ""),
        m_Test(test), m_TrueValue(trueAction), m_FalseValue(falseAction),
        m_isEmbedded(true)
    {
        // Hand over responsibility for deletion etc. to base class
        addDelegateChild(m_Test);
        addDelegateChild(m_TrueValue);
        addDelegateChild(m_FalseValue);
    }
    ~CConditionalExpression() override {}

    //             Standard leaf node accept. Any delegation is left to the visitor itself   
//    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

    //             Access methods
    CFormulaTreeBase* getTest() const { return m_Test; }
    void setTest(CFormulaTreeBase* val) { m_Test = val; }

    CFormulaTreeBase* getTrueValue() const { return m_TrueValue; }
    void setTrueValue(CFormulaTreeBase* val) { m_TrueValue = val; }

    CFormulaTreeBase* getFalseValue() const { return m_FalseValue; }
    void setFalseValue(CFormulaTreeBase* val) { m_FalseValue = val; }

    //             Return type of expression
//    DataTypeEnum::DataTypes getReturnType() const override;

    //             Compile time evaluation (or NULL if not evaluable)
//    const CValue* getCompiletimeValue() const override;

//    void getBranchIncluded(bool* trueIncluded, bool* falseIncluded) const;

    virtual int getTrueValueFlags() const { return m_TrueValueFlags; }
    virtual int getFalseValueFlags() const { return m_FalseValueFlags; }
    virtual void setTrueValueFlags(int flags) { m_TrueValueFlags = flags; }
    virtual void setFalseValueFlags(int flags) { m_FalseValueFlags = flags; }

    bool getIsEmbedded() const { return m_isEmbedded; }
    void setIsEmbedded(bool val) { m_isEmbedded = val; }
};



template<class BASE, class CASE, class CASELIST>
class CSwitchBase : public BASE
{
protected:
    CFormulaTreeBase* m_switchExpr;
    FormulaList m_cases;
    FormulaList m_reachableCases;
    CFormulaTreeBase* m_default;
    bool m_isDefaultReachable;

public:
    CSwitchBase(int lineNo, const char* txt, CFormulaTreeBase* switchExpr, CFormulaTreeBase* cases, CFormulaTreeBase* def)
        : BASE(lineNo, txt), m_switchExpr(switchExpr), m_default(def), m_isDefaultReachable(true)
    {
        //PRTL_ASSERT(m_switchExpr);
        //PRTL_ASSERT(cases);
        BASE::addDelegateChild(m_switchExpr);
        if (m_default)
            BASE::addDelegateChild(m_default);

        //TODO:!!!
        auto caselist = dynamic_cast<CASELIST*>(cases);
        if (caselist)
        {
            //m_cases = caselist;
            caselist->condense(m_cases);
            //delete caselist; // CCaseStmtList
            std::for_each(m_cases.begin(), m_cases.end(),
                [this](CFormulaTreeBase* c) {
                    BASE::addDelegateChild(c);
                    //m_cases.push_back(c);
                });
            delete caselist;
        }
        else
        {
            // A single case statement
            //PRTL_ASSERT(dynamic_cast<CASE*>(cases));
            m_cases.push_back(cases);
            BASE::addDelegateChild(cases);
        }

        m_reachableCases = m_cases;
    }

    ~CSwitchBase() override {}

    inline CFormulaTreeBase* getSwitchExpression() const noexcept { return m_switchExpr; }

    inline const FormulaList& getCases() const noexcept { return m_cases; }

    inline const FormulaList& getReachableCases() const noexcept { return m_reachableCases; }

    inline bool isDefaultReachable() const noexcept { return m_isDefaultReachable; }

    inline CFormulaTreeBase* getDefault() const noexcept { return m_default; }

    inline void findReachableCases()
    {}

    inline CFormulaTreeBase* getCompiletimeCase() const
    {
        CFormulaTreeBase* ret = nullptr;
        return ret;
    }

};



class CCaseExpression : public CExpression
{
private:
    CFormulaTreeBase* m_caseValue;		// should be a CIdentifier or CLiteral
    CFormulaTreeBase* m_expr;			// should be a CExpression

public:
    CCaseExpression(int lineNo, CFormulaTreeBase* caseValue, CFormulaTreeBase* expr)
        : CExpression(lineNo, "CASE-EXPR"), m_caseValue(caseValue), m_expr(expr)
    {
        addDelegateChild(m_caseValue);
        addDelegateChild(m_expr);
    }

    ~CCaseExpression() override {}

    inline CFormulaTreeBase* getCaseValue() const noexcept { return m_caseValue; }
    inline CFormulaTreeBase* get() const noexcept { return m_expr; }
};

// This is a temporary structure only used by the parsing.
class CCaseExprList : public CExpression
{
private:
    FormulaList m_cases;

public:
    explicit CCaseExprList(int lineNo) : CExpression(lineNo, "CASE-EXPR-LIST") 
    {
    }

    ~CCaseExprList() override 
    {
    }

    void add(CFormulaTreeBase* expr)
    {
        m_cases.push_back(expr);
    }

    FormulaList& getCases() { return m_cases; }

    CFormulaTreeBase* popDefaultExpr() {
        if (m_cases.empty())
            return nullptr;
        auto p = m_cases.back();
        if (!dynamic_cast<CCaseExpression*>(p)) {
            m_cases.pop_back();
            return p;
        }
        return nullptr;
    }

    void condense(FormulaList& newlist)
    {
//        std::for_each(m_cases.begin(), m_cases.end(), [&newlist](CFormulaTreeBase* c)
//            {
//                CCaseExprList* childlist = dynamic_cast<CCaseExprList*>(c);
//                if (childlist)
//                {
//                    childlist->condense(newlist);
//                    delete childlist;
//                }
//                else
//                {
////                    PRTL_ASSERT(dynamic_cast<CCaseExpression*>(c));
//                    newlist.push_back(c);
//                }
//            });
//
//        m_cases.clear();
    }
};




class CSwitchExpression : public CSwitchBase<CExpression, CCaseExpression, CCaseExprList>
{
public:
    CSwitchExpression(int lineNo, CFormulaTreeBase* switchExpr, CFormulaTreeBase* cases, CFormulaTreeBase* def)
        : CSwitchBase(lineNo, "SWITCH-EXPR", switchExpr, cases, def)
    { }

    ~CSwitchExpression() override {}

//    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

    //DataTypeEnum::DataTypes getReturnType() const override
    //{
    //    return DataTypeEnum::dtUnknown;
    //}

    bool areKnownReturnTypesForCasesCompatible() const
    {
        return true;
    }

};

class CEnumElementAccessor;
class CEnumValue;

// Abstract syntax tree node reprenting the thing after 
// the dot in an extended formula reference
class CEnumElementAccessorRHS : public CDimensionUser
{
private:
    const CEnumElementAccessor* m_Parent;				// The expression X.a, where we ar 'a'
    mutable const CEnumValue* m_Value;

public:
    CEnumElementAccessorRHS(int lineNo, const std::string& text, CFormulaTreeBase* arguments = NULL)
        : CDimensionUser(lineNo, text, arguments)
        , m_Parent(0)
        , m_Value(0)
    {}

    ~CEnumElementAccessorRHS() override {}

    //	Standard leaf node accept. Any delegation is left to the visitor itself	
//    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

    //	Get the type of the expression
//    DataTypeEnum::DataTypes getReturnType() const override;

    //	Get the compiletime vlaue of the expression (or NULL) if there is none
//    const CValue* getCompiletimeValue() const override { return m_Value; }

    //	Access methods
        //const CDeclaration*	getDeclaration (bool *bCausedBySyntaxProblem = NULL) const;
    void setParent(const CEnumElementAccessor* parent) {
        if (parent) {
            m_Parent = parent;
            // ........
        }
    }
    const CEnumElementAccessor* getParent() const { return m_Parent; }

    //	Get the variable that we're a memeber of
//    const CEnumType* getEnumType() const;

};


// Abstract syntax tree node representing use of an enum element (e.g. Weekday.Monday)
class CEnumElementAccessor : public CExpression
{
private:
    CFormulaTreeBase* m_LHS;		// LHS of '.'
    CEnumElementAccessorRHS* m_RHS;		// RHS of '.'
    const CEnumType* m_EnumType;		// Enum it's an element of

public:
    CEnumElementAccessor(int lineNo, CFormulaTreeBase* enumNode, CFormulaTreeBase* elementNode)
        :CExpression(lineNo, enumNode->getText() + "." + elementNode->getText()),
        m_LHS(enumNode),
        m_RHS(dynamic_cast<CEnumElementAccessorRHS*>(elementNode))
    {
//        m_EnumType = CEnumManager::getInstance()->lookupType(m_LHS->getText());

        addDelegateChild(m_RHS);                     // Still manage the child, even if it is of the wrong type
        addDelegateChild(m_LHS);

        //             Hook up parent
        if (m_RHS)
            m_RHS->setParent(this);
    }

    ~CEnumElementAccessor() override {}

    //	Standard leaf node accept. Any delegation is left to the visitor itself	
//    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

    //	Access methods
    inline CFormulaTreeBase* getLHS() const { return m_LHS; }
    CEnumElementAccessorRHS* getRHS() const { return m_RHS; }
//    const CEnumType* getEnumType() const { return m_EnumType; }

    //	Get the data type of the expression
//    DataTypeEnum::DataTypes getReturnType() const override;

    //	Cannot be assigned into
//    bool isLVal(const CVariableHandle* /*thisVar*/) const override { return false; }

    //	Compiletime evaluation
//    const CValue* getCompiletimeValue() const override;
};

class CMappedIdentifier : public CIdentifier {
    const std::string m_mapName;
    CFormulaTreeBase* m_var;
public:
    CMappedIdentifier(int lineNo, CFormulaTreeBase* var, const std::string& mapName, CFormulaTreeBase* arguments = nullptr) : CIdentifier(lineNo, var->getText(), arguments), m_mapName(mapName), m_var(var)
    {
        addDelegateChild(m_var);
    }
    CFormulaTreeBase* getVar() { return m_var; }
    const CFormulaTreeBase* getVar() const { return m_var; }
    const std::string& getMapName() const {
        auto txt = this->getArgument(0)->getText();
        return m_mapName; 
    }
    static BodyCount getBodyCount() { return CIdentifier::bdOne; }             // cppcheck-suppress duplInheritedMember
};

class CExtendedMember : public CIdentifier {
    CFormulaTreeBase* m_var;
public:
    CExtendedMember(int lineNo,
        CFormulaTreeBase* var1,
        CFormulaTreeBase* var2,
        CFormulaTreeBase* arguments = nullptr) : CIdentifier(lineNo, var1->getText(), arguments), m_var(var2)
    {
        addDelegateChild(m_var);
    }
};

//		$$.SetNode (new CExtendedParamInstance ($4.GetLineNo(), $2.GetText (),$4.GetNode ()));
// CIdentifier(int lineNo, const std::string& text, CFormulaTreeBase* arguments = NULL)
class CExtendedParamInstance : public CIdentifier {
public:
    CExtendedParamInstance(int lineNo,
        const std::string& text, CFormulaTreeBase* arguments = NULL) : CIdentifier(lineNo, text, arguments)
    {
        int iii = 0;
    }

    virtual ~CExtendedParamInstance()
    {
        int iii = 0;
    }

};



class CAssignment : public CStatement
{
private:

    CFormulaTreeBase* m_LHS;               // Assignee
    CFormulaTreeBase* m_RHS;               // New value

public:
    CAssignment(int lineNo, CFormulaTreeBase* lVal, CFormulaTreeBase* rVal, const std::string& text, bool rValIsChild/*=true*/)
        : CStatement(lineNo, text), m_LHS(lVal), m_RHS(rVal) {
        addDelegateChild(m_LHS);
        if (rValIsChild)
            addDelegateChild(m_RHS);
    }
    ~CAssignment() override {}

    //             Standard leaf node accept. Any delegation is left to the visitor itself   
 //   void accept(IInternalVariableVisitor& visitor) override;

    //             Access methods
    CFormulaTreeBase* getLHS() const { return m_LHS; }
    CFormulaTreeBase* getRHS() const { return m_RHS; }

//    const CFunctionDefinition* getRhsFunctor() const;

    // other methods
//    bool assignFromReturnArrayUDF() const;
};


// Abstract syntax tree node representing a for, while or do loop 
// (as specialized in a derived class)
class CLoop : public CStatement
{
private:

    CFormulaTreeBase* m_Body;			// Statement(s) done on each iteration if loop

protected:

    //	Protected to ensure abstractness
    CLoop(int lineNo, CFormulaTreeBase* body)
        : CStatement(lineNo, "LOOP"),
        m_Body(body)
    {
        //	Hand over responsibility for deletion etc. to base class
        addDelegateChild(m_Body);
    }


public:
    ~CLoop() override {}

    //	Access the body
    CFormulaTreeBase* getBody() const { return m_Body; }

    //	For derived loop types to get their other bits and pieces visited, but not their bodies
 //   virtual void delegateSkippingBody(IInternalVariableVisitor& visitor) = 0;
};


// Abstract syntax tree node representing a for loop in an extended formula
class CForLoop : public CLoop
{
private:

    CFormulaTreeBase* m_LoopVariable;		// Expression for the loop variable
    CFormulaTreeBase* m_FirstValue;			// Expression for the start value
    CFormulaTreeBase* m_LastValue;			// Expression for the end value
    CFormulaTreeBase* m_Step;				// Expression for the step

//    EFArrayAccess efAA;

public:

    CForLoop(int lineNo,
        CFormulaTreeBase* loopVariable,
        CFormulaTreeBase* firstValue,
        CFormulaTreeBase* lastValue,
        CFormulaTreeBase* step,
        CFormulaTreeBase* body)
        :CLoop(lineNo, body),				// Base class deals with body
        m_LoopVariable(loopVariable),
        m_FirstValue(firstValue),
        m_LastValue(lastValue),
        m_Step(step)
    {
        //	Hand over responsibility for deletion etc. to base class
        addDelegateChild(m_LoopVariable);
        addDelegateChild(m_FirstValue);
        addDelegateChild(m_LastValue);
        addDelegateChild(m_Step);
    }


    ~CForLoop() override {}

    //	Access methods
    CFormulaTreeBase* getLoopVariable() const { return m_LoopVariable; }
    CFormulaTreeBase* getFirstValue() const { return m_FirstValue; }
    CFormulaTreeBase* getLastValue() const { return m_LastValue; }
    CFormulaTreeBase* getStep() const { return m_Step; }

    //	Standard leaf node accept. Any delegation is left to the visitor itself	
//    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

    //	Delegate to all child nodes except the body (which is handled by the base class)
//    void delegateSkippingBody(IInternalVariableVisitor& visitor) override;

    //	Can the value of the step be determined at compiletime
//    bool hasCompiletimeStepValue() const;

//    Parentage isBadParent() const override { return peFirstChildBad; }

    //	What is the value of the step?
//    double getStepCompiletimeValue() const;

    //	Class that deals with for-loop optimisation
//    EFArrayAccess* GetEfAA() { return &efAA; }
};




// Abstract syntax tree node representing a for loop in an extended formula
class CForEachLoop : public CLoop
{
private:

    CFormulaTreeBase* m_LoopVariable;		// Expression for the loop variable
    //may need first and last value in future:
    //CFormulaTreeBase* m_FirstValue;			// Expression for the start value
    //CFormulaTreeBase* m_LastValue;			// Expression for the end value

public:

    CForEachLoop(int lineNo,
        CFormulaTreeBase* loopVariable,
        CFormulaTreeBase* body)
        :CLoop(lineNo, body),				// Base class deals with body
        m_LoopVariable(loopVariable)
        //m_FirstValue	(firstValue),
        //m_LastValue	(lastValue)
    {
        //	Hand over responsibility for deletion etc. to base class
        addDelegateChild(m_LoopVariable);
        //addDelegateChild (m_FirstValue);
        //addDelegateChild (m_LastValue);
    }


    ~CForEachLoop() override {}

    //	Access methods
    CFormulaTreeBase* getLoopVariable() const { return m_LoopVariable; }
    //may need first and last value in future:
    //CFormulaTreeBase* getFirstValue   () const {return m_FirstValue;}
    //CFormulaTreeBase* getLastValue    () const {return m_LastValue;}

//	Standard leaf node accept. Any delegation is left to the visitor itself	
//    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

    //	Delegate to all child nodes except the body (which is handled by the base class)
//    void delegateSkippingBody(IInternalVariableVisitor& visitor) override;

//    Parentage isBadParent() const override { return peFirstChildBad; }
};

// Syntax node representing a while loop
class CWhileLoop : public CLoop
{
private:
    bool                                                       m_TestAtEnd;   // Do loop has test at end
    CFormulaTreeBase* m_Test;                                               // Boolean exprsssion for test

public:

    CWhileLoop(int lineNo,
        bool                                                       testAtEnd,
        CFormulaTreeBase* test,
        CFormulaTreeBase* body)
        :
        CLoop(lineNo, body),
        m_TestAtEnd(testAtEnd),
        m_Test(test)
    {
        //             Hand over responsibility for deletion etc. to base class
        addDelegateChild(m_Test);
    }

    ~CWhileLoop() override {
    }

//    Parentage isBadParent() const override { return peFirstChildBad; }

    //             Access methods
    bool                                         getTestAtEnd() const { return m_TestAtEnd; }
    CFormulaTreeBase* getTest() const { return m_Test; }

    //             Standard leaf node accept. Any delegation is left to the visitor itself   
 //   void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

    //             Visit all child nodes except the body (inthis case, just the test)
//void delegateSkippingBody(IInternalVariableVisitor& visitor) override
//{
//         //             Just the test
//         if (m_Test)
//             m_Test->accept(visitor);
//         //if
//}

};



// If/else section from an Extended Formula
class CConditionalStatement : public CStatement
{
private:
    CFormulaTreeBase* m_Test;                                               // Boolean (hopefully) expression to test
    CFormulaTreeBase* m_TrueAction; // What to do if it's true
    CFormulaTreeBase* m_FalseAction;              // What to do if it's not (optional)

public:
    // Constructor for statement with else clause
    CConditionalStatement(int lineNo,
        CFormulaTreeBase* test,
        CFormulaTreeBase* trueAction,
        CFormulaTreeBase* falseAction,
        const std::string& text
    )
        :CStatement(lineNo, text),
        m_Test(test),
        m_TrueAction(trueAction),
        m_FalseAction(falseAction)
    {
        // Hand over responsibility for deletion etc. to base class
        addDelegateChild(m_Test);
        addDelegateChild(m_TrueAction);
        addDelegateChild(m_FalseAction);
    }

    // Constructor for statement without else clause
    CConditionalStatement(int lineNo,
        CFormulaTreeBase* test,
        CFormulaTreeBase* trueAction,
        const std::string& text
    )
        :CStatement(lineNo, text),
        m_Test(test),
        m_TrueAction(trueAction),
        m_FalseAction(0)
    {
        //             Hand over responsibility for deletion etc. to base class
        addDelegateChild(m_Test);
        addDelegateChild(m_TrueAction);
    }

    ~CConditionalStatement() override {}

//             Standard leaf node accept. Any delegation is left to the visitor itself   
//    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

//    Parentage isBadParent() const override { return peFirstChildGood; }

    //             Access methods
    CFormulaTreeBase* getTest() const { return m_Test; }
    CFormulaTreeBase* getTrueAction() const { return m_TrueAction; }
    CFormulaTreeBase* getFalseAction() const { return m_FalseAction; }
};



// Abstract syntax tree node to represent the QUITLOOP statement
class CQuitloop : public CStatement
{
public:
    explicit CQuitloop(int lineNo) : CStatement(lineNo, "Quitloop") {}
    ~CQuitloop() {}

    //             Standard leaf node accept. Any delegation is left to the visitor itself   
    //    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }
};



class CReturn : public CStatement
{
private:
    CFormulaTreeBase* m_returnNode;

public:
    explicit CReturn(int lineNo, CFormulaTreeBase* returnNode) : CStatement(lineNo, "Return"), m_returnNode(returnNode) {
        addDelegateChild(returnNode);
    }
    ~CReturn(void) override {}

    //             Standard leaf node accept. Any delegation is left to the visitor itself   
//    void accept(IInternalVariableVisitor& visitor) override;

    CFormulaTreeBase* returnNode() { return m_returnNode; }

//    DataTypeEnum::DataTypes getReturnNodeType() const;
};


class QuitFormula : public CStatement
{
public:
    explicit QuitFormula(int lineNo) : CStatement(lineNo, "QuitFormula") {}
    ~QuitFormula(void) override {}

    //             Standard leaf node accept. Any delegation is left to the visitor itself   
//void accept(IInternalVariableVisitor& visitor) override;
};


// Syntax node representing a list of constraints
class CConstraintList : public CFormulaTreeBase
{
private:

    ConstraintVector				m_Constraints;			// The constraints as a simple flat list

    CFormulaTreeBase* m_NextConstraint;		// Built up by parser (which constructs them as a linked list), but may be null later

    IdentifierVector				m_VariableConstraints;

//    std::shared_ptr<CErrorLog>		m_Errors;				// List of syntax (and other) errors

    bool							m_hasArrayVariableConstraint;

//    void resolveDimensions(const std::string& formulaText);
//    void consolidateVariableConstraints();

public:

    CConstraintList(int lineNo,
        CFormulaTreeBase* value, // CLiteral
        CFormulaTreeBase* nextConstraint = nullptr) : CFormulaTreeBase(lineNo, "ConstraintList") {
    }

    CConstraintList(int lineNo, std::vector<CLiteral*>& v) : CFormulaTreeBase(lineNo),
        m_NextConstraint(nullptr),
        m_hasArrayVariableConstraint(false)
    {
        for (size_t i = 0; i < v.size(); ++i) {
            addDelegateChild(v[i]);
            m_Constraints.push_back(v[i]);
        }
    }

    explicit CConstraintList(int lineNo) : CFormulaTreeBase(lineNo) {}

    ~CConstraintList() override {}

    void addVariableConstraint(CIdentifier* variableIdentifier)
    {
        m_VariableConstraints.push_back(variableIdentifier);

        // Hand over responsibility for deletion etc. to base class
        addDelegateChild(variableIdentifier);
    }

    //	Access methods
//    const ConstraintVector& getConstraints() const { return m_Constraints; }
//    std::shared_ptr<CErrorLog> getErrors() const { return m_Errors; }

    //	Standard leaf node accept. Any delegation is left to the visitor itself	
//    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

    //  Compress chained constraints into single layer
//    void condenseConstraints(const std::string& formulaText);

    //	Meaningless, really
//    DataTypeEnum::DataTypes getReturnType() const override { return DataTypeEnum::dtUnknown; }

    //	Has no value, compiletime or otherwise
//    const CValue* getCompiletimeValue() const override { return NULL; }

//    bool getHasArrayVariableConstraint() const { return m_hasArrayVariableConstraint; }
};





class CCaseStatement : public CStatement
{
private:
    CFormulaTreeBase* m_caseValue;
    CFormulaTreeBase* m_statement;

public:
    CCaseStatement(int lineNo, CFormulaTreeBase* caseValue, CFormulaTreeBase* statement)
        : CStatement(lineNo, "CASE-STMT"),
        m_caseValue(caseValue),
        m_statement(statement)
    {
//        PRTL_ASSERT(statement);
        addDelegateChild(m_caseValue);
        addDelegateChild(m_statement);
    }

    ~CCaseStatement() override {}

    //void accept(IInternalVariableVisitor& visitor) override
    //{
    //    if (m_caseValue)
    //        m_caseValue->accept(visitor);

    //    if (m_statement)
    //        m_statement->accept(visitor);
    //}

    inline CFormulaTreeBase* getCaseValue() const noexcept { return m_caseValue; }
    inline CFormulaTreeBase* get() const noexcept { return m_statement; }
};


// This is a temporary structure only used by the parsing.
class CCaseStmtList : public CStatement
{
private:
    FormulaList m_cases;

public:
    explicit CCaseStmtList(int lineNo) : CStatement(lineNo, "CASE-STMT-LIST") {}

    ~CCaseStmtList() override {}

//    void accept(IInternalVariableVisitor& /*visitor*/) override {}

    void add(CFormulaTreeBase* expr)
    {
//        PRTL_ASSERT(expr);
        m_cases.push_back(expr);
    }

    CFormulaTreeBase* popDefaultStmt() {
        if (m_cases.empty())
            return nullptr;
        auto p = m_cases.back();
        if (!dynamic_cast<CCaseStatement*>(p)) {
            m_cases.pop_back();
            return p;
        }
        return nullptr;
    }

    void condense(FormulaList& newlist)
    {
        auto sz = m_cases.size();
        std::for_each(m_cases.begin(), m_cases.end(), [&newlist](CFormulaTreeBase* c)
            {
                CCaseStmtList* childlist = dynamic_cast<CCaseStmtList*>(c);
                if (childlist)
                {
                    childlist->condense(newlist);
                    delete childlist;
                }
                else
                {
                    //PRTL_ASSERT(dynamic_cast<CCaseStatement*>(c));
                    newlist.push_back(c);
                }
            });

        m_cases.clear();
    }
};



class CSwitchStatement : public CSwitchBase<CStatement, CCaseStatement, CCaseStmtList>
{
public:
    CSwitchStatement(int lineNo, CFormulaTreeBase* switchExpr, CFormulaTreeBase* cases, CFormulaTreeBase* def)
        : CSwitchBase(lineNo, "SWITCH-STMT", switchExpr, cases, def)
    {
    }

    ~CSwitchStatement() override {}

//    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

};


// Base class for values of various derived types
class CValue
{
private:

    //	Tries to create an integer, but will return a real if no a whole nukber
    static CValue* CreateInteger(const std::string& valueString);

protected:

    //	Output to ostream as a C++ value
    virtual std::ostream& toStream(std::ostream& os) const = 0;

public:

    CValue() {}
    virtual ~CValue() {}

    //	Value factory
    static CValue* CreateValue(const std::string& valueString,
        DataTypeEnum::DataTypes dataType);
    static CValue* CreateValue(const std::any& anyValue, DataTypeEnum::DataTypes dataType);

    //	Get the data type as an enum
    virtual DataTypeEnum::DataTypes getType() const = 0;

    //	Make a copy
    virtual CValue* clone() const = 0;

    //	Compare for type and value	
    virtual bool equals(const CValue& rval) const = 0;

    //	Dump to ostream
    friend std::ostream& operator << (std::ostream& os, const CValue& value) { return value.toStream(os); }

    // Convert the value to a string
    std::string toText() const;

    virtual void outputLiteral(std::ostream& os) const = 0;

    virtual double getDoubleValue() const = 0;

    static bool Test(std::string& errmsg);
};



//	Template to make value classes from any other types
template <typename rType,					// The C++ type
    DataTypeEnum::DataTypes eType>	// The enum for the Prophet type
class CDerivedValue : public CValue
{
public:

    //	Static typedefs for type identification of template arguments
    typedef rType								RawType;			// The C++ type
    typedef CDerivedValue <rType, eType>			SelfType;			// The CValue derived type
    typedef const CDerivedValue <rType, eType>	ConstSelfType;		// The CValue derived const type

    //	Get the enum representing the Prophet type
    static DataTypeEnum::DataTypes GetEnumType() { return eType; }

private:

    rType m_Value;		// The value (of whatever type)

protected:

    //	Output the value to the stream
    std::ostream& toStream(std::ostream& os) const override
    {
        os << std::setprecision(/*REAL_PRECISION*/16) << m_Value;
        return os;
    }

public:

    // cppcheck-suppress noExplicitConstructor
    CDerivedValue(const rType& value) :m_Value(value) {}
    CDerivedValue(const SelfType& rval) :m_Value(rval.m_Value) {}
    ~CDerivedValue() override {}

    //	Access methods
    DataTypeEnum::DataTypes getType() const override { return GetEnumType(); }

    operator const rType& () const { return m_Value; }
    const rType& getValue() const { return m_Value; }

    //	Make a copy
    CValue* clone() const override { return new SelfType(*this); }

    //	Compare value and type	
    bool equals(const CValue& rVal) const override
    {
        //		Check the type (use typeid for an EXACT match on type)
        if (typeid (rVal) == typeid (ConstSelfType))
        {
            //PRTL_ASSERT(typeid (rType) != typeid (double));
            ConstSelfType* rSelf = dynamic_cast <ConstSelfType*> (&rVal);
            return rSelf->m_Value == m_Value;
        }

        return false;
    }

    double getDoubleValue() const override { return m_Value; }

    void outputLiteral(std::ostream& os) const override { os << *this; }
};

// Instantiate various data types
class CRealValue : public CDerivedValue<double, DataTypeEnum::dtReal>
{
public:
    static bool check(double value)
    {
        switch (std::fpclassify(value)) {
        case FP_NORMAL:
        case FP_ZERO:
            return true;
        case FP_INFINITE:
            throw std::exception("Value is infinite.");
        case FP_NAN:
            throw std::exception("Value is not a number.");
        case FP_SUBNORMAL:
            throw std::exception("Value is sub-normal.");
        default:
            throw std::exception("Unknown fpclass in CRealValue");
        }
    }

    static bool check(double value, const std::string& name)
    {
        std::string message;

        switch (std::fpclassify(value)) {
        case FP_NORMAL:
        case FP_ZERO:
            return true;
        case FP_INFINITE:
            message = name + ": Value is infinite.";
            throw std::exception(message.c_str());
        case FP_NAN:
            message = name + ": Value is not a number.";
            throw std::exception(message.c_str());
        case FP_SUBNORMAL:
            message = name + ": Value is sub-normal.";
            throw std::exception(message.c_str());
        default:
            message = name + ": Unknown fpclass in CRealValue";
            throw std::exception(message.c_str());
        }
        return false;
    }
    // cppcheck-suppress noExplicitConstructor
    CRealValue(const double& value) : CDerivedValue<double, DataTypeEnum::dtReal>(value) {
        check(value);
    }
    CRealValue(const double& value, const std::string& name) : CDerivedValue<double, DataTypeEnum::dtReal>(value) {
        check(value, name);
    }
    CRealValue(const CRealValue& rval) : CDerivedValue<double, DataTypeEnum::dtReal>(rval) {}
    ~CRealValue() override {}
    bool equals(const CValue& rval) const override;
    CValue* clone() const override { return new CRealValue(*this); }

    void outputLiteral(std::ostream& os) const override;

};

typedef CDerivedValue <bool, DataTypeEnum::dtBool>	CBoolValue;
typedef CDerivedValue <std::string, DataTypeEnum::dtString>	CTextValue;
typedef CDerivedValue <char, DataTypeEnum::dtUnknown>	CUntypedValue;	// char is a dummy
typedef CDerivedValue <const CVariableHandle*, DataTypeEnum::dtVoid>	CVoidValue;	// CVariableHandle* points to a var associated with the value

class CRealOrIntegerValue : public CDerivedValue<double, DataTypeEnum::dtRealOrInteger>
{
public:
    // cppcheck-suppress noExplicitConstructor
    CRealOrIntegerValue(const double& value) : CDerivedValue<double, DataTypeEnum::dtRealOrInteger>(value) {}
    // cppcheck-suppress noExplicitConstructor
    CRealOrIntegerValue(const CRealValue& rval) : CDerivedValue<double, DataTypeEnum::dtRealOrInteger>(rval) {}
    ~CRealOrIntegerValue() override {}
    bool equals(const CValue& rval) const override;
    CValue* clone() const override { return new CRealOrIntegerValue(*this); }
};


template<>
inline
double CTextValue::getDoubleValue() const { return std::numeric_limits<double>::quiet_NaN(); }
template<>
inline
double CUntypedValue::getDoubleValue() const { return std::numeric_limits<double>::quiet_NaN(); }
template<>
inline
double CVoidValue::getDoubleValue() const { return std::numeric_limits<double>::quiet_NaN(); }

template<>
inline
void CTextValue::outputLiteral(std::ostream& os) const
{
   // os << strutils::addQuotes(toText());
}

template<>
inline
std::ostream& CUntypedValue::toStream(std::ostream& os) const
{
    os << "error_NaN()";
    return os;
}

template<>
inline
void CUntypedValue::outputLiteral(std::ostream& os) const
{
    os << "error_NaN()";
}

template<>
inline
std::ostream& CVoidValue::toStream(std::ostream& os) const
{
    os << "void";
    return os;
}

template<>
inline
void CVoidValue::outputLiteral(std::ostream& os) const
{
    os << "void";
}


// Derive integer from real
// An integer 'is a kind of' real, with a whole value
// This allows integers to be used in flaoting point arithmetic
class CIntegerValue : public CRealValue
{
public:

    //	Static stuff for type identification
    typedef int			  RawType;
    typedef CIntegerValue SelfType;

    //	Get at the type enum
    static DataTypeEnum::DataTypes GetEnumType() { return DataTypeEnum::dtInteger; }	// cppcheck-suppress duplInheritedMember

protected:

    //	Output to ostream
    std::ostream& toStream(std::ostream& os) const override { os << getValue(); return os; }

public:

    // cppcheck-suppress noExplicitConstructor
    CIntegerValue(int value) :CRealValue(value) {}
    ~CIntegerValue() override {}

    //  Access methods
    DataTypeEnum::DataTypes getType() const override { return DataTypeEnum::dtInteger; }

    operator int() const { return (int)CRealValue::getValue(); }
    int getValue() const { return (int)CRealValue::getValue(); }	// cppcheck-suppress duplInheritedMember

    //	Create a copy
    CValue* clone() const override { return new CIntegerValue(*this); }

};//CIntegerValue


class CEnumValue : public CValue
{
    //template <typename rType,					// The C++ type
    //		  DataTypeEnum::DataTypes eType>	// The enum for the Prophet type
public:

    //	Static typedefs for type identification of template arguments
    typedef int					RawType;			// The C++ type
    typedef CEnumValue			SelfType;			// The CValue derived type
    typedef const CEnumValue	ConstSelfType;		// The CValue derived const type

    //	Get the enum representing the Prophet type
    static DataTypeEnum::DataTypes GetEnumType() {
        return DataTypeEnum::dtEnum;
    }

private:

    RawType m_Value;
    const CEnumType* m_EnumType;


public:
    CEnumValue(const RawType& value, const CEnumType* et)
        :m_Value(value), m_EnumType(et) {}
    CEnumValue(const CEnumValue& rval) :m_Value(rval.m_Value), m_EnumType(rval.m_EnumType) {}
    ~CEnumValue() override {}
};

/*

class CEnumValue : public CValue
{
    //template <typename rType,					// The C++ type
    //		  DataTypeEnum::DataTypes eType>	// The enum for the Prophet type
public:

    //	Static typedefs for type identification of template arguments
    typedef int					RawType;			// The C++ type
    typedef CEnumValue			SelfType;			// The CValue derived type
    typedef const CEnumValue	ConstSelfType;		// The CValue derived const type

    //	Get the enum representing the Prophet type
    static DataTypeEnum::DataTypes GetEnumType() {
        return DataTypeEnum::dtEnum;
    }

private:

    RawType m_Value;
    const CEnumType* m_EnumType;

protected:

    //	Output the value to the stream
    std::ostream& toStream(std::ostream& os) const override
    {
        os << m_Value;
        return os;
    }

public:

    CEnumValue(const RawType& value, const CEnumType* et)
        :m_Value(value), m_EnumType(et) {}
    CEnumValue(const CEnumValue& rval) :m_Value(rval.m_Value), m_EnumType(rval.m_EnumType) {}
    ~CEnumValue() override {}

    //	Access methods
    DataTypeEnum::DataTypes getType() const override {
        if (m_EnumType)
        {
            PRTL_ASSERT(m_EnumType->getIndex() >= DataTypeEnum::dtEnum);
            return (DataTypeEnum::DataTypes)m_EnumType->getIndex();
        }
        return GetEnumType();
    }

    const CEnumType* getEnumTypePtr() const {
        return m_EnumType;
    }

    const std::string& getEnumTypeName() const {
        return m_EnumType->getName();
    }

    const std::string& getEnumElementName() const {
        if (m_EnumType)
        {
            const auto& elements = m_EnumType->getElementVector();
            auto it = std::find_if(elements.begin(), elements.end(), [&](const auto& e)->bool { return e.m_Value == m_Value; });
            if (it != elements.end())
                return it->m_UpperCaseName;
        }
        //PRTL_AFFIRM(false, "Incorrect enum element");
    }

    operator int() const { return m_Value; }
    int getValue() const { return m_Value; }
    std::string getTextName() const
    {
        if (m_EnumType)
            return m_EnumType->getElementName(m_Value);
        else
            return std::string();
    }

    //	Make a copy
    CValue* clone() const override { return new CEnumValue(*this); }

    //	Compare valuie and type	
    bool equals(const CValue& rVal) const override
    {
        //		Check the type (use typeid for an EXACT match on type)
        if (typeid (rVal) == typeid (ConstSelfType))
        {
            const CEnumValue* rSelf = dynamic_cast <const CEnumValue*> (&rVal);
            return rSelf->m_Value == m_Value;
        }

        return false;
    }

    double getDoubleValue() const override { return m_Value; }

    void outputLiteral(std::ostream& os) const override { os << *this; }
};

*/


class CTypeValue : public CValue
{
    //template <typename rType,					// The C++ type
    //		  DataTypeEnum::DataTypes eType>	// The enum for the Prophet type
public:

    //	Static typedefs for type identification of template arguments
    typedef DataTypeEnum::DataTypes	RawType;			// The C++ type
    typedef CEnumValue			SelfType;			// The CValue derived type
    typedef const CEnumValue	ConstSelfType;		// The CValue derived const type

    //	Get the enum representing the Prophet type
    static DataTypeEnum::DataTypes GetEnumType() {
        return DataTypeEnum::dtEnum;
    }

private:

    RawType m_Value;
    const CEnumType* m_EnumType;
    std::string m_typeName;
protected:

    //	Output the value to the stream
    std::ostream& toStream(std::ostream& os) const override
    {
        os << m_Value;
        return os;
    }

public:

    // cppcheck-suppress noExplicitConstructor
    CTypeValue(const std::string& name) {}

    // cppcheck-suppress noExplicitConstructor
    CTypeValue(const RawType& value, const CEnumType* et) :m_Value(value), m_EnumType(et) {}
    // cppcheck-suppress noExplicitConstructor
    CTypeValue(const RawType& value) {}
    CTypeValue(const CTypeValue& rval) :m_Value(rval.m_Value), m_EnumType(rval.m_EnumType), m_typeName(rval.m_typeName) {}
    ~CTypeValue() override {}

    //	Access methods
    DataTypeEnum::DataTypes getType() const override {
        return m_Value;
    }

    //const CEnumType* getEnumTypePtr() const {
    //    return m_EnumType;
    //}

    //const std::string& getEnumTypeName() const {
    //    return std::string; // m_EnumType->getName();
    //}

    const std::string& getTypeName() const {
        return m_typeName;
    }

    //const CEnumType::EnumElementVector& getEnumElementVector() const {
    //    return m_EnumType->getElementVector();
    //}

    operator int() const { return m_Value; }
    int getValue() const { return m_Value; }
    //std::string getTextName() const
    //{
    //	if (m_EnumType)
    //		return m_EnumType->getElementName(m_Value);
    //	else
    //		return std::string();
    //}

//	Make a copy
    CValue* clone() const override { return new CTypeValue(*this); }

    //	Compare valuie and type	
    bool equals(const CValue& rVal) const override
    {
        //		Check the type (use typeid for an EXACT match on type)
        if (typeid (rVal) == typeid (ConstSelfType))
        {
            const CTypeValue* rSelf = dynamic_cast <const CTypeValue*> (&rVal);
            return rSelf->m_Value == m_Value;
        }

        return false;
    }

    double getDoubleValue() const override { return m_Value; }

    void outputLiteral(std::ostream& os) const override { os << *this; }
};



// syntax tree node representimg an identifier of a type other than an enumerated type, currently as a parameter to a function. 
class CTypeIdentifier : public CIdentifier
{
    CTypeValue m_TypeValue;

public:

    CTypeIdentifier(int lineNo, const std::string& text) : CIdentifier(lineNo, text), m_TypeValue(text) {
    }
    ~CTypeIdentifier() override {}

    ////	Get the data type of the identifier
    //DataTypeEnum::DataTypes getReturnType() const override { return DataTypeEnum::dtInteger; }

    ////	Return the compiletime value, if any, otherwise NULL
    //const CValue* getCompiletimeValue() const override {
    //    return &m_TypeValue;
    //}
};


class COptionIdentifier : public CStatement
{
public:
    COptionIdentifier(int lineNo, const std::string& text)
        : CStatement(lineNo, text)
    {
    }

    ~COptionIdentifier(void) override
    {

    }

    //Standard leaf node accept. Any delegation is called explictly the visitor itself	
//    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }
};

struct CEnumElement {
    std::string m_Name;
    std::string m_Description;
    std::string m_UpperCaseName;
    int m_Value;
};

class CEnumType
{
    static bool predicate(const CEnumElement& e1, const CEnumElement& e2)
    {
        return e1.m_Value < e2.m_Value;
    }

public:
    typedef std::vector<CEnumElement> EnumElementVector;

    CEnumType() : m_Index(DataTypeEnum::dtEnum) {}
    virtual ~CEnumType() {}

    std::string m_Name;
    std::string m_Description;
    //EnumElementMap m_Map;
    EnumElementVector m_Vector;
    size_t m_Index;

    void setName(const std::string& name) { m_Name = name; }
    const std::string& getName() const { return m_Name; }
    void setDescription(const std::string& description) { m_Description = description; }
    const std::string& getDescription() const { return m_Description; }

    void setIndex(size_t i) {
//        PRTL_ASSERT(i >= DataTypeEnum::dtEnum);
        m_Index = i;
    }
    size_t getIndex() const { return m_Index; }

//    void setElements(const std::list< std::shared_ptr<definition::EnumElement> >& elements);

    const EnumElementVector& getElementVector() const {
        return m_Vector;
    }

    int getSize() const { return static_cast<int>(m_Vector.size()); }

    int getValue(const std::string& elemName) const {
        //EnumElementMap::const_iterator it = m_Map.find(elemName);
        //if(it == m_Map.end())
        //	return -1;	// element is not in the map - throw?
        //else
        //	return m_Vector[it->second].m_Value;
        for (int i = 0; i < (int)m_Vector.size(); ++i)
        {
            if (m_Vector[i].m_UpperCaseName == elemName)
            {
                return m_Vector[i].m_Value;
            }
        }
        return -1;
    }

    std::string getElementName(int i) const {
        if (i < (int)m_Vector.size())
        {
//            PRTL_ASSERT(i == m_Vector[i].m_Value);
            return m_Vector[i].m_UpperCaseName;
        }
        return "";
    }

    std::string getElementNameFromValue(int value) const
    {
        auto pos = std::find_if(m_Vector.begin(), m_Vector.end(), [value](const auto& enumEle) { return (enumEle.m_Value == value); });
        if (pos != m_Vector.end())
            return pos->m_UpperCaseName;
        else
            return "";
    }

    //std::string getElementsChecksum() const
    //{
    //    // Copy into ordered map
    //    std::map<int, std::shared_ptr<definition::EnumElement>> elements;
    //    for (const auto& elem : m_Vector)
    //    {
    //        auto element = std::make_shared<definition::EnumElement>(elem.m_Value, elem.m_Name, elem.m_Description);
    //        elements.emplace(elem.m_Value, element);
    //    }
    //    return definition::Enum::calcElementsChecksum(elements);
    //}
};


class CExtendedMemberRHS : public CDimensionUser
{
private:

    const CExtendedMember* m_Parent;				// The expression X.a, where we ar 'a'

    mutable const CDeclaration* m_Declaration;			// Declaration of us in extended formula

    //	For-Loop optimisation helper
//    std::unique_ptr<EFOptHelper> efOptHelper;

public:

    CExtendedMemberRHS(int lineNo, const std::string& text, CFormulaTreeBase* arguments = nullptr);

    ~CExtendedMemberRHS() override;

    //	Standard leaf node accept. Any delegation is left to the visitor itself	
  //  void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

    //	Get the type of the expression
//    DataTypeEnum::DataTypes getReturnType() const override;

    //	Get the compiletime vlaue of the expression (or NULL) if there is none
//    const CValue* getCompiletimeValue() const override;

    //	Access methods
    const CDeclaration* getDeclaration(bool* bCausedBySyntaxProblem = nullptr) const;
    void setParent(const CExtendedMember* parent) noexcept { m_Parent = parent; }
    const CExtendedMember* getParent() const noexcept { return m_Parent; }

    //	Get the variable that we're a memeber of
//    const CExtendedFormula* getFormula() const;
//    const CModuleInput* getModuleInputFormula() const;
    const CVariableHandle* getVariableHandle() const;
    void setDeclForModuleExtInput() const;

//    EFOptHelper& getOptHelper();
};




namespace plugindef
{
    class PlugInDefinition;
    class Property;
    class Function;
    class Parameter;
    class ReturnParameter;
    class Constraint;
    class NumberConstraint;
    class StringConstraint;

    typedef std::shared_ptr<PlugInDefinition>	PlugInDefinitionPtr;
    typedef std::shared_ptr<Property>			PropertyPtr;
    typedef std::shared_ptr<Function>			FunctionPtr;
    typedef std::shared_ptr<Parameter>			ParameterPtr;
    typedef std::shared_ptr<ReturnParameter>	ReturnParameterPtr;
    typedef std::shared_ptr<Constraint>			ConstraintPtr;
    typedef std::shared_ptr<NumberConstraint>	NumberConstraintPtr;
    typedef std::shared_ptr<StringConstraint>	StringConstraintPtr;

    enum PropertyType
    {
        ptBoolean,
        ptPath,
        ptString,
        ptInteger,
        ptNumber,
        ptStringList,
        ptEnumeration
    };

    enum DataType
    {
        dtString,
        dtInteger,
        dtDouble,
        dtAny,
        dtBoolean
    };

    enum Direction
    {
        dirIn,
        dirOut,
        dirInOut
    };

    enum Architecture
    {
        ar32bit,
        ar64bit,
        ar32or64bit
    };

    enum ThreadSafetyLevel
    {
        tslMultiThreaded,
        tslSingleThreadedFunctions,
        tslSingleThreadedProducts
    };

    enum ProphetProducts
    {
        ppProphet = 1,
        ppDCS = 2,
        ppProphetAndDCS = 3
    };

    enum FunctionScope
    {
        fsStandardFormula = 1,
        fsExtendedFormula = 2,
        fsTDepExtendedFormula = 4
    };

};


namespace plugindef
{
    class PlugInDefinition
    {
    public:

        // Default constructor
        PlugInDefinition() 
            //: m_haspID(0), m_helpContextID(0), m_cpuArchitecture(ar32bit), m_threadingLevel(tslSingleThreadedProducts),
            //m_maxStringSize(PATH_MAX), m_validIn(ppProphet), m_addPlugInToPath(false), m_internalVersionID(0)
        {
        }

        PlugInDefinition(const std::string& xmlFilePath,
            const std::string& name,
            const std::string& displayName,
            const std::string& dllName,
            const std::string& qualifier,
            const std::string& description,
            int haspID,
            const std::string& versionID,
            int helpContextID,
            const std::string& helpFile,
            const std::string& documentation,
            Architecture cpuArchitecture,
            ThreadSafetyLevel threadingLevel,
            int maxStringSize,
            ProphetProducts validIn,
            bool addPlugInToPath,
            const std::vector<FunctionPtr>& functions,			// Owners pointers
            const std::vector<PropertyPtr>& properties
        ) 
            :
            m_xmlFilePath(xmlFilePath), m_name(name), m_displayName(displayName), m_dllName(dllName), m_qualifier(qualifier), m_description(description),
            m_haspID(haspID), m_versionID(versionID), m_helpContextID(helpContextID), m_helpFile(helpFile), m_documentation(documentation),
            m_cpuArchitecture(cpuArchitecture), m_threadingLevel(threadingLevel), m_maxStringSize(maxStringSize),
            m_validIn(validIn), m_addPlugInToPath(addPlugInToPath), m_internalVersionID(0), m_functions(functions), m_properties(properties)

        {
        }

        virtual ~PlugInDefinition() {}

        void Reset();

        void AddFunction(FunctionPtr& func)
        {
            m_functions.push_back(func);
        }

        void AddProperty(PropertyPtr& prop)
        {
            m_properties.push_back(prop);
        }

        void setName(const std::string& name)
        {
            m_name = name;
        }

        void setDisplayName(const std::string& displayName)
        {
            m_displayName = displayName;
        }

        void setDllName(const std::string& dllName)
        {
            m_dllName = dllName;
        }

        void setQualifier(const std::string& qualifier)
        {
            m_qualifier = qualifier;
        }

        void setDescription(const std::string& description)
        {
            m_description = description;
        }

        void setHaspID(int haspID)
        {
            m_haspID = haspID;
        }

        void setVersionID(const std::string& versionID)
        {
            m_versionID = versionID;
        }

        void setHelpContextID(int helpContextID)
        {
            m_helpContextID = helpContextID;
        }

        void setHelpFile(const std::string& helpFile)
        {
            m_helpFile = helpFile;
        }

        void setDocumentation(const std::string& documentation)
        {
            m_documentation = documentation;
        }

        void setCPUArchitecture(Architecture cpuArchitecture)
        {
            m_cpuArchitecture = cpuArchitecture;
        }

        void setThreadingLevel(ThreadSafetyLevel threadingLevel)
        {
            m_threadingLevel = threadingLevel;
        }

        void setMaxStringSize(int maxStringSize)
        {
            m_maxStringSize = maxStringSize;
        }

        void setValidIn(ProphetProducts validIn)
        {
            m_validIn = validIn;
        }

        void setAddPlugInToPath(bool addPlugInToPath)
        {
            m_addPlugInToPath = addPlugInToPath;
        }

        void setXmlFilePath(const std::string& xmlFilePath)
        {
            m_xmlFilePath = xmlFilePath;
        }

        void setInternalVersionID(int id)
        {
            m_internalVersionID = id;
        }

        // Selectors

        std::string getFullXmlFilePath(bool createDir) const;

        const std::string& getXmlFilePath() const
        {
            return m_xmlFilePath;
        }

        const std::string& getName() const
        {
            return m_name;
        }

        const std::string& getDisplayName() const
        {
            return m_displayName;
        }

        const std::string& getDllName() const
        {
            return m_dllName;
        }

        const std::string& getQualifier() const
        {
            return m_qualifier;
        }

        const std::string& getDescription() const
        {
            return m_description;
        }

        int getHaspID() const
        {
            return m_haspID;
        }

        const std::string& getVersionID() const
        {
            return m_versionID;
        }

        int getHelpContextID() const
        {
            return m_helpContextID;
        }

        const std::string& getHelpFile() const
        {
            return m_helpFile;
        }

        const std::string& getDocumentation() const
        {
            return m_documentation;
        }

        Architecture getCPUArchitecture() const
        {
            return m_cpuArchitecture;
        }

        ThreadSafetyLevel getThreadingLevel() const
        {
            return m_threadingLevel;
        }

        int getMaxStringSize() const
        {
            return m_maxStringSize;
        }

        ProphetProducts getValidIn() const
        {
            return m_validIn;
        }

        bool getAddPlugInToPath() const
        {
            return m_addPlugInToPath;
        }

        int getInternalVersionID() const
        {
            return m_internalVersionID;
        }

        // Note - although the vector returned cannot have items added or removed,
        // the items within it can be altered.
        const std::vector<FunctionPtr>& getFunctions() const
        {
            return m_functions;
        }

        // Note - although the vector returned cannot have items added or removed,
        // the items within it can be altered.
        const std::vector<PropertyPtr>& getProperties() const
        {
            return m_properties;
        }



    private:
        std::string							m_xmlFilePath;
        std::string							m_name;
        std::string							m_displayName;
        std::string							m_dllName;
        std::string							m_qualifier;
        std::string							m_description;
        int									m_haspID;
        std::string							m_versionID;
        int									m_helpContextID;
        std::string							m_helpFile;
        std::string							m_documentation;
        Architecture						m_cpuArchitecture;
        ThreadSafetyLevel					m_threadingLevel;
        int									m_maxStringSize;
        ProphetProducts						m_validIn;
        bool								m_addPlugInToPath;
        int									m_internalVersionID;

        std::vector<FunctionPtr>			m_functions;			// Owners pointers
        std::vector<PropertyPtr>			m_properties;			// Owners pointers
    };

}


class CPlugInMemberRHS : public CIdentifier {

    const plugindef::PlugInDefinition& m_PlugInDef;
    const CPlugInFunctor* m_Func;

public:

    CPlugInMemberRHS(int lineNo, const std::string& text, const plugindef::PlugInDefinition& plugin, CFormulaTreeBase* arguments, const CPlugInManager* pluginManager)
        : CIdentifier(lineNo, text, arguments), m_PlugInDef(plugin)
    {
        //m_Func = pluginManager->lookupFunctor(plugin.getQualifier(), text);
        //CreatePluginFunction(m_Func, this);
    }

    ~CPlugInMemberRHS() override {}

    const plugindef::PlugInDefinition& getPlugInDef() const { return m_PlugInDef; }
    const CPlugInFunctor* getPlugInFunctor() const { return m_Func; }

//    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }
//    const CValue* getCompiletimeValue() const override { return NULL; }
//    DataTypeEnum::DataTypes getReturnType() const override;
};


class CPlugInMember : public CExpression {
    CIdentifier* m_PlugInId;
    CPlugInMemberRHS* m_Member;
public:
//    CPlugInMember(int lineNo, CIdentifier* pluginId, CPlugInMemberRHS* member) {}

    CPlugInMember(int lineNo, CIdentifier* pluginId, CPlugInMemberRHS* member)
        : CExpression(lineNo, pluginId->getText() + "." + member->getText()), m_PlugInId(pluginId), m_Member(member)
    {
        addDelegateChild(member);
        addDelegateChild(pluginId);
    }

    ~CPlugInMember() override {}

    CPlugInMemberRHS* getRHS() { return m_Member; }
    CIdentifier* getIdentifier() { return m_PlugInId; }

//    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }
//    const CValue* getCompiletimeValue() const override { return NULL; }
//    DataTypeEnum::DataTypes getReturnType() const override;
};


class CModuleOutputRHS : public CDimensionUser
{
private:

    const CModuleOutput* m_Parent;				// The expression X.a, where we ar 'a'

    mutable const CDeclaration* m_Declaration;			// Declaration of us in extended formula

    //	For-Loop optimisation helper
    //EFOptHelper efOptHelper;

public:

    CModuleOutputRHS
    (
        int lineNo,
        const std::string& text,
        CFormulaTreeBase* arguments
    )
        :CDimensionUser(lineNo, text, arguments), m_Parent(nullptr), m_Declaration(nullptr)
    {
    }

    ~CModuleOutputRHS() override
    {
    }

    //	Standard leaf node accept. Any delegation is left to the visitor itself	
//    void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

    //	Get the type of the expression
//    DataTypeEnum::DataTypes getReturnType() const override;

    //	Get the compiletime vlaue of the expression (or NULL) if there is none
//    const CValue* getCompiletimeValue() const override;

    //	Access methods
    //	const CDeclaration*	getDeclaration (bool *bCausedBySyntaxProblem = NULL) const;

    void setParent(const CModuleOutput* parent) { m_Parent = parent; }
    const CModuleOutput* getParent() const { return m_Parent; }

    //	Get the variable that we're a memeber of
    //	const CModuleOutput* getFormula () const;

    //	EFOptHelper &getOptHelper() { return efOptHelper; }
};




class CModuleOutput : public CDimensionUser
{
private:

    CModuleOutputRHS* m_OutputVar;		// RHS of ':'
    CFormulaTreeBase* m_ModuleLink;
    bool m_canBeOptimisedToConst;
    bool m_isTDep;
    mutable DataTypeEnum::DataTypes m_type;
    mutable std::shared_ptr<const CValue> m_value;	// Compile time value

public:

    CModuleOutput
    (
        int lineNo,
        CFormulaTreeBase* moduleLink,
        CFormulaTreeBase* outputVar,
        const ModuleOutputReferenceBag* outputList,
        CFormulaTreeBase* arguments
    )
        :CDimensionUser(lineNo, arguments ? moduleLink->getText() + "(" + arguments->getText() + ")" + ":" + outputVar->getText() : moduleLink->getText() + ":" + outputVar->getText(), arguments),
        m_OutputVar(dynamic_cast <CModuleOutputRHS*> (outputVar)),
        m_ModuleLink(moduleLink),
        m_canBeOptimisedToConst(true),
        m_isTDep(false),
        m_type(DataTypeEnum::dtUnknown)
    {
        //	Hand over responsibility for deletion etc. to base class
        addDelegateChild(m_OutputVar);		// Still manage the child, even if it is of the wrong type
        addDelegateChild(m_ModuleLink);

        //	Hook up parent
        if (m_OutputVar)
            m_OutputVar->setParent(this);

        CIdentifier* LHS = dynamic_cast <CIdentifier*> (m_ModuleLink);

        //	Let the LHS know what it really is
        //if (LHS)
        //    LHS->setLHSOfModuleOutput();

        if (arguments)
        {
            const CEnumElementAccessor* enumElem = dynamic_cast<CEnumElementAccessor*>(arguments);
            if (enumElem)
            {
                const auto rhs = enumElem->getRHS();
                if (rhs)
                {
                    //auto val = rhs->getCompiletimeValue();
                    //auto enumVal = dynamic_cast<const CEnumValue*>(val);
                    //if (enumVal)
                    //{
                    //    PRTL_ASSERT(enumVal->getEnumTypeName() == STAT_LIST_ENUM);
                    //    if (enumVal->getValue() == slSum)
                    //    {
                    //        PRTL_ASSERT(enumVal->getEnumElementName() == "SUM");
                    //        m_canBeOptimisedToConst = false;
                    //    }
                    //}
                }
            }
        }

        if (outputList)
            UpdateTypeInfo(*outputList);
    }

    ~CModuleOutput() override
    {
    }

    void setValue(const CValue* v) const
    {
        m_value.reset(v);
    }

    bool canBeOptimisedToConst() const noexcept {
        return m_canBeOptimisedToConst;
    }

    //	Standard leaf node accept. Any delegation is left to the visitor itself	
 //   void accept(IInternalVariableVisitor& visitor) override { visitor.visit(*this); }

 //   void UpdateTypeInfo(const ModuleOutputReferenceBag& outputList);
    void UpdateTypeInfo(const ModuleOutputReferenceBag& outputList)
    {
        //{	// Store type, compiletime value and t-dependency information
        //    const ModuleOutputReference* output = FindModuleOutput(outputList, m_ModuleLink->getText(), m_OutputVar->getText());

        //    if (output != nullptr)
        //    {
        //        m_isTDep = output->tDependent();
        //        m_type = output->dataType();

        //        // Variable won't be a constant if it references a non-constant statistic for a module output.
        //        if (output->constant() && canBeOptimisedToConst())
        //        {
        //            m_value = output->value();
        //        }
        //    }
        //}
    }

    //	Access methods
    CModuleOutputRHS* getOutputVar() const { return m_OutputVar; }
    CFormulaTreeBase* getModuleLink() const { return m_ModuleLink; }

    //	Get the data type of the expression
//    DataTypeEnum::DataTypes getReturnType() const override;

    //	Cannot be assigned into
//    bool isLVal(const CVariableHandle* /*thisVar*/) const override { return false; }

    //	Compiletime evaluation
//    const CValue* getCompiletimeValue() const override;

//    bool isTDependent() const;
};
