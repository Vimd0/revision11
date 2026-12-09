#include "util/json/J_JsonObject.h"

#include <stdexcept>
#include <string>

namespace RevisionEngine
{

namespace
{
std::string jsonObjectFieldsToString(const J_JsonObjectNodeList& fields)
{
    std::string builder = "{";
    bool flag = true;
    for (const auto& field : fields)
    {
        if (!flag)
        {
            builder.append(", ");
        }
        flag = false;
        builder.append("JsonStringNode value:[").append(field.first).append("]=").append(field.second->toString());
    }
    builder.append("}");
    return builder;
}
} // namespace

J_JsonObject::J_JsonObject(const J_JsonObjectNodeList& fields) : fields(fields)
{
}

J_JsonObjectNodeList J_JsonObject::getFields() const
{
    return fields;
}

EnumJsonNodeType J_JsonObject::getType() const
{
    return EnumJsonNodeType::OBJECT;
}

std::string J_JsonObject::getText() const
{
    throw std::logic_error("Attempt to get text on a JsonNode without text.");
}

J_JsonNodeList J_JsonObject::getElements() const
{
    throw std::logic_error("Attempt to get elements on a JsonNode without elements.");
}

std::string J_JsonObject::toString() const
{
    return "JsonObject fields:[" + jsonObjectFieldsToString(fields) + "]";
}

} // namespace RevisionEngine
