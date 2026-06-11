#include "pch.h"
#include <chrono>
#include "AnalyserClasses.h"


void CCodeBlock::addDeclarationStatementsFromParseTree(CFormulaTreeBase* modifierNode, CFormulaTreeBase* identifierTree, CFormulaTreeBase* typeModifierNode)
{
    // Get nodes cast to the correct type
    auto modifier = dynamic_cast<CDeclarationModifier*>(modifierNode);
    auto tempNode = dynamic_cast<CTemporaryNode*>(identifierTree);
    auto dataTypeModifier = dynamic_cast<CDataTypeModifier*>(typeModifierNode);

    if (tempNode)
    {
        // Convert the temporary-node tree into a list.
        //    typedef std::vector<CFormulaTreeBase*> NodeList;

        //CTemporaryNode::NodeList nodeList;
        //tempNode->convertToList(nodeList);
        auto& children = tempNode->getChildren();
        for (auto child : children) {
            auto ident = dynamic_cast<CIdentifier*>(child);
            if (ident) {
                // We need to construct an array declaration if the identifier has
                // dimensions.  This will be the case if arg[0] is a CDimensionList.
                CDimensionList* dimList = nullptr;

                if (ident->getArgumentCount() > 0) {
                    dimList = dynamic_cast<CDimensionList*>(ident->getArgument(0));
                }

                CDeclarationStatement* statement = nullptr;
                if (dimList) {
                    statement = new CDeclarationStatement(GetLineNo(), ident->getText(),
                        ident->getCharPos(),
                        *modifier,
                        *dataTypeModifier,
                        dimList,
                        "array declaration");
                }
                else {
                    statement = new CDeclarationStatement(GetLineNo(), ident->getText(),
                        ident->getCharPos(),
                        *modifier,
                        *dataTypeModifier,
                        "declaration");
                }

                this->appendStatement(statement);

                // Detach dimensions from identifier (these have been given to CDeclarationStatement)
                ident->removeChildren(false);
                delete ident;
            }

        }

        //    // Add to a code-block one CAssignment per CIdentifier.
        //    // The expression is shared between multiple assignments to save memory.
        //    CTemporaryNode::NodeList::iterator iter = nodeList.begin();
        //    while (iter != nodeList.end())
        //    {
        //        CIdentifier* ident = dynamic_cast<CIdentifier*>(*iter);
        //        if (ident != NULL)
        //        {
        //            // We need to construct an array declaration if the identifier has
        //            // dimensions.  This will be the case if arg[0] is a CDimensionList.
        //            CDimensionList* dimList = 0;
        //            if (ident->getArgumentCount() > 0)
        //            {
        //                dimList = dynamic_cast<CDimensionList*>(ident->getArgument(0));
        //            }
        //            CDeclarationStatement* statement;
        //            if (dimList != NULL)
        //            {
        //                statement = new CDeclarationStatement(GetLineNo(), ident->getText(),
        //                    ident->getCharPos(),
        //                    *modify
        //                    * dataTypeModifier,
        //                    dimList,
        //                    "array declaration");
        //            }
        //            else
        //            {
        //                statement = new CDeclarationStatement(GetLineNo(), ident->getText(),
        //                    ident->getCharPos(),
        //                    *modify
        //                    * dataTypeModifier,
        //                    "declaration");
        //            }

        //            this->appendStatement(statement);

        //            // Detach dimensions from identifier (these have been given to CDeclarationStatement)
        //            ident->removeChildren(false);
        //            delete ident;
        //        }

        //        ++iter;
        //    }

        delete modifier;
        delete tempNode;
        delete dataTypeModifier;
    }

}


CDeclarationStatement::CDeclarationStatement
(
    int lineNo,
    const std::string& identifier,
    int charPos,
    CDeclarationModifier& modifier,
    CDataTypeModifier& dataTypeModifier,
    const std::string& text
)
    :CStatement(lineNo, text),
    m_Details(identifier,
        modifier.getDeclaration(),
        (DataTypeEnum::DataTypes)dataTypeModifier.getDataType(),
        false,
        modifier.getPersistent()),
    m_Dimensions(0),
    m_ConstraintList(dataTypeModifier.getConstraintList())
{
    setCharPos(charPos);

    if (dataTypeModifier.getDataType() == DataTypeEnum::dtEnum)
    {
        m_Details.setEnumName(dataTypeModifier.getEnumName());
    }

    if (m_ConstraintList)
    {
        addDelegateChild(m_ConstraintList);

        // Owenership of ConstraintList has passed to DeclarationStatement.
        // Remove from DataTypeModifier.
        dataTypeModifier.clearDelegateChildren();
    }
}

