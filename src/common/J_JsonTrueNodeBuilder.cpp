#include "common/J_JsonTrueNodeBuilder.h"

#include "common/J_JsonNodeFactories.h"

namespace RevisionEngine
{

J_JsonNode* J_JsonTrueNodeBuilder::buildNode() const
{
    return J_JsonNodeFactories::aJsonTrue();
}

} // namespace RevisionEngine
