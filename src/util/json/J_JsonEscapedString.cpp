#include "util/json/J_JsonEscapedString.h"

#include <string>

namespace RevisionEngine
{

J_JsonEscapedString::J_JsonEscapedString(const std::string& s)
{
    for (char c : s)
    {
        switch (c)
        {
            case '\\':
                escapedString += "\\\\";
                break;
            case '"':
                escapedString += "\\\"";
                break;
            case '\b':
                escapedString += "\\b";
                break;
            case '\f':
                escapedString += "\\f";
                break;
            case '\n':
                escapedString += "\\n";
                break;
            case '\r':
                escapedString += "\\r";
                break;
            case '\t':
                escapedString += "\\t";
                break;
            default:
                escapedString += c;
                break;
        }
    }
}

std::string J_JsonEscapedString::toString() const
{
    return escapedString;
}

} // namespace RevisionEngine
