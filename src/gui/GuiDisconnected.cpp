#include "GuiDisconnected.h"
#include "GuiButton.h"
#include "GuiMainMenu.h"
#include "renderer/FontRenderer.h"
#include "common/StringTranslate.h"
#include "client/Minecraft.h"

namespace RevisionEngine
{

GuiDisconnected::GuiDisconnected(const std::string& s, const std::string& s1) : errorMessage(s), errorDetail(s1)
{
}

void GuiDisconnected::updateScreen()
{
}

void GuiDisconnected::keyTyped(char c, int keyCode)
{
}

void GuiDisconnected::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    controlList.clear();
    controlList.push_back(new GuiButton(0, width / 2 - 100, height / 4 + 120 + 12, stringtranslate->translateKey("gui.toMenu")));
}

void GuiDisconnected::actionPerformed(GuiButton* guibutton)
{
    if (guibutton->id == 0)
    {
        mc->displayGuiScreen(new GuiMainMenu());
    }
}

void GuiDisconnected::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    drawDefaultBackground();
    drawCenteredString(fontRenderer, errorMessage, width / 2, height / 2 - 50, 0xffffff);
    drawCenteredString(fontRenderer, errorDetail, width / 2, height / 2 - 10, 0xffffff);
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine
