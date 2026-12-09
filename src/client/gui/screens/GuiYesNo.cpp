#include "client/gui/screens/GuiYesNo.h"
#include "client/gui/components/GuiSmallButton.h"
#include "client/gui/FontRenderer.h"
#include "client/Minecraft.h"

namespace RevisionEngine
{

GuiYesNo::GuiYesNo(GuiScreen* parent, const std::string& s, const std::string& s1, const std::string& s2, const std::string& s3, int i) : parentScreen(parent), message1(s), message2(s1), buttonText1(s2), buttonText2(s3), worldNumber(i)
{
}

void GuiYesNo::initGui()
{
    controlList.push_back(new GuiSmallButton(0, (width / 2 - 155) + 0, height / 6 + 96, buttonText1));
    controlList.push_back(new GuiSmallButton(1, (width / 2 - 155) + 160, height / 6 + 96, buttonText2));
}

void GuiYesNo::actionPerformed(GuiButton* guibutton)
{
    parentScreen->deleteWorld(guibutton->id == 0, worldNumber);
}

void GuiYesNo::confirmClicked(bool flag, int id)
{
    parentScreen->deleteWorld(flag, id);
}

void GuiYesNo::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    drawDefaultBackground();
    drawCenteredString(fontRenderer, message1, width / 2, 70, 0xffffff);
    drawCenteredString(fontRenderer, message2, width / 2, 90, 0xffffff);
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine
