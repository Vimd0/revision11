#pragma once

namespace RevisionEngine
{

class J_JsonFieldBuilder;
class J_JsonNodeBuilder;

// Interface for nodes that contain child values.
class J_NodeContainer
{
public:
    virtual ~J_NodeContainer() = default;

    virtual void addNode(J_JsonNodeBuilder* j_jsonnodebuilder) = 0;
    virtual void addField(J_JsonFieldBuilder* j_jsonfieldbuilder) = 0;
};

} // namespace RevisionEngine
