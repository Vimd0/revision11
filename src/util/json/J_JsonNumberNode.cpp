#include "util/json/J_JsonNumberNode.h"

#include <stdexcept>
#include <string>

namespace RevisionEngine
{

const std::regex J_JsonNumberNode::PATTERN("(-?)(0|([1-9]([0-9]*)))(\\.[0-9]+)?((e|E)(\\+|-)?[0-9]+)?");

J_JsonNumberNode::J_JsonNumberNode(const std::string& s) : value(s)
{
    if (!std::regex_match(s, PATTERN))
    {
        throw std::invalid_argument("Attempt to construct a JsonNumber with a String [" + s + "] that does not match the JSON number specification.");
    }
}

EnumJsonNodeType J_JsonNumberNode::getType() const
{
    return EnumJsonNodeType::NUMBER;
}

std::string J_JsonNumberNode::getText() const
{
    return value;
}

J_JsonObjectNodeList J_JsonNumberNode::getFields() const
{
    throw std::logic_error("Attempt to get fields on a JsonNode without fields.");
}

J_JsonNodeList J_JsonNumberNode::getElements() const
{
    throw std::logic_error("Attempt to get elements on a JsonNode without elements.");
}

std::string J_JsonNumberNode::toString() const
{
    return "JsonNumberNode value:[" + value + "]";
}

} // namespace RevisionEngine
