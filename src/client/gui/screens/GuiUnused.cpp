#include "client/gui/screens/GuiUnused.h"
#include "client/gui/FontRenderer.h"

namespace RevisionEngine
{

void GuiUnused::initGui()
{
}

void GuiUnused::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    drawGradientRect(0, 0, width, height, 0xff402020, 0xff501010);
    drawCenteredString(fontRenderer, message1, width / 2, 90, 0xffffff);
    drawCenteredString(fontRenderer, message2, width / 2, 110, 0xffffff);
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

void GuiUnused::keyTyped(const std::string&, int)
{
}

} // namespace RevisionEngine
