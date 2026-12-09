#include "util/json/J_JsonStringNodeSelector.h"

#include <string>

namespace RevisionEngine
{

bool J_JsonStringNodeSelector::matchesNode(const J_Value& obj) const
{
    if (!std::holds_alternative<J_JsonNode*>(obj))
    {
        return false;
    }
    return EnumJsonNodeType::STRING == std::get<J_JsonNode*>(obj)->getType();
}

std::string J_JsonStringNodeSelector::shortForm() const
{
    return "A short form string";
}

std::string J_JsonStringNodeSelector::toString() const
{
    return "a value that is a string";
}

J_Value J_JsonStringNodeSelector::typeSafeApplyTo(const J_Value& obj) const
{
    return J_Value(std::get<J_JsonNode*>(obj)->getText());
}

} // namespace RevisionEngine
