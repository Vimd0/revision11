#include "util/json/J_JsonElementNodeSelector.h"

#include <string>

namespace RevisionEngine
{

J_JsonElementNodeSelector::J_JsonElementNodeSelector(int i) : index(i)
{
}

bool J_JsonElementNodeSelector::matchesNode(const J_Value& obj) const
{
    if (!std::holds_alternative<J_JsonNodeList>(obj))
    {
        return false;
    }
    return std::get<J_JsonNodeList>(obj).size() > static_cast<std::size_t>(index);
}

std::string J_JsonElementNodeSelector::shortForm() const
{
    return std::to_string(index);
}

std::string J_JsonElementNodeSelector::toString() const
{
    return "an element at index [" + std::to_string(index) + "]";
}

J_Value J_JsonElementNodeSelector::typeSafeApplyTo(const J_Value& obj) const
{
    return J_Value(static_cast<J_JsonNode*>(std::get<J_JsonNodeList>(obj)[static_cast<std::size_t>(index)]));
}

} // namespace RevisionEngine
