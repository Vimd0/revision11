#include "util/json/J_ArrayNodeContainer.h"

#include "util/json/J_JsonArrayNodeBuilder.h"

#include <stdexcept>

namespace RevisionEngine
{

J_ArrayNodeContainer::J_ArrayNodeContainer(J_JsonListenerToJdomAdapter* j_jsonlistenertojdomadapter, J_JsonArrayNodeBuilder* j_jsonarraynodebuilder) : nodeBuilder(j_jsonarraynodebuilder), listenerToJdomAdapter(j_jsonlistenertojdomadapter)
{
}

void J_ArrayNodeContainer::addNode(J_JsonNodeBuilder* j_jsonnodebuilder)
{
    nodeBuilder->withElement(j_jsonnodebuilder);
}

void J_ArrayNodeContainer::addField(J_JsonFieldBuilder*)
{
    throw std::runtime_error("Coding failure in Argo:  Attempt to add a field to an array.");
}

} // namespace RevisionEngine