CDeclarationStatement::CDeclarationStatement
(
    int lineNo,
    const std::string& identifier,
    int charPos,
    CDeclarationModifier& modifier,
    CDataTypeModifier& dataTypeModifier,
    CFormulaTreeBase* dimensions,
    const std::string& text
)
    :CStatement(lineNo, text),
    m_Details(identifier,
        modifier.getDeclaration(),
        dataTypeModifier.getDataType(),
        false,
        modifier.getPersistent()),
    m_Dimensions(dimensions),
    m_ConstraintList(dataTypeModifier.getConstraintList())
{
    setCharPos(charPos);

    if (dataTypeModifier.getDataType() == DataTypeEnum::dtEnum)
    {
        m_Details.setEnumName(dataTypeModifier.getEnumName());
    }

    //	Hand over responsibility for deletion etc. to base class
    addDelegateChild(m_Dimensions);

    if (m_ConstraintList)
    {
        addDelegateChild(m_ConstraintList);

        // Owenership of ConstraintList has passed to DeclarationStatement.
        // Remove from DataTypeModifier.
        dataTypeModifier.clearDelegateChildren();
    }
}



CDeclaration::CDeclaration
(
    const std::string& identifier,
    DeclTypeEnum::DeclTypes		declType,
    const std::string& dataType,
    bool						isUdfParmameter,
    DeclTypeEnum::PersistentTypes	persistent
)
    :m_VariableName(identifier),
    m_Type(DataTypeEnum::StringToDataType(dataType)),
    m_Declaration(declType),
    m_Constant(false),
    m_Value(0),
    m_EnumType(NULL),
    m_isUdfParameter(isUdfParmameter),
    m_validValues(0),
    m_hasArrayVariableConstraint(false),
    //m_IsGlobalTime(false),
    //m_IsIgnore(false),
    m_Persistent(persistent),
    m_TOffset(-1)
{
    initDataType();
}//CDeclaration::CDeclaration

CDeclaration::CDeclaration
(
    const std::string& identifier,
    DeclTypeEnum::DeclTypes		declType,
    DataTypeEnum::DataTypes		dataType,
    bool						isUdfParmameter,
    DeclTypeEnum::PersistentTypes	persistent
)
    :m_VariableName(identifier),
    m_Type(dataType),
    m_Declaration(declType),
    m_Constant(false),
    m_Value(0),
    m_EnumType(NULL),
    m_isUdfParameter(isUdfParmameter),
    m_validValues(0),
    m_hasArrayVariableConstraint(false),
    m_IsGlobalTime(false),
    m_IsIgnore(false),
    m_Persistent(persistent),
    m_TOffset(-1)
{
    initDataType();
}//CDeclaration::CDeclaration

CDeclaration::CDeclaration
(
    const std::string& value,
    DataTypeEnum::DataTypes dataType,
    bool					isUdfParmameter,
    DeclTypeEnum::PersistentTypes	persistent
)
    :m_VariableName(value),
    m_Type(dataType),
    m_Declaration(DeclTypeEnum::dcPrivate),
    m_Constant(true),
    //m_Value(CValue::CreateValue(value, dataType)),
    m_EnumType(NULL),
    m_isUdfParameter(isUdfParmameter),
    m_validValues(0),
    m_hasArrayVariableConstraint(false),
    m_IsGlobalTime(false),
    m_IsIgnore(false),
    m_Persistent(persistent),
    m_TOffset(-1)
{
    //	Having created a value, we should reset the dataType for this node. For large integers
    //	the data type will actually be a double, and we need to indicate that, so that 
    //	the correct operator functors are used.
    m_Type = m_Value->getType();
    initDataType();
}//CDeclaration::CDeclaration


