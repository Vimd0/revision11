#pragma once

#include <stdexcept>
#include <string>

namespace RevisionEngine
{

class MinecraftException : public std::runtime_error
{
public:
    explicit MinecraftException(const std::string& s) : std::runtime_error(s)
    {
    }
};

} // namespace RevisionEngine
