#include "client/MouseHelper.h"

#include "platform/Window.h"

namespace RevisionEngine
{

MouseHelper::MouseHelper(RevisionEngine::platform::Window* window) : deltaX(0), deltaY(0), field_1115_e(10), windowComponent(window)
{
}

void MouseHelper::grabMouseCursor()
{
    windowComponent->setRelativeMouse(true);
    deltaX = 0;
    deltaY = 0;
}

void MouseHelper::ungrabMouseCursor()
{
    windowComponent->setRelativeMouse(false);
}

void MouseHelper::mouseXYChange()
{
    deltaX = windowComponent->getMouseDX();
    deltaY = windowComponent->getMouseDY();
}

} // namespace RevisionEngine
