#include "Window.h"

#include "common/ImageData.h"
#include "common/StringTranslate.h"

#include <GL/glew.h>

#include <cstdio>

namespace RevisionEngine::platform
{

Window::Window() : window(nullptr), glContext(nullptr), width(0), height(0), closed(false), focused(false), fullscreen(false), mouseCaptured(false), keys(), mouseButtons(), mouseX(0), mouseY(0), mouseDX(0), mouseDY(0), mouseDWheel(0), lastEvent()
{
}

Window::~Window()
{
    destroy();
}

bool Window::init(int initWidth, int initHeight, const std::string& title)
{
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
    SDL_Quit();
}

void Window::pollEvents()
{
    mouseDX = 0;
    mouseDY = 0;
    mouseDWheel = 0;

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
            if (lastEvent.button.button < mouseButtons.size())
            {
                mouseButtons[lastEvent.button.button] = true;
            }
            break;

        case SDL_MOUSEBUTTONUP:
            if (lastEvent.button.button < mouseButtons.size())
            {
                mouseButtons[lastEvent.button.button] = false;
            }
            break;

        case SDL_MOUSEMOTION:
            mouseX = lastEvent.motion.x;
            mouseY = lastEvent.motion.y;
            mouseDX += lastEvent.motion.xrel;
            mouseDY -= lastEvent.motion.yrel;
            break;

        case SDL_MOUSEWHEEL:
            mouseDWheel += lastEvent.wheel.y;
            break;

        case SDL_TEXTINPUT:
        {
            // SDL_TEXTINPUT provides the actual typed character accounting for
            // keyboard layout, shift, and caps lock. Store each character for
            // consumption by the input pipeline.
            const char* text = lastEvent.text.text;
            while (*text != '\0')
            {
                textInputBuffer.push_back(*text);
                ++text;
            }
            break;
        }
        }
    }
}

void Window::consumeTextInput(std::string& out)
{
    out.assign(textInputBuffer.begin(), textInputBuffer.end());
    textInputBuffer.clear();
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
    }
    SDL_GetWindowSize(window, &width, &height);
    return fullscreen;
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

} // namespace RevisionEngine::platform
