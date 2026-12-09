#pragma once

#include "util/json/J_JsonNode.h"

#include <string>

namespace RevisionEngine
{

class J_JsonStringNode : public J_JsonNode
{
public:
    explicit J_JsonStringNode(const std::string& s);

    EnumJsonNodeType getType() const override;
    std::string getText() const override;
    J_JsonObjectNodeList getFields() const override;
    J_JsonNodeList getElements() const override;

    std::string toString() const override;
    int func_27223_a(const J_JsonStringNode& j_jsonstringnode) const;

private:
    const std::string value;
};

} // namespace RevisionEngine
