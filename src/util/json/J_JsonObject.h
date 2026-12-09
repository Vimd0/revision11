#pragma once

#include "util/json/J_JsonRootNode.h"

namespace RevisionEngine
{

// JSON object node.
class J_JsonObject : public J_JsonRootNode
{
public:
    explicit J_JsonObject(const J_JsonObjectNodeList& fields);

    J_JsonObjectNodeList getFields() const override;
    EnumJsonNodeType getType() const override;
    std::string getText() const override;
    J_JsonNodeList getElements() const override;

    std::string toString() const override;

private:
    const J_JsonObjectNodeList fields;
};

} // namespace RevisionEngine
