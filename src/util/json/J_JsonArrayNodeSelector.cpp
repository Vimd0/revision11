#include "util/json/J_JsonArrayNodeSelector.h"

#include <string>

namespace RevisionEngine
{

bool J_JsonArrayNodeSelector::matchesNode(const J_Value& obj) const
{
    if (!std::holds_alternative<J_JsonNode*>(obj))
    {
        return false;
    }
    return EnumJsonNodeType::ARRAY == std::get<J_JsonNode*>(obj)->getType();
}

std::string J_JsonArrayNodeSelector::shortForm() const
{
    return "A short form array";
}

std::string J_JsonArrayNodeSelector::toString() const
{
    return "an array";
}

J_Value J_JsonArrayNodeSelector::typeSafeApplyTo(const J_Value& obj) const
{
    return J_Value(std::get<J_JsonNode*>(obj)->getElements());
}

} // namespace RevisionEngine
