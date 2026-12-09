#include "client/gui/screens/GuiDisconnected.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/screens/GuiMainMenu.h"
#include "client/gui/screens/GuiMultiplayer.h"
#include "client/gui/FontRenderer.h"
#include "locale/StringTranslate.h"
#include "client/Minecraft.h"

namespace RevisionEngine
{

GuiDisconnected::GuiDisconnected(GuiScreen* parentScreen, const std::string& errorMessageKey, const std::string& errorDetailKey, const std::vector<std::string>& formatArgs) : parentIn(parentScreen), errorDetail(errorDetailKey), formatArgs(formatArgs)
{
    errorMessage = StringTranslate::getInstance()->translateKey(errorMessageKey);
}

void GuiDisconnected::updateScreen()
{
}

void GuiDisconnected::keyTyped(const std::string&, int)
{
}

void GuiDisconnected::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    controlList.clear();
    controlList.push_back(new GuiButton(0, width / 2 - 100, height / 4 + 120 + 12, stringtranslate->translateKey("gui.toMenu")));

    if (!formatArgs.empty())
    {
        detailLines = fontRenderer->listFormattedStringToWidth(stringtranslate->translateKeyFormat(errorDetail, formatArgs), width - 50);
    }
    else
    {
        detailLines = fontRenderer->listFormattedStringToWidth(stringtranslate->translateKey(errorDetail), width - 50);
    }
}

void GuiDisconnected::actionPerformed(GuiButton* guibutton)
{
    if (guibutton->id == 0)
    {
        if (parentIn != nullptr)
        {
            mc->displayGuiScreen(parentIn);
        }
        else
        {
            mc->displayGuiScreen(new GuiMainMenu());
        }
    }
}

void GuiDisconnected::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    drawDefaultBackground();
    drawCenteredString(fontRenderer, errorMessage, width / 2, height / 2 - 50, 0xffffff);
    int i = height / 2 - 30;

    for (const std::string& line : detailLines)
    {
        drawCenteredString(fontRenderer, line, width / 2, i, 0xffffff);
        i += fontRenderer->FONT_HEIGHT;
    }

    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine
