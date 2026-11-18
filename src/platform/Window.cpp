#include "Window.h"

#include "common/ImageData.h"
#include "common/StringTranslate.h"
#include "util/Utf8.h"

#include <GL/glew.h>

#include <algorithm>
#include <cmath>
#include <cstdio>

#ifdef _WIN32
#include <SDL2/SDL_syswm.h>
#include <windows.h>
// Not declared by every winuser.h baseline; it is the 22px taskbar slot.
#ifndef ICON_SMALL2
#define ICON_SMALL2 2
#endif
// Not in every winuser.h baseline either; the 22px shell slot.
#ifndef SM_CXSMICON2
#define SM_CXSMICON2 49
#endif
#endif

namespace RevisionEngine::platform
{

Window::Window() : window(nullptr), glContext(nullptr), width(0), height(0), closed(false), focused(false), fullscreen(false), mouseCaptured(false), windowedWidth(0), windowedHeight(0), keys(), mouseButtons(), mouseX(0), mouseY(0), mouseDX(0), mouseDY(0), mouseDWheel(0), lastEvent()
{
}

Window::~Window()
{
    destroy();
}

bool Window::init(int initWidth, int initHeight, const std::string& title)
{
    // Touch events are routed by the game itself. Leaving SDL's mouse
    // emulation enabled would deliver the same finger twice: once as a
    // finger and once as a synthetic mouse button.
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_TIMER) != 0)
    {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return false;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    width = initWidth;
    height = initHeight;
    windowedWidth = initWidth;
    windowedHeight = initHeight;

    window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (window == nullptr)
    {
        std::fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return false;
    }

    glContext = SDL_GL_CreateContext(window);
    if (glContext == nullptr)
    {
        std::fprintf(stderr, "SDL_GL_CreateContext failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        window = nullptr;
        SDL_Quit();
        return false;
    }

    SDL_GL_SetSwapInterval(1);

    // Enable SDL2 text input events (SDL_TEXTINPUT). Without this, the game
    // cannot receive typed characters accounting for keyboard layout, shift,
    // and caps lock.
    SDL_StartTextInput();

    const GLenum err = glewInit();
    if (err != GLEW_OK)
    {
        std::fprintf(stderr, "glewInit failed: %s\n", reinterpret_cast<const char*>(glewGetErrorString(err)));
        destroy();
        return false;
    }

    // Window/taskbar icon from resource/icon.png. The executable itself
    // carries the .ico version via the resource file; this sets the live
    // window icon (SDL copies the pixels, so the surface can be freed after).
    {
        const std::string iconPath = RevisionEngine::StringTranslate::resourcePath("icon.png");
        std::string data;
        if (std::FILE* f = std::fopen(iconPath.c_str(), "rb"); f != nullptr)
        {
            std::fseek(f, 0, SEEK_END);
            const long len = std::ftell(f);
            std::fseek(f, 0, SEEK_SET);
            data.resize(static_cast<std::size_t>(len));
            if (!data.empty())
            {
                std::fread(&data[0], 1, data.size(), f);
            }
            std::fclose(f);
        }
        std::shared_ptr<RevisionEngine::ImageData> icon = RevisionEngine::ImageData::load(reinterpret_cast<const unsigned char*>(data.data()), data.size());
        if (icon != nullptr && icon->width > 0 && icon->height > 0)
        {
            // ImageData stores 0xAARRGGBB native-endian ints (little-endian
            // byte order: B, G, R, A).
            SDL_Surface* surf = SDL_CreateRGBSurfaceFrom(reinterpret_cast<void*>(icon->argb.data()), icon->width, icon->height, 32, icon->width * 4, 0x00ff0000, 0x0000ff00, 0x000000ff, 0xff000000);
            if (surf != nullptr)
            {
                SDL_SetWindowIcon(window, surf);
                SDL_FreeSurface(surf);
            }
        }
    }

    return true;
}

bool Window::initHeadless(int initWidth, int initHeight, const std::string& title)
{
    SDL_SetHint(SDL_HINT_VIDEODRIVER, "dummy");
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_TIMER) != 0)
    {
        std::fprintf(stderr, "SDL_Init (headless) failed: %s\n", SDL_GetError());
        return false;
    }

    width = initWidth;
    height = initHeight;
    windowedWidth = initWidth;
    windowedHeight = initHeight;
    focused = true;

    window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_HIDDEN);
    if (window == nullptr)
    {
        std::fprintf(stderr, "SDL_CreateWindow (headless) failed: %s\n", SDL_GetError());
        SDL_Quit();
        return false;
    }
    return true;
}

