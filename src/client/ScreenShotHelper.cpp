#include "client/ScreenShotHelper.h"

#include "platform/GLTypes.h"

#include <chrono>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <string>
#include <vector>

// GL 1.1 declarations (resolved via opengl32.lib at link time).
#ifdef __cplusplus
extern "C" {
#endif
void GLBCALL glPixelStorei(unsigned int pname, int param);
void GLBCALL glReadPixels(int x, int y, int width, int height, unsigned int format, unsigned int type, void* pixels);
#ifdef __cplusplus
}
#endif

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb/stb_image_write.h>

namespace fs = std::filesystem;

namespace RevisionEngine
{

namespace
{
std::filesystem::path uniqueScreenshotPath(const std::filesystem::path& screenshotsDir, const std::string& prefix)
{
    auto now = std::chrono::system_clock::now();
    std::time_t now_t = std::chrono::system_clock::to_time_t(now);
    struct tm tmBuf;
#ifdef _WIN32
    localtime_s(&tmBuf, &now_t);
#else
    localtime_r(&now_t, &tmBuf);
#endif

    char timestamp[64];
    std::strftime(timestamp, sizeof(timestamp), "%Y-%m-%d_%H.%M.%S", &tmBuf);

    for (int k = 1;; k++)
    {
        std::string name = prefix + std::string(timestamp);
        if (k != 1)
        {
            name += "_" + std::to_string(k);
        }
        name += ".png";
        const std::filesystem::path filePath = screenshotsDir / name;
        if (!std::filesystem::exists(filePath))
        {
            return filePath;
        }
    }
}
} // namespace

std::string ScreenShotHelper::saveScreenshot(const std::string& minecraftDir, int displayWidth, int displayHeight)
{
    try
    {
        fs::path screenshotsDir = fs::path(minecraftDir) / "screenshots";
        fs::create_directories(screenshotsDir);

        std::vector<unsigned char> pixelData(displayWidth * displayHeight * 3);

        // GL_PACK_ALIGNMENT = 1 (0x0D05 = 3333)
        glPixelStorei(0x0D05, 1);
        // GL_UNPACK_ALIGNMENT = 1 (0x0D01 = 3317)
        glPixelStorei(0x0D01, 1);

        // GL_RGB = 0x1907 (6407), GL_UNSIGNED_BYTE = 0x1401 (5121)
        glReadPixels(0, 0, displayWidth, displayHeight, 0x1907, 0x1401, pixelData.data());

        const fs::path filePath = uniqueScreenshotPath(screenshotsDir, "");

        // Flip vertically and convert to interleaved RGB for stb_image_write.
        // GL reads from bottom-left; image files expect top-left origin.
        std::vector<unsigned char> rgb(displayWidth * displayHeight * 3);
        for (int y = 0; y < displayHeight; y++)
        {
            const unsigned char* srcRow = pixelData.data() + (displayHeight - y - 1) * displayWidth * 3;
            unsigned char* dstRow = rgb.data() + y * displayWidth * 3;
            std::memcpy(dstRow, srcRow, displayWidth * 3);
        }

        int result = stbi_write_png(filePath.string().c_str(), displayWidth, displayHeight, 3, rgb.data(), displayWidth * 3);
        if (result != 0)
        {
            return "Saved screenshot as " + filePath.filename().string();
        }
        else
        {
            return "Failed to save screenshot (stbi_write_png returned 0)";
        }
    }
    catch (const std::exception& e)
    {
        return std::string("Failed to save: ") + e.what();
    }
}

std::string ScreenShotHelper::savePanorama(const std::string& minecraftDir, const unsigned char* rgb, int width, int height)
{
    if (rgb == nullptr || width <= 0 || height <= 0)
    {
        return "Failed to save panorama (no pixels)";
    }
    try
    {
        fs::path screenshotsDir = fs::path(minecraftDir) / "screenshots";
        fs::create_directories(screenshotsDir);
        const fs::path filePath = uniqueScreenshotPath(screenshotsDir, "panorama_");

        if (stbi_write_png(filePath.string().c_str(), width, height, 3, rgb, width * 3) != 0)
        {
            return "Saved " + std::to_string(width) + "x" + std::to_string(height) + " panorama as " + filePath.filename().string();
        }
        return "Failed to save panorama (stbi_write_png returned 0)";
    }
    catch (const std::exception& e)
    {
        return std::string("Failed to save panorama: ") + e.what();
    }
}

} // namespace RevisionEngine

