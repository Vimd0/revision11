#pragma once

#include "util/json/J_NodeContainer.h"

namespace RevisionEngine
{

class J_JsonListenerToJdomAdapter;
class J_JsonObjectNodeBuilder;

// Stores the fields of a JSON object.
class J_ObjectNodeContainer : public J_NodeContainer
{
public:
    J_ObjectNodeContainer(J_JsonListenerToJdomAdapter* j_jsonlistenertojdomadapter, J_JsonObjectNodeBuilder* j_jsonobjectnodebuilder);

    void addNode(J_JsonNodeBuilder* j_jsonnodebuilder) override;
    void addField(J_JsonFieldBuilder* j_jsonfieldbuilder) override;

    J_JsonObjectNodeBuilder* nodeBuilder;
    J_JsonListenerToJdomAdapter* listenerToJdomAdapter;
};

} // namespace RevisionEngine
