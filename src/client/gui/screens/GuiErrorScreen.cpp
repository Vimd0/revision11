#include "client/gui/screens/GuiErrorScreen.h"
#include "client/gui/FontRenderer.h"
#include "client/Minecraft.h"

namespace RevisionEngine
{

GuiErrorScreen::GuiErrorScreen() : field_28098_a(0)
{
}

void GuiErrorScreen::initGui()
{
}

void GuiErrorScreen::updateScreen()
{
    field_28098_a++;
}

void GuiErrorScreen::actionPerformed(GuiButton*)
{
}

void GuiErrorScreen::keyTyped(const std::string&, int)
{
}

void GuiErrorScreen::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    drawDefaultBackground();
    drawCenteredString(fontRenderer, "Out of memory!", width / 2, (height / 4 - 60) + 20, 0xffffff);
    drawString(fontRenderer, "Minecraft has run out of memory.", width / 2 - 140, (height / 4 - 60) + 60 + 0, 0xa0a0a0);
    drawString(fontRenderer, "This could be caused by a bug in the game or by the", width / 2 - 140, (height / 4 - 60) + 60 + 18, 0xa0a0a0);
    drawString(fontRenderer, "Java Virtual Machine not being allocated enough", width / 2 - 140, (height / 4 - 60) + 60 + 27, 0xa0a0a0);
    drawString(fontRenderer, "memory. If you are playing in a web browser, try", width / 2 - 140, (height / 4 - 60) + 60 + 36, 0xa0a0a0);
    drawString(fontRenderer, "downloading the game and playing it offline.", width / 2 - 140, (height / 4 - 60) + 60 + 45, 0xa0a0a0);
    drawString(fontRenderer, "To prevent level corruption, the current game has quit.", width / 2 - 140, (height / 4 - 60) + 60 + 63, 0xa0a0a0);
    drawString(fontRenderer, "Please restart the game.", width / 2 - 140, (height / 4 - 60) + 60 + 81, 0xa0a0a0);
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine
