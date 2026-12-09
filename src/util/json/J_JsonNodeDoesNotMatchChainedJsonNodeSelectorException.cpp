#include "util/json/J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException.h"

#include "util/json/J_Functor.h"
#include "util/json/J_JsonNodeSelector.h"

#include <string>

namespace RevisionEngine
{

J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException::func_27322_a(const J_Functor* j_functor)
{
    return J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException(j_functor, std::vector<J_JsonNodeSelector*>());
}

J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException::func_27323_a(const J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException& j_jsonnodedoesnotmatchchainedjsonnodeselectorexception, J_JsonNodeSelector* j_jsonnodeselector)
{
    std::vector<J_JsonNodeSelector*> linkedlist = j_jsonnodedoesnotmatchchainedjsonnodeselectorexception.failPath;
    linkedlist.push_back(j_jsonnodeselector);
    return J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException(j_jsonnodedoesnotmatchchainedjsonnodeselectorexception.failedNode, linkedlist);
}

J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException::func_27321_b(const J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException& j_jsonnodedoesnotmatchchainedjsonnodeselectorexception, J_JsonNodeSelector* j_jsonnodeselector)
{
    std::vector<J_JsonNodeSelector*> linkedlist;
    linkedlist.push_back(j_jsonnodeselector);
    return J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException(j_jsonnodedoesnotmatchchainedjsonnodeselectorexception.failedNode, linkedlist);
}

std::string J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException::getShortFormFailPath(const std::vector<J_JsonNodeSelector*>& list)
{
    std::string builder;
    for (int i = static_cast<int>(list.size()) - 1; i >= 0; i--)
    {
        builder.append(list[static_cast<std::size_t>(i)]->shortForm());
        if (i != 0)
        {
            builder.append(".");
        }
    }
    return builder;
}

J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException::J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException(const J_Functor* j_functor, const std::vector<J_JsonNodeSelector*>& list) : J_JsonNodeDoesNotMatchJsonNodeSelectorException("Failed to match any JSON node at [" + getShortFormFailPath(list) + "]"), failedNode(j_functor), failPath(list)
{
}

std::string J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException::toString() const
{
    std::string builder = "JsonNodeDoesNotMatchJsonNodeSelectorException{failedNode=";
    builder.append(failedNode->toString());
    builder.append(", failPath=[");
    for (std::size_t i = 0; i < failPath.size(); i++)
    {
        if (i != 0)
        {
            builder.append(", ");
        }
        builder.append(failPath[i]->toString());
    }
    builder.append("]}");
    return builder;
}

} // namespace RevisionEngine
