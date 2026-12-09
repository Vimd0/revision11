#pragma once

#include "util/json/J_JsonNodeBuilder.h"

namespace RevisionEngine
{

class J_JsonNode;

// Builds the JSON false literal.
class J_JsonFalseNodeBuilder : public J_JsonNodeBuilder
{
public:
    J_JsonNode* buildNode() const override;
};

} // namespace RevisionEngine
