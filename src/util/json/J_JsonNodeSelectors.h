#pragma once

#include "util/json/J_JsonNode.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

class J_JsonNodeSelector;
class J_JsonStringNode;

// Factory for the standard JSON node selectors.
class J_JsonNodeSelectors
{
public:
    static J_JsonNodeSelector* func_27349_a(const std::vector<J_Value>& aobj);
    static J_JsonNodeSelector* func_27346_b(const std::vector<J_Value>& aobj);
    static J_JsonNodeSelector* func_27353_c(const std::vector<J_Value>& aobj);
    static J_JsonNodeSelector* func_27348_a(const std::string& s);
    static J_JsonNodeSelector* func_27350_a(J_JsonStringNode* j_jsonstringnode);
    static J_JsonNodeSelector* func_27351_b(const std::string& s);
    static J_JsonNodeSelector* func_27347_a(int i);
    static J_JsonNodeSelector* func_27354_b(int i);

private:
    J_JsonNodeSelectors() = delete;

    static J_JsonNodeSelector* chainOn(const std::vector<J_Value>& aobj, J_JsonNodeSelector* j_jsonnodeselector);
    static J_JsonNodeSelector* chainedJsonNodeSelector(J_JsonNodeSelector* j_jsonnodeselector, J_JsonNodeSelector* j_jsonnodeselector1);
    static std::string chainOnElementToString(const J_Value& obj);
    static std::string chainOnPathToString(const std::vector<J_Value>& aobj);
    static std::string chainOnElementType(const J_Value& obj);
};

} // namespace RevisionEngine
