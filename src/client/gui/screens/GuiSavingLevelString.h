#pragma once

#include <string>

namespace RevisionEngine
{

// A progress message with a minimum display time.
class GuiSavingLevelString
{
public:
    std::string name;
    int responseTime;

    GuiSavingLevelString(const std::string& s) : name(s), responseTime(0)
    {
    }
};

} // namespace RevisionEngine
