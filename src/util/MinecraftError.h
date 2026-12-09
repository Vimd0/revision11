#pragma once

#include <exception>

namespace RevisionEngine
{

class MinecraftError : public std::exception
{
public:
    MinecraftError() : std::exception()
    {
    }
};

} // namespace RevisionEngine
