#pragma once

#include <filesystem>
#include <regex>
#include <string>

#include "util/Empty2.h"

namespace RevisionEngine
{

// Matches the two-character chunk folder names.
class ChunkFolderPattern
{
public:
    inline static const std::regex folderRegexPattern = std::regex("[0-9a-z]|([0-9a-z][0-9a-z])");

    ChunkFolderPattern()
    {
    }

    bool accept(const std::filesystem::path& file)
    {
        if (std::filesystem::is_directory(file))
        {
            std::string name = file.filename().string();
            return std::regex_match(name, folderRegexPattern);
        }
        else
        {
            return false;
        }
    }

    ChunkFolderPattern(Empty2*) : ChunkFolderPattern()
    {
    }
};

} // namespace RevisionEngine
