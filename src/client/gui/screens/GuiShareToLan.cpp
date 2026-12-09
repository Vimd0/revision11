#include "client/gui/screens/GuiShareToLan.h"

#include "client/gui/components/GuiButton.h"
#include "client/Minecraft.h"
#include "locale/StatCollector.h"
#include "locale/StringTranslate.h"
#include "client/gui/screens/GuiIngame.h"

namespace RevisionEngine
{

GuiShareToLan::GuiShareToLan(GuiScreen* parentScreen) : parentScreen(parentScreen), buttonAllowCommandsToggle(nullptr), buttonGameMode(nullptr), gameMode("survival"), allowCommands(false)
{
}

void GuiShareToLan::initGui()
{
    controlList.clear();
    controlList.push_back(new GuiButton(101, width / 2 - 155, height - 28, 150, 20, StatCollector::translateToLocal("lanServer.start")));
    controlList.push_back(new GuiButton(102, width / 2 + 5, height - 28, 150, 20, StatCollector::translateToLocal("gui.cancel")));
    controlList.push_back(buttonGameMode = new GuiButton(104, width / 2 - 155, 100, 150, 20, StatCollector::translateToLocal("selectWorld.gameMode")));
    controlList.push_back(buttonAllowCommandsToggle = new GuiButton(103, width / 2 + 5, 100, 150, 20, StatCollector::translateToLocal("selectWorld.allowCommands")));
    updateButtons();
}

void GuiShareToLan::updateButtons()
{
    StringTranslate* translate = StringTranslate::getInstance();
    buttonGameMode->displayString = translate->translateKey("selectWorld.gameMode") + " " + translate->translateKey("selectWorld.gameMode." + gameMode);
    buttonAllowCommandsToggle->displayString = translate->translateKey("selectWorld.allowCommands") + " ";
    buttonAllowCommandsToggle->displayString += translate->translateKey(allowCommands ? "options.on" : "options.off");
}

void GuiShareToLan::actionPerformed(GuiButton* button)
{
    if (button->id == 102)
    {
        mc->displayGuiScreen(parentScreen);
    }
    else if (button->id == 104)
    {
        if (gameMode == "survival")
        {
            gameMode = "creative";
        }
        else
        {
            gameMode = "survival";
        }
        updateButtons();
    }
    else if (button->id == 103)
    {
        allowCommands = !allowCommands;
        updateButtons();
    }
    else if (button->id == 101)
    {
        mc->displayGuiScreen(nullptr);
        const std::string address = mc->shareToLAN(gameMode, allowCommands);
        StringTranslate* translate = StringTranslate::getInstance();
        if (!address.empty())
        {
            mc->ingameGUI->addChatMessage(translate->translateKeyFormat("commands.publish.started", { address }));
        }
        else
        {
            mc->ingameGUI->addChatMessage(translate->translateKey("commands.publish.failed"));
        }
    }
}

void GuiShareToLan::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    drawDefaultBackground();
    drawCenteredString(fontRenderer, StatCollector::translateToLocal("lanServer.title"), width / 2, 50, 0xffffff);
    drawCenteredString(fontRenderer, StatCollector::translateToLocal("lanServer.otherPlayers"), width / 2, 82, 0xffffff);
    GuiScreen::drawScreen(mouseX, mouseY, partialTicks);
}

} // namespace RevisionEngine