CValue* CValue::CreateValue
(
    const std::string& valueString,
    DataTypeEnum::DataTypes dataType
)
{
    switch (dataType)
    {
    case DataTypeEnum::dtInteger:	return CreateInteger(valueString);
    case DataTypeEnum::dtReal:
    {
        if (valueString.find_first_of(".") != std::string::npos || valueString.find_first_of("E") != std::string::npos) // treat as real!
            return new CRealValue(atof(valueString.c_str()));
        return CreateInteger(valueString);
    }
    case DataTypeEnum::dtString:	return new CTextValue(valueString);
    case DataTypeEnum::dtBool:		return new CBoolValue(valueString == "true");

    default:						return nullptr;
    }
}

CValue* CValue::CreateValue(const std::any& anyValue, DataTypeEnum::DataTypes dataType)
{
    switch (dataType)
    {
    case DataTypeEnum::dtInteger:
        return new CIntegerValue(std::any_cast<int>(anyValue));
    case DataTypeEnum::dtReal:
        return new CRealValue(std::any_cast<double>(anyValue));
    case DataTypeEnum::dtString:
        return new CTextValue(std::any_cast<std::string>(anyValue));
    case DataTypeEnum::dtBool:
        return new CBoolValue(std::any_cast<bool>(anyValue));
    default:
        return nullptr;
    }
}

CValue* CValue::CreateInteger
(
    const std::string& valueString
)
{
    //	Prophet can express integers that are too big for c++ int
    double asDouble = atof(valueString.c_str());

    if (fabs(asDouble) > INT_MAX)
        return new CRealValue(asDouble);
    else
        return new CIntegerValue((int)asDouble);
    //if
}//CValue::CreateInteger


bool CRealValue::equals(const CValue& rval) const
{
    if (
        typeid(rval) == typeid(const CRealValue)
        || typeid(rval) == typeid(const CRealOrIntegerValue)
        || typeid(rval) == typeid(const CIntegerValue)
        )
    {
//        return prtl::_absoluteCompare(getDoubleValue(), rval.getDoubleValue());
    }
    return false;
}

void CRealValue::outputLiteral(std::ostream& os) const
{
    if (std::fabs(getDoubleValue()) > INT_MAX)
    {
        os << "static_cast<double>(" << *this << ")";
    }
    else
    {
        os << *this;
    }
}

bool CRealOrIntegerValue::equals(const CValue& rval) const
{
    if (
        typeid(rval) == typeid(const CRealValue)
        || typeid(rval) == typeid(const CRealOrIntegerValue)
        || typeid(rval) == typeid(const CIntegerValue)
        )
    {
//        return prtl::_absoluteCompare(getDoubleValue(), rval.getDoubleValue());
    }
    return false;
}


CDimensionList::CDimensionList
(
    int lineNo,
    const std::string& intAsString,
    CFormulaTreeBase* nextDim
)
    :CFormulaTreeBase(lineNo, intAsString),	// The size of one single dimension
    m_NextDimension(nextDim)		// Rest of dimensions in the list
{
    //	Hand over responsibility for deletion etc. to base class
    addDelegateChild(m_NextDimension);
/*
    DimSpecification dimSpec;
    //	See if the single dimension passed in here is valid
    size_t noneInteger = intAsString.find_first_not_of("0123456789-");

    if (noneInteger == std::string::npos)
    {	// integer dimension
        dimSpec.SetNumber(atoi(intAsString.c_str()));
    }
    else
    {	// Could be an enum
        dimSpec.SetEnum(intAsString);
    }
    m_Dimensions.push_back(dimSpec);
    */
}

CDimensionList::~CDimensionList()
{
}

CExtendedMemberRHS::CExtendedMemberRHS
(
    int lineNo,
    const std::string& text,
    CFormulaTreeBase* arguments
)
    :CDimensionUser(lineNo, text, arguments),
    m_Parent(nullptr),
    m_Declaration(nullptr)
{

}

CExtendedMemberRHS::~CExtendedMemberRHS()
{

}

