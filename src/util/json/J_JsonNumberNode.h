#pragma once

#include "util/json/J_JsonNode.h"

#include <regex>
#include <string>

namespace RevisionEngine
{

// JSON number node.
class J_JsonNumberNode : public J_JsonNode
{
public:
    explicit J_JsonNumberNode(const std::string& s);

    EnumJsonNodeType getType() const override;
    std::string getText() const override;
    J_JsonObjectNodeList getFields() const override;
    J_JsonNodeList getElements() const override;

    std::string toString() const override;

private:
    static const std::regex PATTERN;

    const std::string value;
};

} // namespace RevisionEngine
