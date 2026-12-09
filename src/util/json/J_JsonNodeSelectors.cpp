#include "util/json/J_JsonNodeSelectors.h"

#include "util/json/J_ChainedFunctor.h"
#include "util/json/J_JsonArrayNodeSelector.h"
#include "util/json/J_JsonElementNodeSelector.h"
#include "util/json/J_JsonFieldNodeSelector.h"
#include "util/json/J_JsonNodeFactories.h"
#include "util/json/J_JsonNodeSelector.h"
#include "util/json/J_JsonObjectNodeSelector.h"
#include "util/json/J_JsonStringNode.h"
#include "util/json/J_JsonStringNodeSelector.h"

#include <stdexcept>
#include <string>

namespace RevisionEngine
{

J_JsonNodeSelector* J_JsonNodeSelectors::func_27349_a(const std::vector<J_Value>& aobj)
{
    return chainOn(aobj, new J_JsonNodeSelector(new J_JsonStringNodeSelector()));
}

J_JsonNodeSelector* J_JsonNodeSelectors::func_27346_b(const std::vector<J_Value>& aobj)
{
    return chainOn(aobj, new J_JsonNodeSelector(new J_JsonArrayNodeSelector()));
}

J_JsonNodeSelector* J_JsonNodeSelectors::func_27353_c(const std::vector<J_Value>& aobj)
{
    return chainOn(aobj, new J_JsonNodeSelector(new J_JsonObjectNodeSelector()));
}

J_JsonNodeSelector* J_JsonNodeSelectors::func_27348_a(const std::string& s)
{
    return func_27350_a(J_JsonNodeFactories::aJsonString(s));
}

J_JsonNodeSelector* J_JsonNodeSelectors::func_27350_a(J_JsonStringNode* j_jsonstringnode)
{
    return new J_JsonNodeSelector(new J_JsonFieldNodeSelector(j_jsonstringnode->getText()));
}

J_JsonNodeSelector* J_JsonNodeSelectors::func_27351_b(const std::string& s)
{
    return func_27353_c(std::vector<J_Value>())->with(func_27348_a(s));
}

J_JsonNodeSelector* J_JsonNodeSelectors::func_27347_a(int i)
{
    return new J_JsonNodeSelector(new J_JsonElementNodeSelector(i));
}

J_JsonNodeSelector* J_JsonNodeSelectors::func_27354_b(int i)
{
    return func_27346_b(std::vector<J_Value>())->with(func_27347_a(i));
}

J_JsonNodeSelector* J_JsonNodeSelectors::chainOn(const std::vector<J_Value>& aobj, J_JsonNodeSelector* j_jsonnodeselector)
{
    J_JsonNodeSelector* j_jsonnodeselector1 = j_jsonnodeselector;
    for (int i = static_cast<int>(aobj.size()) - 1; i >= 0; i--)
    {
        const J_Value& obj = aobj[static_cast<std::size_t>(i)];
        if (std::holds_alternative<int>(obj))
        {
            j_jsonnodeselector1 = chainedJsonNodeSelector(func_27354_b(std::get<int>(obj)), j_jsonnodeselector1);
        }
        else if (std::holds_alternative<std::string>(obj))
        {
            j_jsonnodeselector1 = chainedJsonNodeSelector(func_27351_b(std::get<std::string>(obj)), j_jsonnodeselector1);
        }
        else
        {
            throw std::invalid_argument("Element [" + chainOnElementToString(obj) + "] of path elements [" + chainOnPathToString(aobj) + "] was of illegal type [" + chainOnElementType(obj) + "]; only Integer and String are valid.");
        }
    }
    return j_jsonnodeselector1;
}

J_JsonNodeSelector* J_JsonNodeSelectors::chainedJsonNodeSelector(J_JsonNodeSelector* j_jsonnodeselector, J_JsonNodeSelector* j_jsonnodeselector1)
{
    return new J_JsonNodeSelector(new J_ChainedFunctor(j_jsonnodeselector, j_jsonnodeselector1));
}

std::string J_JsonNodeSelectors::chainOnElementToString(const J_Value& obj)
{
    if (std::holds_alternative<int>(obj))
    {
        return std::to_string(std::get<int>(obj));
    }
    if (std::holds_alternative<std::string>(obj))
    {
        return std::get<std::string>(obj);
    }
    return "illegal element";
}

std::string J_JsonNodeSelectors::chainOnPathToString(const std::vector<J_Value>& aobj)
{
    std::string builder = "[";
    bool flag = true;
    for (const J_Value& obj : aobj)
    {
        if (!flag)
        {
            builder.append(", ");
        }
        flag = false;
        builder.append(chainOnElementToString(obj));
    }
    builder.append("]");
    return builder;
}

std::string J_JsonNodeSelectors::chainOnElementType(const J_Value& obj)
{
    if (std::holds_alternative<int>(obj))
    {
        return "java.lang.Integer";
    }
    if (std::holds_alternative<std::string>(obj))
    {
        return "java.lang.String";
    }
    if (std::holds_alternative<J_JsonNode*>(obj))
    {
        return "net.minecraft.src.J_JsonNode";
    }
    if (std::holds_alternative<J_JsonNodeList>(obj))
    {
        return "net.minecraft.src.J_JsonNodeList";
    }
    if (std::holds_alternative<J_JsonObjectNodeList>(obj))
    {
        return "net.minecraft.src.J_JsonObjectNodeList";
    }
    return "null";
}

} // namespace RevisionEngine
