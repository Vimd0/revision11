#include "util/json/J_JsonFalseNodeBuilder.h"

#include "util/json/J_JsonNodeFactories.h"

namespace RevisionEngine
{

J_JsonNode* J_JsonFalseNodeBuilder::buildNode() const
{
    return J_JsonNodeFactories::aJsonFalse();
}

} // namespace RevisionEngine
