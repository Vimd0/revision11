#pragma once

#include <exception>
#include <string>

namespace RevisionEngine
{

class J_ThingWithPosition;

// Thrown when JSON text is malformed.
class J_InvalidSyntaxException : public std::exception
{
public:
    J_InvalidSyntaxException(const std::string& s, const J_ThingWithPosition& j_thingwithposition);
    J_InvalidSyntaxException(const std::string& s, const std::exception& throwable, const J_ThingWithPosition& j_thingwithposition);

    const char* what() const noexcept override;

private:
    const std::string message;
};

} // namespace RevisionEngine
