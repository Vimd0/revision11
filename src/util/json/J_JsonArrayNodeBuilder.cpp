#include "util/json/J_JsonArrayNodeBuilder.h"

#include "util/json/J_JsonNodeFactories.h"
#include "util/json/J_JsonRootNode.h"

namespace RevisionEngine
{

J_JsonArrayNodeBuilder* J_JsonArrayNodeBuilder::withElement(J_JsonNodeBuilder* j_jsonnodebuilder)
{
    elementBuilders.push_back(j_jsonnodebuilder);
    return this;
}

J_JsonRootNode* J_JsonArrayNodeBuilder::build() const
{
    J_JsonNodeList list;
    for (J_JsonNodeBuilder* j_jsonnodebuilder : elementBuilders)
    {
        list.push_back(j_jsonnodebuilder->buildNode());
    }
    return J_JsonNodeFactories::aJsonArray(list);
}

J_JsonNode* J_JsonArrayNodeBuilder::buildNode() const
{
    return build();
}

} // namespace RevisionEngine
