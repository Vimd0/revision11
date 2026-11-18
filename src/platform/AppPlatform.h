#pragma once

#include <filesystem>
#include <string>

namespace RevisionEngine::platform
{

enum class InputMode
{
    Desktop,
    Touchscreen
};

class AppPlatform
{
public:
    static AppPlatform& get();

    virtual ~AppPlatform() = default;

    virtual const char* name() const = 0;
    virtual bool isTouchscreen() const = 0;

    InputMode inputMode(bool touchscreenSetting) const
    {
        return isTouchscreen() || touchscreenSetting ? InputMode::Touchscreen : InputMode::Desktop;
    }

    bool usesTouchscreen(bool touchscreenSetting) const
    {
        return inputMode(touchscreenSetting) == InputMode::Touchscreen;
    }

    bool usesMouseLook(bool touchscreenSetting) const
    {
        return inputMode(touchscreenSetting) == InputMode::Desktop;
    }

    bool capturesMouse(bool touchscreenSetting) const
    {
        return usesMouseLook(touchscreenSetting);
    }

    bool recentersMouse(bool touchscreenSetting) const
    {
        return usesMouseLook(touchscreenSetting);
    }
};

std::filesystem::path appDataDir();

std::filesystem::path gameResourcesDir();

void showErrorDialog(const std::string& title, const std::string& message);

std::filesystem::path showOpenFileDialog(const std::string& title, const std::string& filterDescription, const std::string& filterPatterns);

} // namespace RevisionEngine::platform
