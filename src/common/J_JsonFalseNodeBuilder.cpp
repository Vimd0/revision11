#include "common/J_JsonFalseNodeBuilder.h"

#include "common/J_JsonNodeFactories.h"

namespace RevisionEngine
{

J_JsonNode* J_JsonFalseNodeBuilder::buildNode() const
{
    return J_JsonNodeFactories::aJsonFalse();
}

} // namespace RevisionEngine
