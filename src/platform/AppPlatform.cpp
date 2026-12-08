#include "platform/AppPlatform.h"

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <system_error>
#include <vector>

#if defined(__ANDROID__)
#include <fstream>
#include <mutex>
#endif

#if defined(__ANDROID__)
#include <SDL2/SDL_keyboard.h>
#include <SDL2/SDL_system.h>
#include <SDL2/SDL_video.h>
#include <android/log.h>

#include "AndroidNative.h"
#endif

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commdlg.h>
#include <shellapi.h>
#include <shlobj.h>
#if defined(_MSC_VER)
#pragma comment(lib, "Comdlg32.lib")
#endif
#endif

namespace RevisionEngine::platform
{

namespace
{

class DesktopAppPlatform final : public AppPlatform
{
public:
    const char* name() const override { return "desktop"; }

protected:
    bool nativeTouchscreen() const override { return false; }
};

class TouchscreenAppPlatform final : public AppPlatform
{
public:
    const char* name() const override { return "touchscreen"; }

    void vibrate(int milliseconds) override
    {
#if defined(__ANDROID__)
        android::vibrate(milliseconds);
#else
        (void)milliseconds;
#endif
    }

    void safeAreaInsets(int& left, int& top, int& right, int& bottom) const override
    {
#if defined(__ANDROID__)
        android::safeAreaInsets(left, top, right, bottom);
#else
        left = top = right = bottom = 0;
#endif
    }

protected:
    bool nativeTouchscreen() const override { return true; }
};

} // namespace

AppPlatform& AppPlatform::get()
{
#if defined(__ANDROID__) || defined(__IOS__)
    static TouchscreenAppPlatform platform;
#else
    static DesktopAppPlatform platform;
#endif
    return platform;
}

std::filesystem::path appDataDir()
{
#if defined(__ANDROID__)
    // App-specific external storage for game data.
    std::filesystem::path dir = android::externalFilesDir();
    if (dir.empty())
    {
        dir = android::internalFilesDir();
    }
    if (!dir.empty())
    {
        std::error_code ec;
        std::filesystem::create_directories(dir, ec);
    }
    return dir;
#else
    std::filesystem::path base;
#if defined(_WIN32)
    wchar_t appDataPath[MAX_PATH];
    if (SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, SHGFP_TYPE_CURRENT, appDataPath) == S_OK)
    {
        base = appDataPath;
    }
    else
    {
        base = std::filesystem::temp_directory_path();
    }
#elif defined(__APPLE__)
    const char* home = std::getenv("HOME");
    if (home != nullptr && home[0] != '\0')
    {
        base = std::filesystem::path(home) / "Library" / "Application Support";
    }
    else
    {
        base = std::filesystem::temp_directory_path();
    }
#else
    if (const char* xdg = std::getenv("XDG_DATA_HOME"))
    {
        if (xdg[0] != '\0')
        {
            base = xdg;
        }
    }
    if (base.empty())
    {
        if (const char* home = std::getenv("HOME"))
        {
            if (home[0] != '\0')
            {
                base = std::filesystem::path(home) / ".local" / "share";
            }
        }
    }
    if (base.empty())
    {
        base = std::filesystem::temp_directory_path();
    }
#endif
    const std::filesystem::path dir = base / "Revision11";
    std::error_code ec;
    std::filesystem::create_directories(dir, ec);
    return dir;
#endif
}

std::filesystem::path gameResourcesDir()
{
    // NOTE: intentionally not created. The game assets folder is provided by the
    // player (see the "Grabbing Assets" steps) — the game must never create it,
    // otherwise a missing folder would silently pass the startup existence check.
    return appDataDir() / "resource";
}

void showErrorDialog(const std::string& title, const std::string& message)
{
#if defined(__ANDROID__)
    android::showFatalDialogBlocking(title, message);
#elif defined(_WIN32)
    MessageBoxA(nullptr, message.c_str(), title.c_str(), MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TASKMODAL);
#else
    std::fprintf(stderr, "=== %s ===\n%s\n", title.c_str(), message.c_str());
    std::fflush(stderr);
#endif
}

