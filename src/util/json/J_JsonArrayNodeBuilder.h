#pragma once

#include "util/json/J_JsonNodeBuilder.h"

#include <vector>

namespace RevisionEngine
{

class J_JsonRootNode;

// Builds a JSON array from child values.
class J_JsonArrayNodeBuilder : public J_JsonNodeBuilder
{
public:
    J_JsonArrayNodeBuilder* withElement(J_JsonNodeBuilder* j_jsonnodebuilder);

    J_JsonRootNode* build() const;
    J_JsonNode* buildNode() const override;

private:
    std::vector<J_JsonNodeBuilder*> elementBuilders;
};

} // namespace RevisionEngine
