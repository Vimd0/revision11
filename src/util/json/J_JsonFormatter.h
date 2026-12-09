#pragma once

#include <string>

namespace RevisionEngine
{

class J_JsonRootNode;

// Writes a JSON tree as a single output string.
class J_JsonFormatter
{
public:
    virtual ~J_JsonFormatter() = default;

    virtual std::string format(J_JsonRootNode* j_jsonrootnode) = 0;
};

} // namespace RevisionEngine
