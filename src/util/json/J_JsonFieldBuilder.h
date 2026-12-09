#pragma once

#include "util/json/J_JsonNode.h"

namespace RevisionEngine
{

class J_JsonNodeBuilder;
class J_JsonStringNode;

// Builds one name/value field of a JSON object.
class J_JsonFieldBuilder
{
public:
    static J_JsonFieldBuilder* aJsonFieldBuilder();

    J_JsonFieldBuilder* withKey(J_JsonNodeBuilder* j_jsonnodebuilder);
    J_JsonFieldBuilder* withValue(J_JsonNodeBuilder* j_jsonnodebuilder);
    J_JsonStringNode* func_27303_b();
    J_JsonNode* buildValue();

private:
    J_JsonFieldBuilder() = default;

    J_JsonNodeBuilder* key = nullptr;
    J_JsonNodeBuilder* valueBuilder = nullptr;
};

} // namespace RevisionEngine
