#include "util/json/J_JsonFieldNodeSelector.h"

#include <string>

namespace RevisionEngine
{

J_JsonFieldNodeSelector::J_JsonFieldNodeSelector(const std::string& field) : field_27066_a(field)
{
}

bool J_JsonFieldNodeSelector::matchesNode(const J_Value& obj) const
{
    if (!std::holds_alternative<J_JsonObjectNodeList>(obj))
    {
        return false;
    }
    return std::get<J_JsonObjectNodeList>(obj).count(field_27066_a) > 0;
}

std::string J_JsonFieldNodeSelector::shortForm() const
{
    return "\"" + field_27066_a + "\"";
}

std::string J_JsonFieldNodeSelector::toString() const
{
    return "a field called [\"" + field_27066_a + "\"]";
}

J_Value J_JsonFieldNodeSelector::typeSafeApplyTo(const J_Value& obj) const
{
    return J_Value(static_cast<J_JsonNode*>(std::get<J_JsonObjectNodeList>(obj).at(field_27066_a)));
}

} // namespace RevisionEngine