/*
DataTypeEnum::DataTypes CExtendedMemberRHS::getReturnType() const
{
    if (getDeclaration())
    {
        DataTypeEnum::DataTypes dt = getDeclaration()->getDataType();
        DataTypeEnum::DataTypes ddt = getDeclaration()->getDetectedDataType();
        if (ddt == DataTypeEnum::dtRealOrInteger)
        {
            const CExtendedFormula* xf = getFormula();
            if (xf)
            {
                xf->getHandle()->getAnalyser()->getEFDataTypeVisitor();
                dt = getDeclaration()->getDataType();
            }
            else
            {
                const auto mi = getModuleInputFormula();
                if (mi)
                {
                    const auto vh = getVariableHandle();
                    PRTL_ASSERT(vh);
                    vh->getAnalyser()->getEFDataTypeVisitor();
                    dt = getDeclaration()->getDataType();
                }

            }
        }
        return dt;
    }
    else 
        return DataTypeEnum::dtUnknown;
    //if
}//CExtendedMemberRHS::getReturnType
*/

/*
const CValue* CExtendedMemberRHS::getCompiletimeValue() const
{
    const CExtendedFormula* xf = getFormula();
    if (!xf)
        return nullptr; // note that we don't calculate compile-time values for module inputs, so we don't check getModuleInputFormula() here

    if (xf->getIsParameterised())
    {
        auto vh = xf->getHandle();
        PRTL_ASSERT(vh);
        auto a = vh->getAnalyser();
        PRTL_ASSERT(a);
        CParamExtFormInstanceVisitor* v = a->getParamExtFormInstanceVisitor();
        PRTL_ASSERT(v);
        const CValue* value = v->getParameterValue(getText());
        if (value)
            return value;
    }

    if (getDeclaration())
        //		The declaration has the information
        return getDeclaration()->getValue();
    else
        return nullptr;
    //if
}//CExtendedMemberRHS::getCompiletimeValue
*/
const CDeclaration* CExtendedMemberRHS::getDeclaration(bool* bCausedBySyntaxProblem) const
{
    //	Only try once
    //if (!m_Declaration && getFormula())
    //{
    //    const CExtendedFormula* extForm = getFormula();
    //    m_Declaration = extForm->getMember(getText());
    //    if (!m_Declaration)
    //    {
    //        if (bCausedBySyntaxProblem && !extForm->SyntaxCorrect())
    //            *bCausedBySyntaxProblem = true;
    //    }
    //}
    //// EMRHS can instead belong to a Module Extended Input variable - check there as well
    //if (!m_Declaration)
    //{
    //    setDeclForModuleExtInput();
    //}
    return m_Declaration;
}//CExtendedMemberRHS::getDeclaration

//const CExtendedFormula* CExtendedMemberRHS::getFormula() const
//{
//    //	Should be our parent's body
//    const CVariableHandle* vh = getVariableHandle();
//    if (vh)
//        return dynamic_cast <const CExtendedFormula*> (vh->getBody());
//    else
//        return nullptr;
//    //if
//}//CExtendedMemberRHS::getFormula

//const CModuleInput* CExtendedMemberRHS::getModuleInputFormula() const
//{
//    //	Should be our parent's body
//    const CVariableHandle* vh = getVariableHandle();
//    if (vh)
//        return dynamic_cast <const CModuleInput*> (vh->getBody());
//    else
//        return nullptr;
//}

const CVariableHandle* CExtendedMemberRHS::getVariableHandle() const
{
 //   const CIdentifier* formula = dynamic_cast <CIdentifier*> (m_Parent->getFormula());
    return nullptr; // formula->getGlobalVariable();
}

void CExtendedMemberRHS::setDeclForModuleExtInput() const
{
 /*   const CIdentifier* formula = dynamic_cast <CIdentifier*> (m_Parent->getFormula());
    if (formula && formula->getGlobalVariable())
    {
        const CModuleInput* mi = dynamic_cast <const CModuleInput*> (formula->getGlobalVariable()->getBody());
        if (mi)
        {
            m_Declaration = mi->getMemberDeclaration(getText());
        }
    }*/
}

//EFOptHelper& CExtendedMemberRHS::getOptHelper()
//{
//    if (!efOptHelper)
//    {
//        efOptHelper = std::make_unique<EFOptHelper>();
//    }
//    return *efOptHelper.get();
//}


// Helper funcs
const CEnumType* GetEnumTypeByName(const std::string& name) //CEnumManager::getInstance()->lookupType(p1->getText());
{
    return nullptr;
}

const plugindef::PlugInDefinition* GetPluginDef() // lexer->m_pluginManager->lookup($1.GetText());
{
    return nullptr;
}
