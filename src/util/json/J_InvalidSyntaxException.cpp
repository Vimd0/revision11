#include "util/json/J_InvalidSyntaxException.h"

#include "util/json/J_ThingWithPosition.h"

#include <string>

namespace RevisionEngine
{

J_InvalidSyntaxException::J_InvalidSyntaxException(const std::string& s, const J_ThingWithPosition& j_thingwithposition) : message("At line " + std::to_string(j_thingwithposition.getRow()) + ", column " + std::to_string(j_thingwithposition.getColumn()) + ":  " + s)
{
}

J_InvalidSyntaxException::J_InvalidSyntaxException(const std::string& s, const std::exception&, const J_ThingWithPosition& j_thingwithposition) : message("At line " + std::to_string(j_thingwithposition.getRow()) + ", column " + std::to_string(j_thingwithposition.getColumn()) + ":  " + s)
{
}

const char* J_InvalidSyntaxException::what() const noexcept {
    return message.c_str();
}

} // namespace RevisionEngine
