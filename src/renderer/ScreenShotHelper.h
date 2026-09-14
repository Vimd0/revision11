#pragma once

#include <string>

namespace RevisionEngine
{

class ScreenShotHelper
{
public:
    static std::string saveScreenshot(const std::string& minecraftDir, int displayWidth, int displayHeight);
};

} // namespace RevisionEngine
