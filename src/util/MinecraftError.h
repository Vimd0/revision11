#pragma once

#include <exception>

namespace RevisionEngine
{

// Fatal error type for unrecoverable client failures.
class MinecraftError : public std::exception
{
public:
    MinecraftError() : std::exception()
    {
    }
};

} // namespace RevisionEngine
