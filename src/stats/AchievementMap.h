#pragma once

#include <map>
#include <string>

namespace RevisionEngine
{

class AchievementMap
{
public:
    static AchievementMap* instance;

    static std::string getGuid(int i);

    AchievementMap();

private:
    std::map<int, std::string> guidMap;
};

} // namespace RevisionEngine
