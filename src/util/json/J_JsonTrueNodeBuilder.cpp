#include "util/json/J_JsonTrueNodeBuilder.h"

#include "util/json/J_JsonNodeFactories.h"

namespace RevisionEngine
{

J_JsonNode* J_JsonTrueNodeBuilder::buildNode() const
{
    return J_JsonNodeFactories::aJsonTrue();
}

} // namespace RevisionEngine
