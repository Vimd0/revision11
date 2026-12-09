#pragma once

#include "util/json/J_JsonNodeBuilder.h"

#include <string>

namespace RevisionEngine
{

class J_JsonStringNode;

// Builds a JSON string node.
class J_JsonStringNodeBuilder : public J_JsonNodeBuilder
{
public:
    explicit J_JsonStringNodeBuilder(const std::string& s);

    J_JsonStringNode* func_27243_a();
    J_JsonNode* buildNode() const override;

private:
    const std::string field_27244_a;
};

} // namespace RevisionEngine
