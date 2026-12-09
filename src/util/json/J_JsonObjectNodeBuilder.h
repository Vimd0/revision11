#pragma once

#include "util/json/J_JsonNodeBuilder.h"

#include <vector>

namespace RevisionEngine
{

class J_JsonFieldBuilder;
class J_JsonRootNode;

// Builds a JSON object from fields.
class J_JsonObjectNodeBuilder : public J_JsonNodeBuilder
{
public:
    J_JsonObjectNodeBuilder* withFieldBuilder(J_JsonFieldBuilder* j_jsonfieldbuilder);

    J_JsonRootNode* func_27235_a() const;
    J_JsonNode* buildNode() const override;

private:
    std::vector<J_JsonFieldBuilder*> fieldBuilders;
};

} // namespace RevisionEngine
