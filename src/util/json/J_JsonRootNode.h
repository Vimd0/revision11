#pragma once

#include "util/json/J_JsonNode.h"

namespace RevisionEngine
{

class J_JsonRootNode : public J_JsonNode
{
protected:
    J_JsonRootNode() = default;

public:
    ~J_JsonRootNode() override = default;
};

} // namespace RevisionEngine
