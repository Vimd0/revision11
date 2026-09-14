#include "common/J_JsonNullNodeBuilder.h"

#include "common/J_JsonNodeFactories.h"

namespace RevisionEngine
{

J_JsonNode* J_JsonNullNodeBuilder::buildNode() const
{
    return J_JsonNodeFactories::aJsonNull();
}

} // namespace RevisionEngine