void Window::destroy()
{
    if (glContext != nullptr)
    {
        SDL_GL_DeleteContext(glContext);
        glContext = nullptr;
    }
    if (window != nullptr)
    {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
    // Release anything setIconFromResource loaded, after the window that was still using it is gone.
#ifdef _WIN32
    for (int i = 0; i < 3; ++i)
    {
        if (ownedIcons[i] != nullptr)
        {
            DestroyIcon(static_cast<HICON>(ownedIcons[i]));
            ownedIcons[i] = nullptr;
        }
    }
#endif
    SDL_Quit();
}

void Window::pollEvents()
{
    mouseDX = 0;
    mouseDY = 0;
    mouseDWheel = 0;

    const auto addTouchEvent = [this](PointerEvent::Type type, const SDL_TouchFingerEvent& finger)
    {
        int x = width > 0 ? static_cast<int>(std::lround(finger.x * static_cast<float>(width))) : 0;
        int y = height > 0 ? static_cast<int>(std::lround(finger.y * static_cast<float>(height))) : 0;
        if (width > 0)
        {
            x = std::max(0, std::min(width - 1, x));
        }
        if (height > 0)
        {
            y = std::max(0, std::min(height - 1, y));
        }
        mouseX = x;
        mouseY = y;
        pointerEvents.push_back(PointerEvent{type, x, y, true,
            static_cast<std::uint64_t>(finger.fingerId)});
    };

    while (SDL_PollEvent(&lastEvent))
    {
        switch (lastEvent.type)
    {
        case SDL_QUIT:
            closed = true;
            break;

        case SDL_WINDOWEVENT:
            switch (lastEvent.window.event)
        {
            case SDL_WINDOWEVENT_CLOSE:
                closed = true;
                break;
            case SDL_WINDOWEVENT_FOCUS_GAINED:
                focused = true;
                break;
            case SDL_WINDOWEVENT_FOCUS_LOST:
                focused = false;
                break;
            case SDL_WINDOWEVENT_RESIZED:
                width = lastEvent.window.data1;
                height = lastEvent.window.data2;
                break;
            }
            break;

        case SDL_KEYDOWN:
            if (lastEvent.key.keysym.scancode < keys.size())
            {
                keys[lastEvent.key.keysym.scancode] = true;
            }
            break;

        case SDL_KEYUP:
            if (lastEvent.key.keysym.scancode < keys.size())
            {
                keys[lastEvent.key.keysym.scancode] = false;
            }
            break;

        case SDL_MOUSEBUTTONDOWN:
            // A click is not guaranteed to be preceded by a motion event.
            // The button event carries the authoritative position, and touch taps
            // in particular often arrive without any motion at all.
            mouseX = lastEvent.button.x;
            mouseY = lastEvent.button.y;
            if (lastEvent.button.button < mouseButtons.size())
            {
                mouseButtons[lastEvent.button.button] = true;
            }
            if (lastEvent.button.button == 1 && lastEvent.button.which != SDL_TOUCH_MOUSEID)
            {
                pointerEvents.push_back(PointerEvent{PointerEvent::Type::Down,
                    lastEvent.button.x, lastEvent.button.y, false});
            }
            break;

        case SDL_MOUSEBUTTONUP:
            mouseX = lastEvent.button.x;
            mouseY = lastEvent.button.y;
            if (lastEvent.button.button < mouseButtons.size())
            {
                mouseButtons[lastEvent.button.button] = false;
            }
            if (lastEvent.button.button == 1 && lastEvent.button.which != SDL_TOUCH_MOUSEID)
            {
                pointerEvents.push_back(PointerEvent{PointerEvent::Type::Up,
                    lastEvent.button.x, lastEvent.button.y, false});
            }
            break;

        case SDL_MOUSEMOTION:
            mouseX = lastEvent.motion.x;
            mouseY = lastEvent.motion.y;
            mouseDX += lastEvent.motion.xrel;
            mouseDY -= lastEvent.motion.yrel;
            if (mouseButtons[1] && lastEvent.motion.which != SDL_TOUCH_MOUSEID)
            {
                pointerEvents.push_back(PointerEvent{PointerEvent::Type::Move,
                    lastEvent.motion.x, lastEvent.motion.y, false});
            }
            break;

        case SDL_FINGERDOWN:
            addTouchEvent(PointerEvent::Type::Down, lastEvent.tfinger);
            break;

        case SDL_FINGERMOTION:
            addTouchEvent(PointerEvent::Type::Move, lastEvent.tfinger);
            break;

        case SDL_FINGERUP:
            addTouchEvent(PointerEvent::Type::Up, lastEvent.tfinger);
            break;

        case SDL_MOUSEWHEEL:
            mouseDWheel += lastEvent.wheel.y;
            break;

        case SDL_TEXTINPUT:
        {
            const char* text = lastEvent.text.text;
            while (*text != '\0')
            {
                const std::size_t len = utf8::sequenceLength(static_cast<unsigned char>(*text));
                textInputBuffer.emplace_back(text, len);
                text += len;
            }
            break;
        }
        }
    }
}

void Window::consumeTextInput(std::vector<std::string>& out)
{
    out.swap(textInputBuffer);
    textInputBuffer.clear();
}

void Window::consumePointerEvents(std::vector<PointerEvent>& out)
{
    out.swap(pointerEvents);
    pointerEvents.clear();
}

void Window::swapBuffers() const
{
    SDL_GL_SwapWindow(window);
}

bool Window::isKeyPressed(int key) const
{
    if (key < 0 || key >= static_cast<int>(keys.size()))
    {
        return false;
    }
    return keys[key];
}

bool Window::isMouseButtonDown(int button) const
{
    if (button < 0 || button >= static_cast<int>(mouseButtons.size()))
    {
        return false;
    }
    return mouseButtons[button];
}

void Window::getMousePosition(int& x, int& y) const
{
    x = mouseX;
    y = mouseY;
}

void Window::centerMouse()
{
    mouseX = width / 2;
    mouseY = height / 2;
    mouseDX = 0;
    mouseDY = 0;
    SDL_WarpMouseInWindow(window, mouseX, mouseY);
}

void Window::setRelativeMouse(bool enabled)
{
    mouseCaptured = enabled;
    SDL_SetRelativeMouseMode(enabled ? SDL_TRUE : SDL_FALSE);
}

bool Window::toggleFullscreen()
{
    fullscreen = !fullscreen;
    if (fullscreen)
    {
        SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);
    }
    else
    {
        SDL_SetWindowFullscreen(window, 0);
        if (windowedWidth > 0 && windowedHeight > 0)
        {
            SDL_SetWindowSize(window, windowedWidth, windowedHeight);
        }
    }
    SDL_GetWindowSize(window, &width, &height);
    return fullscreen;
}

