#pragma once

#define SDL_MAIN_HANDLED

#include <SDL2/SDL.h>

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace RevisionEngine::platform
{

struct PointerEvent
{
    enum class Type
    {
        Down,
        Move,
        Up
    };

    Type type;
    int x;
    int y;
    bool fromTouch;
    std::uint64_t pointerId = 0; // 0 = desktop mouse
};

class Window
{
public:
    Window();
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool init(int width, int height, const std::string& title);
    bool initHeadless(int width, int height, const std::string& title);
    void destroy();

    void pollEvents();
    bool shouldClose() const { return closed; }
    void swapBuffers() const;

    int getWidth() const { return width; }
    int getHeight() const { return height; }

    bool hasFocus() const { return focused; }

    bool isKeyPressed(int key) const;
    bool isMouseButtonDown(int button) const;
    std::array<bool, 512> getKeySnapshot() const { return keys; }
    std::array<bool, 8> getButtonSnapshot() const { return mouseButtons; }
    void getMousePosition(int& x, int& y) const;
    void centerMouse();
    int getMouseDX() const { return mouseDX; }
    int getMouseDY() const { return mouseDY; }
    int getMouseDWheel() const { return mouseDWheel; }
    void setRelativeMouse(bool enabled);

    void consumeTextInput(std::vector<std::string>& out);
    void consumePointerEvents(std::vector<PointerEvent>& out);

    bool toggleFullscreen();
    bool isFullscreen() const { return fullscreen; }
    void setWindowedSize(int w, int h);
    // Resize the window now. getDrawableSize reports the actual framebuffer in
    // pixels, which can differ from the logical window size under OS scaling.
    void setSize(int w, int h);
    void getDrawableSize(int& w, int& h) const;

    std::string getClipboardString() const;

    bool setIconFromResource(int iconResourceId);

    const SDL_Event& getLastEvent() const { return lastEvent; }

private:
    SDL_Window* window;
    SDL_GLContext glContext;
    int width;
    int height;
    bool closed;
    bool focused;
    bool fullscreen;
    bool mouseCaptured;
    int windowedWidth;
    int windowedHeight;
    void* ownedIcons[3] = { nullptr, nullptr, nullptr };

    std::array<bool, 512> keys;
    std::array<bool, 8> mouseButtons;
    int mouseX;
    int mouseY;
    int mouseDX;
    int mouseDY;
    int mouseDWheel;
    SDL_Event lastEvent;
    std::vector<PointerEvent> pointerEvents;
    std::vector<std::string> textInputBuffer;
};

} // namespace RevisionEngine::platform
