#include "util/json/J_ChainedFunctor.h"

#include "util/json/J_JsonNodeSelector.h"
#include "util/json/J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException.h"

#include <string>

namespace RevisionEngine
{

J_ChainedFunctor::J_ChainedFunctor(J_JsonNodeSelector* parentJsonNodeSelector, J_JsonNodeSelector* childJsonNodeSelector) : parentJsonNodeSelector(parentJsonNodeSelector), childJsonNodeSelector(childJsonNodeSelector)
{
}

bool J_ChainedFunctor::matchesNode(const J_Value& obj) const
{
    return parentJsonNodeSelector->matches(obj) && childJsonNodeSelector->matches(parentJsonNodeSelector->getValue(obj));
}

J_Value J_ChainedFunctor::applyTo(const J_Value& obj) const
{
    J_Value obj1;
    try
    {
        obj1 = parentJsonNodeSelector->getValue(obj);
    }
    catch (const J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException& j_jsonnodedoesnotmatchchainedjsonnodeselectorexception)
    {
        throw J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException::func_27321_b(j_jsonnodedoesnotmatchchainedjsonnodeselectorexception, parentJsonNodeSelector);
    }
    J_Value obj2;
    try
    {
        obj2 = childJsonNodeSelector->getValue(obj1);
    }
    catch (const J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException& j_jsonnodedoesnotmatchchainedjsonnodeselectorexception1)
    {
        throw J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException::func_27323_a(j_jsonnodedoesnotmatchchainedjsonnodeselectorexception1, parentJsonNodeSelector);
    }
    return obj2;
}

std::string J_ChainedFunctor::shortForm() const
{
    return childJsonNodeSelector->shortForm();
}

std::string J_ChainedFunctor::toString() const
{
    return parentJsonNodeSelector->toString() + ", with " + childJsonNodeSelector->toString();
}

} // namespace RevisionEngine
