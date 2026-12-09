#include "util/json/J_JsonNumberNodeBuilder.h"

#include "util/json/J_JsonNodeFactories.h"

namespace RevisionEngine
{

J_JsonNumberNodeBuilder::J_JsonNumberNodeBuilder(const std::string& s) : field_27239_a(J_JsonNodeFactories::aJsonNumber(s))
{
}

J_JsonNode* J_JsonNumberNodeBuilder::buildNode() const
{
    return field_27239_a;
}

} // namespace RevisionEngine
