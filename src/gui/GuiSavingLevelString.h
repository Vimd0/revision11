#pragma once

#include <string>

namespace RevisionEngine
{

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
