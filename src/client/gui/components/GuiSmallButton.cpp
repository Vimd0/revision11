#include "client/gui/components/GuiSmallButton.h"

namespace RevisionEngine
{

GuiSmallButton::GuiSmallButton(int buttonId, int x, int y, const std::string& text) : GuiButton(buttonId, x, y, 150, 20, text), enumOptions(nullptr)
{
}

GuiSmallButton::GuiSmallButton(int buttonId, int x, int y, int w, int h, const std::string& text) : GuiButton(buttonId, x, y, w, h, text), enumOptions(nullptr)
{
}

GuiSmallButton::GuiSmallButton(int buttonId, int x, int y, util::EnumOptions* options, const std::string& text) : GuiButton(buttonId, x, y, 150, 20, text), enumOptions(options)
{
}

} // namespace RevisionEngine
