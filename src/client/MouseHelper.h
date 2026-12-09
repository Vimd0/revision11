#pragma once

namespace RevisionEngine::platform
{
class Window;
}

namespace RevisionEngine
{

class MouseHelper
{
public:
    explicit MouseHelper(RevisionEngine::platform::Window* window);

    int deltaX;
    int deltaY;
    int field_1115_e;

    void grabMouseCursor();
    void ungrabMouseCursor();
    void mouseXYChange();

private:
    RevisionEngine::platform::Window* windowComponent;
};

} // namespace RevisionEngine
