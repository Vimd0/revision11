#pragma once

#include "util/json/J_JsonNode.h"

#include <string>

namespace RevisionEngine
{

class J_JsonRootNode;
class J_JsonStringNode;

// Factory for primitive JSON nodes and builders.
class J_JsonNodeFactories
{
public:
    static J_JsonNode* aJsonNull();
    static J_JsonNode* aJsonTrue();
    static J_JsonNode* aJsonFalse();
    static J_JsonStringNode* aJsonString(const std::string& s);
    static J_JsonNode* aJsonNumber(const std::string& s);
    static J_JsonRootNode* aJsonArray(const J_JsonNodeList& elements);
    static J_JsonRootNode* aJsonObject(const J_JsonObjectNodeList& fields);

private:
    J_JsonNodeFactories() = delete;
};

} // namespace RevisionEngine
