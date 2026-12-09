#pragma once

#include "util/json/J_JsonListener.h"

#include <vector>

namespace RevisionEngine
{

class J_JsonNodeBuilder;
class J_JsonRootNode;
class J_NodeContainer;

// Builds a DOM tree from parser events.
class J_JsonListenerToJdomAdapter : public J_JsonListener
{
public:
    J_JsonRootNode* getDocument();

    void startDocument() override;
    void endDocument() override;
    void startArray() override;
    void endArray() override;
    void startObject() override;
    void endObject() override;
    void startField(const std::string& s) override;
    void endField() override;
    void stringValue(const std::string& s) override;
    void numberValue(const std::string& s) override;
    void trueValue() override;
    void falseValue() override;
    void nullValue() override;

private:
    std::vector<J_NodeContainer*> stack;
    J_JsonNodeBuilder* root = nullptr;

    void addRootNode(J_JsonNodeBuilder* j_jsonnodebuilder);
    void addValue(J_JsonNodeBuilder* j_jsonnodebuilder);
};

} // namespace RevisionEngine
