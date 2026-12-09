#pragma once

#include <string>
#include <vector>

namespace RevisionEngine
{

// Translates language keys to the active locale.
class StatCollector
{
public:
    static std::string translateToLocal(const std::string& key);
    static std::string translateToLocalFormatted(const std::string& key, const std::vector<std::string>& args);
    static bool canTranslate(const std::string& key);
};

} // namespace RevisionEngine
