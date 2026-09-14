#include "common/J_JsonObjectNodeBuilder.h"

#include "common/J_JsonFieldBuilder.h"
#include "common/J_JsonNodeFactories.h"
#include "common/J_JsonRootNode.h"
#include "common/J_JsonStringNode.h"

namespace RevisionEngine
{

J_JsonObjectNodeBuilder* J_JsonObjectNodeBuilder::withFieldBuilder(J_JsonFieldBuilder* j_jsonfieldbuilder)
{
    fieldBuilders.push_back(j_jsonfieldbuilder);
    return this;
}

J_JsonRootNode* J_JsonObjectNodeBuilder::func_27235_a() const
{
    J_JsonObjectNodeList map;
    for (J_JsonFieldBuilder* j_jsonfieldbuilder : fieldBuilders)
    {
        map[j_jsonfieldbuilder->func_27303_b()->getText()] = j_jsonfieldbuilder->buildValue();
    }
    return J_JsonNodeFactories::aJsonObject(map);
}

J_JsonNode* J_JsonObjectNodeBuilder::buildNode() const
{
    return func_27235_a();
}

const std::vector<J_JsonFieldBuilder*>& J_JsonObjectNodeBuilder::func_27236_a(const J_JsonObjectNodeBuilder& j_jsonobjectnodebuilder)
{
    return j_jsonobjectnodebuilder.fieldBuilders;
}

} // namespace RevisionEngine
