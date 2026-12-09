#include "util/json/J_JsonObjectNodeSelector.h"

#include <string>

namespace RevisionEngine
{

bool J_JsonObjectNodeSelector::matchesNode(const J_Value& obj) const
{
    if (!std::holds_alternative<J_JsonNode*>(obj))
    {
        return false;
    }
    return EnumJsonNodeType::OBJECT == std::get<J_JsonNode*>(obj)->getType();
}

std::string J_JsonObjectNodeSelector::shortForm() const
{
    return "A short form object";
}

std::string J_JsonObjectNodeSelector::toString() const
{
    return "an object";
}

J_Value J_JsonObjectNodeSelector::typeSafeApplyTo(const J_Value& obj) const
{
    return J_Value(std::get<J_JsonNode*>(obj)->getFields());
}

} // namespace RevisionEngine
