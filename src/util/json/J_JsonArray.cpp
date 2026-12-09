#include "util/json/J_JsonArray.h"

#include <stdexcept>
#include <string>

namespace RevisionEngine
{

namespace
{
std::string jsonArrayElementsToString(const J_JsonNodeList& elements)
{
    std::string builder = "[";
    bool flag = true;
    for (J_JsonNode* element : elements)
    {
        if (!flag)
        {
            builder.append(", ");
        }
        flag = false;
        builder.append(element->toString());
    }
    builder.append("]");
    return builder;
}
} // namespace

J_JsonArray::J_JsonArray(const J_JsonNodeList& elements) : elements(elements)
{
}

EnumJsonNodeType J_JsonArray::getType() const
{
    return EnumJsonNodeType::ARRAY;
}

J_JsonNodeList J_JsonArray::getElements() const
{
    return elements;
}

std::string J_JsonArray::getText() const
{
    throw std::logic_error("Attempt to get text on a JsonNode without text.");
}

J_JsonObjectNodeList J_JsonArray::getFields() const
{
    throw std::logic_error("Attempt to get fields on a JsonNode without fields.");
}

std::string J_JsonArray::toString() const
{
    return "JsonArray elements:[" + jsonArrayElementsToString(elements) + "]";
}

} // namespace RevisionEngine
