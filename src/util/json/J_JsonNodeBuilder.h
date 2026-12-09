#pragma once

namespace RevisionEngine
{

class J_JsonNode;

// Interface for builders that create JSON nodes.
class J_JsonNodeBuilder
{
public:
    virtual ~J_JsonNodeBuilder() = default;

    virtual J_JsonNode* buildNode() const = 0;
};

} // namespace RevisionEngine
