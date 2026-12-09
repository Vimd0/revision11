#pragma once

#include "util/json/J_JsonRootNode.h"

namespace RevisionEngine
{

// JSON array node.
class J_JsonArray : public J_JsonRootNode
{
public:
    explicit J_JsonArray(const J_JsonNodeList& elements);

    EnumJsonNodeType getType() const override;
    J_JsonNodeList getElements() const override;
    std::string getText() const override;
    J_JsonObjectNodeList getFields() const override;

    std::string toString() const override;

private:
    const J_JsonNodeList elements;
};

} // namespace RevisionEngine