#if defined(__ANDROID__)
namespace
{

std::mutex logFileMutex;
bool logFileStarted = false;
std::size_t logFileBytes = 0;
constexpr std::size_t kLogFileLimit = 2u * 1024u * 1024u;

void writeLogFile(const char* text)
{
    std::lock_guard<std::mutex> lock(logFileMutex);
    const std::filesystem::path path = appDataDir() / "revision11.log";
    std::error_code ec;
    if (!logFileStarted)
    {
        logFileStarted = true;
        std::filesystem::remove(path, ec);
        logFileBytes = 0;
    }
    const std::size_t length = std::strlen(text);
    std::ofstream out(path, std::ios::binary | std::ios::app);
    if (!out)
    {
        return;
    }
    if (logFileBytes + length > kLogFileLimit)
    {
        out.close();
        std::filesystem::remove(path, ec);
        logFileBytes = 0;
        out.open(path, std::ios::binary | std::ios::app);
        if (!out)
        {
            return;
        }
    }
    out.write(text, static_cast<std::streamsize>(length));
    logFileBytes += length;
}

} // namespace
#endif

namespace
{

void writeLogMessage(const char* format, va_list args)
{
    char buffer[1024];
    std::vsnprintf(buffer, sizeof(buffer), format, args);
#if defined(__ANDROID__)
    // Logcat plus the crash-diagnostics file.
    __android_log_print(ANDROID_LOG_INFO, "Revision11", "%s", buffer);
    writeLogFile(buffer);
#else
    std::fprintf(stderr, "%s", buffer);
#endif
}

} // namespace

void logMessage(const char* format, ...)
{
    if (format == nullptr)
    {
        return;
    }
    va_list args;
    va_start(args, format);
    writeLogMessage(format, args);
    va_end(args);
}

#if defined(REV11_DEBUG_LOGGING)
void logDebug(const char* format, ...)
{
    if (format == nullptr)
    {
        return;
    }
    va_list args;
    va_start(args, format);
    writeLogMessage(format, args);
    va_end(args);
}
#endif

void setTextInputActive(bool active, bool panWindow)
{
#if defined(__ANDROID__)
    if (active)
    {
        android::setKeyboardPan(panWindow);
        int displayWidth = 720;
        int displayHeight = 1280;
        SDL_Rect bounds;
        if (SDL_GetDisplayBounds(0, &bounds) == 0)
        {
            displayWidth = bounds.w;
            displayHeight = bounds.h;
        }
        SDL_Rect rect = {0, displayHeight - 1, displayWidth, 1};
        SDL_SetTextInputRect(&rect);
        SDL_StartTextInput();
    }
    else
    {
        // Hide the IME while the window still owns a usable token.
        android::hideKeyboard();
        SDL_StopTextInput();
        android::setKeyboardPan(false);
    }
#else
    (void)active;
    (void)panWindow;
#endif
}

std::filesystem::path showOpenFileDialog(const std::string& title, const std::string& filterDescription, const std::string& filterPatterns)
{
#if defined(_WIN32)
    auto toWide = [](const std::string& utf8)
    {
        if (utf8.empty())
        {
            return std::wstring();
        }
        const int length = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), static_cast<int>(utf8.size()), nullptr, 0);
        std::wstring wide(static_cast<std::size_t>(length), L'\0');
        MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), static_cast<int>(utf8.size()), &wide[0], length);
        return wide;
    };

    // Win32 filter string: "description\0pattern\0\0".
    std::wstring filter = toWide(filterDescription);
    filter.push_back(L'\0');
    filter += toWide(filterPatterns);
    filter.push_back(L'\0');
    filter.push_back(L'\0');

    const std::wstring wideTitle = toWide(title);
    std::vector<wchar_t> filename(32768, L'\0');

    OPENFILENAMEW ofn;
    std::memset(&ofn, 0, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = nullptr;
    ofn.lpstrFilter = filter.c_str();
    ofn.lpstrFile = filename.data();
    ofn.nMaxFile = static_cast<DWORD>(filename.size());
    ofn.lpstrTitle = wideTitle.empty() ? nullptr : wideTitle.c_str();
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;

    if (GetOpenFileNameW(&ofn) == FALSE)
    {
        return {};
    }
    return std::filesystem::path(filename.data());
#elif defined(__ANDROID__)
    (void)filterDescription;
    (void)filterPatterns;
    return android::pickFile(title);
#else
    (void)title;
    (void)filterDescription;
    (void)filterPatterns;
    return {};
#endif
}

void openFolder(const std::string& path)
{
#if defined(__ANDROID__)
    android::openFolder(path);
#elif defined(_WIN32)
    ShellExecuteA(nullptr, "open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#else
    (void)path;
#endif
}

void setTextInputRect(int x, int y, int width, int height)
{
#if defined(__ANDROID__)
    SDL_Rect rect = {x, y, width, height};
    SDL_SetTextInputRect(&rect);
#else
    (void)x;
    (void)y;
    (void)width;
    (void)height;
#endif
}

} // namespace RevisionEngine::platform
