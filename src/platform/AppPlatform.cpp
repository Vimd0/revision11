#include "platform/AppPlatform.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <system_error>
#include <vector>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <commdlg.h>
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
    bool isTouchscreen() const override { return false; }
};

class TouchscreenAppPlatform final : public AppPlatform
{
public:
    const char* name() const override { return "touchscreen"; }
    bool isTouchscreen() const override { return true; }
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
#if defined(_WIN32)
    MessageBoxA(nullptr, message.c_str(), title.c_str(), MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TASKMODAL);
#else
    std::fprintf(stderr, "=== %s ===\n%s\n", title.c_str(), message.c_str());
    std::fflush(stderr);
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
#else
    (void)title;
    (void)filterDescription;
    (void)filterPatterns;
    return {};
#endif
}

} // namespace RevisionEngine::platform
