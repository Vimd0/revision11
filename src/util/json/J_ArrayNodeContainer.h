#pragma once

#include "util/json/J_NodeContainer.h"

namespace RevisionEngine
{

class J_JsonArrayNodeBuilder;
class J_JsonListenerToJdomAdapter;

// Stores the elements of a JSON array while it is built.
class J_ArrayNodeContainer : public J_NodeContainer
{
public:
    J_ArrayNodeContainer(J_JsonListenerToJdomAdapter* j_jsonlistenertojdomadapter, J_JsonArrayNodeBuilder* j_jsonarraynodebuilder);

    void addNode(J_JsonNodeBuilder* j_jsonnodebuilder) override;
    void addField(J_JsonFieldBuilder* j_jsonfieldbuilder) override;

    J_JsonArrayNodeBuilder* nodeBuilder;
    J_JsonListenerToJdomAdapter* listenerToJdomAdapter;
};

} // namespace RevisionEngine