void Window::setWindowedSize(int w, int h)
{
    windowedWidth = w;
    windowedHeight = h;
}

void Window::setSize(int w, int h)
{
    if (window == nullptr || w <= 0 || h <= 0)
    {
        return;
    }
    SDL_SetWindowSize(window, w, h);
    SDL_GetWindowSize(window, &width, &height);
    // Fullscreen keeps its own drawable resolution; recording this as the
    // windowed size would make leaving fullscreen restore the temporary size.
    if (!fullscreen)
    {
        windowedWidth = width;
        windowedHeight = height;
    }
}

void Window::getDrawableSize(int& w, int& h) const
{
    w = width;
    h = height;
    if (window != nullptr)
    {
        SDL_GL_GetDrawableSize(window, &w, &h);
    }
}

std::string Window::getClipboardString() const
{
    const char* text = SDL_GetClipboardText();
    if (text == nullptr)
    {
        return "";
    }
    return std::string(text);
}

bool Window::setIconFromResource(int iconResourceId)
{
#ifdef _WIN32
    if (window == nullptr)
    {
        return false;
    }

    SDL_SysWMinfo sysWMInfo;
    SDL_VERSION(&sysWMInfo.version);
#if SDL_VERSION_ATLEAST(2, 30, 0)
    const bool wmInfoOk = SDL_GetWindowWMInfo(window, &sysWMInfo) == SDL_TRUE;
#else
    const bool wmInfoOk = SDL_GetWindowWMInfo(window, &sysWMInfo) == 0;
#endif
    if (!wmInfoOk)
    {
        std::fprintf(stderr, "SDL_GetWindowWMInfo failed: %s\n", SDL_GetError());
        return false;
    }
    if (sysWMInfo.subsystem != SDL_SYSWM_WINDOWS || sysWMInfo.info.win.window == nullptr)
    {
        std::fprintf(stderr, "SDL_GetWindowWMInfo gave subsystem %d, not SDL_SYSWM_WINDOWS\n",
            static_cast<int>(sysWMInfo.subsystem));
        return false;
    }

    const HMODULE module = GetModuleHandleW(nullptr);
    const HWND hwnd = sysWMInfo.info.win.window;
    const int sizes[3] = {GetSystemMetrics(SM_CXICON), GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CXSMICON2)};
    const UINT_PTR slots[3] = { ICON_BIG, ICON_SMALL, ICON_SMALL2 };

    HICON loaded[3] = { nullptr, nullptr, nullptr };
    for (int i = 0; i < 3; ++i)
    {
        loaded[i] = static_cast<HICON>(
            LoadImageW(module, MAKEINTRESOURCEW(iconResourceId), IMAGE_ICON, sizes[i], sizes[i], LR_DEFAULTCOLOR));
        if (loaded[i] == nullptr)
        {
            std::fprintf(stderr, "LoadImageW failed for resource id %d at %dx%d\n", iconResourceId, sizes[i], sizes[i]);
            for (int j = 0; j < i; ++j)
            {
                DestroyIcon(loaded[j]);
            }
            return false;
        }
        SendMessageW(hwnd, WM_SETICON, slots[i], reinterpret_cast<LPARAM>(loaded[i]));
    }

    for (int i = 0; i < 3; ++i)
    {
        if (ownedIcons[i] != nullptr)
        {
            DestroyIcon(static_cast<HICON>(ownedIcons[i]));
        }
        ownedIcons[i] = loaded[i];
    }
    return true;
#else
    (void)iconResourceId;
    return false;
#endif
}

} // namespace RevisionEngine::platform
