#include "util/json/J_JsonNode.h"

#include "util/json/J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException.h"
#include "util/json/J_JsonNodeDoesNotMatchPathElementsException.h"
#include "util/json/J_JsonNodeFactories.h"
#include "util/json/J_JsonNodeSelectors.h"
#include "util/json/J_JsonNodeSelector.h"

#include <string>

namespace RevisionEngine
{

std::string J_JsonNode::getStringValue(const std::vector<J_Value>& aobj)
{
    return std::get<std::string>(wrapExceptionsFor(J_JsonNodeSelectors::func_27349_a(aobj), aobj));
}

J_JsonNodeList J_JsonNode::getArrayNode(const std::vector<J_Value>& aobj)
{
    return std::get<J_JsonNodeList>(wrapExceptionsFor(J_JsonNodeSelectors::func_27346_b(aobj), aobj));
}

J_Value J_JsonNode::wrapExceptionsFor(J_JsonNodeSelector* j_jsonnodeselector, const std::vector<J_Value>& aobj)
{
    try
    {
        return j_jsonnodeselector->getValue(this);
    }
    catch (const J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException& j_jsonnodedoesnotmatchchainedjsonnodeselectorexception)
    {
        J_JsonNodeList nodes;
        nodes.push_back(this);
        throw J_JsonNodeDoesNotMatchPathElementsException::jsonNodeDoesNotMatchPathElementsException(j_jsonnodedoesnotmatchchainedjsonnodeselectorexception, aobj, J_JsonNodeFactories::aJsonArray(nodes));
    }
}

std::string J_JsonNode::toString() const
{
    return "J_JsonNode";
}

} // namespace RevisionEngine
