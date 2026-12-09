#include "util/json/J_FieldNodeContainer.h"

#include "util/json/J_JsonFieldBuilder.h"

#include <stdexcept>

namespace RevisionEngine
{

J_FieldNodeContainer::J_FieldNodeContainer(J_JsonListenerToJdomAdapter* j_jsonlistenertojdomadapter, J_JsonFieldBuilder* j_jsonfieldbuilder) : fieldBuilder(j_jsonfieldbuilder), listenerToJdomAdapter(j_jsonlistenertojdomadapter)
{
}

void J_FieldNodeContainer::addNode(J_JsonNodeBuilder* j_jsonnodebuilder)
{
    fieldBuilder->withValue(j_jsonnodebuilder);
}

void J_FieldNodeContainer::addField(J_JsonFieldBuilder*)
{
    throw std::runtime_error("Coding failure in Argo:  Attempt to add a field to a field.");
}

} // namespace RevisionEngine
