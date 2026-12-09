#pragma once

#include "util/json/J_NodeContainer.h"

namespace RevisionEngine
{

class J_JsonFieldBuilder;
class J_JsonListenerToJdomAdapter;

// Stores one named field while a JSON object is built.
class J_FieldNodeContainer : public J_NodeContainer
{
public:
    J_FieldNodeContainer(J_JsonListenerToJdomAdapter* j_jsonlistenertojdomadapter, J_JsonFieldBuilder* j_jsonfieldbuilder);

    void addNode(J_JsonNodeBuilder* j_jsonnodebuilder) override;
    void addField(J_JsonFieldBuilder* j_jsonfieldbuilder) override;

    J_JsonFieldBuilder* fieldBuilder;
    J_JsonListenerToJdomAdapter* listenerToJdomAdapter;
};

} // namespace RevisionEngine
