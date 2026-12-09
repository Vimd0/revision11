#include "util/json/J_JsonNodeDoesNotMatchPathElementsException.h"

#include "util/json/J_CompactJsonFormatter.h"
#include "util/json/J_Functor.h"
#include "util/json/J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException.h"
#include "util/json/J_JsonNodeFactories.h"
#include "util/json/J_JsonRootNode.h"

#include <string>

namespace RevisionEngine
{

namespace
{
J_CompactJsonFormatter JSON_FORMATTER;
}

J_JsonNodeDoesNotMatchPathElementsException J_JsonNodeDoesNotMatchPathElementsException::jsonNodeDoesNotMatchPathElementsException(const J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException& j_jsonnodedoesnotmatchchainedjsonnodeselectorexception, const std::vector<J_Value>& aobj, J_JsonRootNode* j_jsonrootnode)
{
    return J_JsonNodeDoesNotMatchPathElementsException(formatMessage(j_jsonnodedoesnotmatchchainedjsonnodeselectorexception, aobj, j_jsonrootnode));
}

std::string J_JsonNodeDoesNotMatchPathElementsException::formatMessage(const J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException& j_jsonnodedoesnotmatchchainedjsonnodeselectorexception, const std::vector<J_Value>& aobj, J_JsonRootNode* j_jsonrootnode)
{
    return "Failed to find " + j_jsonnodedoesnotmatchchainedjsonnodeselectorexception.failedNode->toString() + " at [" + J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException::getShortFormFailPath(j_jsonnodedoesnotmatchchainedjsonnodeselectorexception.failPath) + "] while resolving [" + commaSeparate(aobj) + "] in " + JSON_FORMATTER.format(j_jsonrootnode) + ".";
}

std::string J_JsonNodeDoesNotMatchPathElementsException::commaSeparate(const std::vector<J_Value>& aobj)
{
    std::string builder;
    bool flag = true;
    for (const J_Value& obj : aobj)
    {
        if (!flag)
        {
            builder.append(".");
        }
        flag = false;
        if (std::holds_alternative<std::string>(obj))
        {
            builder.append("\"").append(std::get<std::string>(obj)).append("\"");
        }
        else
        {
            builder.append(std::to_string(std::get<int>(obj)));
        }
    }
    return builder;
}

} // namespace RevisionEngine
