#include "GuiSleepMP.h"
#include "GuiButton.h"
#include "GuiIngame.h"
#include "renderer/FontRenderer.h"
#include "common/StringTranslate.h"

#include "client/Minecraft.h"
#include "entity/EntityClientPlayerMP.h"
#include "network/NetClientHandler.h"
#include "network/Packet19EntityAction.h"

namespace RevisionEngine
{

void GuiSleepMP::initGui()
{
    // Java GuiSleepMP.initGui: super.initGui() (creates the chat entry field)
    // plus the stop-sleeping button.
    GuiChat::initGui();
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    controlList.push_back(new GuiButton(1, width / 2 - 100, height - 40, stringtranslate->translateKey("multiplayer.stopSleeping")));
}

void GuiSleepMP::onGuiClosed()
{
    // Java: Keyboard.enableRepeatEvents(false)
}

void GuiSleepMP::keyTyped(const std::string& c, int keyCode)
{
    if (keyCode == 1)
    {
        stopSleeping();
    }
    else if (keyCode == 28)
    {
        // Enter: send chat message
        std::string trimmed = getMessage();
        auto start = trimmed.find_first_not_of(" \t\r\n");
        auto end = trimmed.find_last_not_of(" \t\r\n");
        if (start != std::string::npos)
        {
            trimmed = trimmed.substr(start, end - start + 1);
        }
        if (!trimmed.empty())
        {
            EntityClientPlayerMP* mp = dynamic_cast<EntityClientPlayerMP*>(mc->thePlayer);
            if (mp != nullptr)
            {
                mp->sendChatMessage(trimmed);
            }
        }
        // Java: inputField.setText(""); getChatGUI().resetScroll();
        clearMessage();
        if (mc->ingameGUI != nullptr)
        {
            mc->ingameGUI->resetScroll();
        }
    }
    else
    {
        GuiChat::keyTyped(c, keyCode);
    }
}

void GuiSleepMP::drawScreen(int mouseX, int mouseY, float partialTicks)
{
    GuiChat::drawScreen(mouseX, mouseY, partialTicks);
}

void GuiSleepMP::actionPerformed(GuiButton* guibutton)
{
    if (guibutton->id == 1)
    {
        stopSleeping();
    }
    else
    {
        GuiChat::actionPerformed(guibutton);
    }
}

void GuiSleepMP::stopSleeping()
{
    // Java: if the local player is a multiplayer client, tell the server we
    // left the bed (Packet19EntityAction state 3 = leave bed).
    EntityClientPlayerMP* mp = dynamic_cast<EntityClientPlayerMP*>(mc->thePlayer);
    if (mp != nullptr)
    {
        mp->sendQueue->addToSendQueue(new Packet19EntityAction(mp, 3));
    }
    mc->displayGuiScreen(nullptr);
}

} // namespace RevisionEngine
