#pragma once

#include "util/json/J_JsonFormatter.h"

#include <string>

namespace RevisionEngine
{

class J_JsonNode;

// Writes a JSON tree without whitespace.
class J_CompactJsonFormatter : public J_JsonFormatter
{
public:
    std::string format(J_JsonRootNode* j_jsonrootnode) override;

private:
    void formatJsonNode(J_JsonNode* j_jsonnode, std::string& writer);
};

} // namespace RevisionEngine
