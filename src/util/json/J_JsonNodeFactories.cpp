#include "util/json/J_JsonNodeFactories.h"

#include "util/json/J_JsonArray.h"
#include "util/json/J_JsonConstants.h"
#include "util/json/J_JsonNumberNode.h"
#include "util/json/J_JsonObject.h"
#include "util/json/J_JsonStringNode.h"

#include <string>

namespace RevisionEngine
{

J_JsonNode* J_JsonNodeFactories::aJsonNull()
{
    return J_JsonConstants::nullNode;
}

J_JsonNode* J_JsonNodeFactories::aJsonTrue()
{
    return J_JsonConstants::trueNode;
}

J_JsonNode* J_JsonNodeFactories::aJsonFalse()
{
    return J_JsonConstants::falseNode;
}

J_JsonStringNode* J_JsonNodeFactories::aJsonString(const std::string& s)
{
    return new J_JsonStringNode(s);
}

J_JsonNode* J_JsonNodeFactories::aJsonNumber(const std::string& s)
{
    return new J_JsonNumberNode(s);
}

J_JsonRootNode* J_JsonNodeFactories::aJsonArray(const J_JsonNodeList& elements)
{
    return new J_JsonArray(elements);
}

J_JsonRootNode* J_JsonNodeFactories::aJsonObject(const J_JsonObjectNodeList& fields)
{
    return new J_JsonObject(fields);
}

} // namespace RevisionEngine
