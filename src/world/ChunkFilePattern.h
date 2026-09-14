#pragma once

#include <filesystem>
#include <regex>
#include <string>

#include "common/Empty2.h"

namespace RevisionEngine
{

class ChunkFilePattern
{
public:
    inline static const std::regex dataFilenamePattern = std::regex("c\\.(-?[0-9a-z]+)\\.(-?[0-9a-z]+)\\.dat");

    ChunkFilePattern()
    {
    }

    bool accept(const std::filesystem::path&, const std::string& s)
    {
        return std::regex_match(s, dataFilenamePattern);
    }

    ChunkFilePattern(Empty2*) : ChunkFilePattern()
    {
    }
};

} // namespace RevisionEngine
