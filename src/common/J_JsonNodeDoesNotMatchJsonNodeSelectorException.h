#pragma once

#include <stdexcept>
#include <string>

namespace RevisionEngine
{

class J_JsonNodeDoesNotMatchJsonNodeSelectorException : public std::invalid_argument
{
public:
    explicit J_JsonNodeDoesNotMatchJsonNodeSelectorException(const std::string& s) : std::invalid_argument(s)
    {
    }
};

} // namespace RevisionEngine
