#pragma once

#include <string>

namespace RevisionEngine
{

// Escapes a string for JSON output.
class J_JsonEscapedString
{
public:
    explicit J_JsonEscapedString(const std::string& s);

    std::string toString() const;

private:
    std::string escapedString;
};

} // namespace RevisionEngine
