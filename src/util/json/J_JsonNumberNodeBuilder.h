#pragma once

#include "util/json/J_JsonNodeBuilder.h"

#include <string>

namespace RevisionEngine
{

class J_JsonNode;

// Builds a JSON number node.
class J_JsonNumberNodeBuilder : public J_JsonNodeBuilder
{
public:
    explicit J_JsonNumberNodeBuilder(const std::string& s);

    J_JsonNode* buildNode() const override;

private:
    J_JsonNode* field_27239_a;
};

} // namespace RevisionEngine
