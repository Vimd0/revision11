#pragma once

#include "util/json/J_JsonNodeDoesNotMatchJsonNodeSelectorException.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

class J_Functor;
class J_JsonNodeSelector;

// Thrown when a chained JSON selector stops matching.
class J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException : public J_JsonNodeDoesNotMatchJsonNodeSelectorException
{
public:
    static J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException func_27322_a(const J_Functor* j_functor);
    static J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException func_27323_a(const J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException& j_jsonnodedoesnotmatchchainedjsonnodeselectorexception, J_JsonNodeSelector* j_jsonnodeselector);
    static J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException func_27321_b(const J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException& j_jsonnodedoesnotmatchchainedjsonnodeselectorexception, J_JsonNodeSelector* j_jsonnodeselector);
    static std::string getShortFormFailPath(const std::vector<J_JsonNodeSelector*>& list);

    std::string toString() const;

    const J_Functor* failedNode;
    std::vector<J_JsonNodeSelector*> failPath;

private:
    J_JsonNodeDoesNotMatchChainedJsonNodeSelectorException(const J_Functor* j_functor, const std::vector<J_JsonNodeSelector*>& list);
};

} // namespace RevisionEngine
