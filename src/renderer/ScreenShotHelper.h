#pragma once

#include <string>

namespace RevisionEngine
{

class ScreenShotHelper
{
public:
    static std::string saveScreenshot(const std::string& minecraftDir, int displayWidth, int displayHeight);
    static std::string savePanorama(const std::string& minecraftDir, const unsigned char* rgb, int width, int height);
};

} // namespace RevisionEngine
