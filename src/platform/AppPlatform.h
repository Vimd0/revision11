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

// Platform services: paths, dialogs, timing and app lifecycle.
class AppPlatform
{
public:
    static AppPlatform& get();

    virtual ~AppPlatform() = default;

    virtual const char* name() const = 0;

    bool isTouchscreen() const
    {
        return touchscreenOverrideSet ? touchscreenOverrideValue : nativeTouchscreen();
    }

    void setTouchscreenOverride(bool touchscreen)
    {
        touchscreenOverrideSet = true;
        touchscreenOverrideValue = touchscreen;
    }

    void clearTouchscreenOverride()
    {
        touchscreenOverrideSet = false;
        touchscreenOverrideValue = false;
    }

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

    virtual void vibrate(int) {}

    virtual void safeAreaInsets(int& left, int& top, int& right, int& bottom) const
    {
        left = top = right = bottom = 0;
    }

protected:
    virtual bool nativeTouchscreen() const = 0;

private:
    bool touchscreenOverrideSet = false;
    bool touchscreenOverrideValue = false;
};

std::filesystem::path appDataDir();

std::filesystem::path gameResourcesDir();

void showErrorDialog(const std::string& title, const std::string& message);

#if defined(__GNUC__)
__attribute__((format(printf, 1, 2)))
#endif
void logMessage(const char* format, ...);

#if !defined(NDEBUG)
#define REV11_DEBUG_LOGGING 1
#endif

#if defined(REV11_DEBUG_LOGGING)
#if defined(__GNUC__)
__attribute__((format(printf, 1, 2)))
#endif
void logDebug(const char* format, ...);
#define REV11_LOG_DEBUG(...) ::RevisionEngine::platform::logDebug(__VA_ARGS__)
#else
#define REV11_LOG_DEBUG(...) ((void)0)
#endif

void setTextInputActive(bool active, bool panWindow = true);

std::filesystem::path showOpenFileDialog(const std::string& title, const std::string& filterDescription, const std::string& filterPatterns);

void openFolder(const std::string& path);

} // namespace RevisionEngine::platform
