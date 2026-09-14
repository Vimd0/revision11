#include "common/J_JsonStringNodeBuilder.h"

#include "common/J_JsonNodeFactories.h"
#include "common/J_JsonStringNode.h"

namespace RevisionEngine
{

J_JsonStringNodeBuilder::J_JsonStringNodeBuilder(const std::string& s) : field_27244_a(s)
{
}

J_JsonStringNode* J_JsonStringNodeBuilder::func_27243_a()
{
    return J_JsonNodeFactories::aJsonString(field_27244_a);
}

J_JsonNode* J_JsonStringNodeBuilder::buildNode() const
{
    return const_cast<J_JsonStringNodeBuilder*>(this)->func_27243_a();
}

} // namespace RevisionEngine
