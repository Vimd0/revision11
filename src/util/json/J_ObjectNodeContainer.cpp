#include "util/json/J_ObjectNodeContainer.h"

#include "util/json/J_JsonObjectNodeBuilder.h"

#include <stdexcept>

namespace RevisionEngine
{

J_ObjectNodeContainer::J_ObjectNodeContainer(J_JsonListenerToJdomAdapter* j_jsonlistenertojdomadapter, J_JsonObjectNodeBuilder* j_jsonobjectnodebuilder) : nodeBuilder(j_jsonobjectnodebuilder), listenerToJdomAdapter(j_jsonlistenertojdomadapter)
{
}

void J_ObjectNodeContainer::addNode(J_JsonNodeBuilder*)
{
    throw std::runtime_error("Coding failure in Argo:  Attempt to add a node to an object.");
}

void J_ObjectNodeContainer::addField(J_JsonFieldBuilder* j_jsonfieldbuilder)
{
    nodeBuilder->withFieldBuilder(j_jsonfieldbuilder);
}

} // namespace RevisionEngine
