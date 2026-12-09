#pragma once

#include "util/json/J_JsonNode.h"

namespace RevisionEngine
{

// JSON literal node for null, true or false.
class J_JsonConstants : public J_JsonNode
{
public:
    static J_JsonConstants* nullNode;
    static J_JsonConstants* trueNode;
    static J_JsonConstants* falseNode;

    EnumJsonNodeType getType() const override;
    std::string getText() const override;
    J_JsonObjectNodeList getFields() const override;
    J_JsonNodeList getElements() const override;

private:
    explicit J_JsonConstants(EnumJsonNodeType enumjsonnodetype);

    EnumJsonNodeType jsonNodeType;
};

} // namespace RevisionEngine
