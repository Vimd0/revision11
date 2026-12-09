#pragma once

#include <exception>
#include <string>

namespace RevisionEngine
{

class UnexpectedThrowable
{
public:
    const std::string description;
    const std::exception* exception;

    UnexpectedThrowable(const std::string& s, const std::exception* throwable) : description(s), exception(throwable)
    {
    }
};

} // namespace RevisionEngine
