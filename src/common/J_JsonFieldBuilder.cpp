#include "common/J_JsonFieldBuilder.h"

#include "common/J_JsonNodeBuilder.h"
#include "common/J_JsonStringNode.h"

namespace RevisionEngine
{

J_JsonFieldBuilder* J_JsonFieldBuilder::aJsonFieldBuilder()
{
    return new J_JsonFieldBuilder();
}

J_JsonFieldBuilder* J_JsonFieldBuilder::withKey(J_JsonNodeBuilder* j_jsonnodebuilder)
{
    key = j_jsonnodebuilder;
    return this;
}

J_JsonFieldBuilder* J_JsonFieldBuilder::withValue(J_JsonNodeBuilder* j_jsonnodebuilder)
{
    valueBuilder = j_jsonnodebuilder;
    return this;
}

J_JsonStringNode* J_JsonFieldBuilder::func_27303_b()
{
    return static_cast<J_JsonStringNode*>(key->buildNode());
}

J_JsonNode* J_JsonFieldBuilder::buildValue()
{
    return valueBuilder->buildNode();
}

} // namespace RevisionEngine
