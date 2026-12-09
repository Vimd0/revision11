#pragma once

#include "util/json/J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException.h"
#include "util/json/J_JsonNode.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

class J_JsonRootNode;

// Thrown when a JSON path does not match the tree.
class J_JsonNodeDoesNotMatchPathElementsException : public J_JsonNodeDoesNotMatchJsonNodeSelectorException
{
public:
    static J_JsonNodeDoesNotMatchPathElementsException jsonNodeDoesNotMatchPathElementsException(const J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException& j_jsonnodedoesnotmatchchainedjsonnodeselectorexception, const std::vector<J_Value>& aobj, J_JsonRootNode* j_jsonrootnode);

private:
    explicit J_JsonNodeDoesNotMatchPathElementsException(const std::string& s) : J_JsonNodeDoesNotMatchJsonNodeSelectorException(s)
    {
    }

    static std::string formatMessage(const J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException& j_jsonnodedoesnotmatchchainedjsonnodeselectorexception, const std::vector<J_Value>& aobj, J_JsonRootNode* j_jsonrootnode);
    static std::string commaSeparate(const std::vector<J_Value>& aobj);
};

} // namespace RevisionEngine
