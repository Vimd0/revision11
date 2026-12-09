#pragma once

#include <string>

namespace RevisionEngine
{

// One registered sound or music file.
class SoundPoolEntry
{
public:
    std::string soundName;
    const void* soundUrl;
    int dimension;
    bool custom;

    SoundPoolEntry(const std::string& s, const void* url, int dim = 0, bool isCustom = false)
    {
        soundName = s;
        soundUrl = url;
        dimension = dim;
        custom = isCustom;
    }
};

} // namespace RevisionEngine
