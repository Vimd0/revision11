#include "util/json/J_JsonConstants.h"

#include <stdexcept>
#include <string>

namespace RevisionEngine
{

J_JsonConstants* J_JsonConstants::nullNode = new J_JsonConstants(EnumJsonNodeType::JSON_NULL);
J_JsonConstants* J_JsonConstants::trueNode = new J_JsonConstants(EnumJsonNodeType::JSON_TRUE);
J_JsonConstants* J_JsonConstants::falseNode = new J_JsonConstants(EnumJsonNodeType::JSON_FALSE);

J_JsonConstants::J_JsonConstants(EnumJsonNodeType enumjsonnodetype) : jsonNodeType(enumjsonnodetype)
{
}

EnumJsonNodeType J_JsonConstants::getType() const
{
    return jsonNodeType;
}

std::string J_JsonConstants::getText() const
{
    throw std::logic_error("Attempt to get text on a JsonNode without text.");
}

J_JsonObjectNodeList J_JsonConstants::getFields() const
{
    throw std::logic_error("Attempt to get fields on a JsonNode without fields.");
}

J_JsonNodeList J_JsonConstants::getElements() const
{
    throw std::logic_error("Attempt to get elements on a JsonNode without elements.");
}

} // namespace RevisionEngine
