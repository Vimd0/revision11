#include "util/json/J_JsonNullNodeBuilder.h"

#include "util/json/J_JsonNodeFactories.h"

namespace RevisionEngine
{

J_JsonNode* J_JsonNullNodeBuilder::buildNode() const
{
    return J_JsonNodeFactories::aJsonNull();
}

} // namespace RevisionEngine
