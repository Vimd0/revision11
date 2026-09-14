#pragma once

#include <string>

namespace RevisionEngine
{

class SoundPoolEntry
{
public:
    std::string soundName;
    const void* soundUrl;

    SoundPoolEntry(const std::string& s, const void* url)
    {
        soundName = s;
        soundUrl = url;
    }
};

} // namespace RevisionEngine
