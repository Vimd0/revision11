#include "util/json/J_JsonStringNode.h"

#include <stdexcept>
#include <string>

namespace RevisionEngine
{

J_JsonStringNode::J_JsonStringNode(const std::string& s) : value(s)
{
}

EnumJsonNodeType J_JsonStringNode::getType() const
{
    return EnumJsonNodeType::STRING;
}

std::string J_JsonStringNode::getText() const
{
    return value;
}

J_JsonObjectNodeList J_JsonStringNode::getFields() const
{
    throw std::logic_error("Attempt to get fields on a JsonNode without fields.");
}

J_JsonNodeList J_JsonStringNode::getElements() const
{
    throw std::logic_error("Attempt to get elements on a JsonNode without elements.");
}

std::string J_JsonStringNode::toString() const
{
    return "JsonStringNode value:[" + value + "]";
}

} // namespace RevisionEngine
