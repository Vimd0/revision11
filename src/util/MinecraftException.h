#pragma once

#include <stdexcept>
#include <string>

namespace RevisionEngine
{

// Runtime error that carries a player-facing message.
class MinecraftException : public std::runtime_error
{
public:
    explicit MinecraftException(const std::string& s) : std::runtime_error(s)
    {
    }
};

} // namespace RevisionEngine
