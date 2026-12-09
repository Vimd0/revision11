#pragma once

#include <stdexcept>
#include <string>

namespace RevisionEngine
{

// Thrown when a JSON selector does not match a value.
class J_JsonNodeDoesNotMatchJsonNodeSelectorException : public std::invalid_argument
{
public:
    explicit J_JsonNodeDoesNotMatchJsonNodeSelectorException(const std::string& s) : std::invalid_argument(s)
    {
    }
};

} // namespace RevisionEngine
