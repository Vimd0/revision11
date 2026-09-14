#include "GuiSleepMP.h"
#include "GuiButton.h"
#include "renderer/FontRenderer.h"
#include "common/StringTranslate.h"

#include "client/Minecraft.h"

namespace RevisionEngine
{

void GuiSleepMP::initGui()
{
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    controlList.push_back(new GuiButton(1, width / 2 - 100, height - 40, stringtranslate->translateKey("multiplayer.stopSleeping")));
}

void GuiSleepMP::onGuiClosed()
{
    // Java: Keyboard.enableRepeatEvents(false)
}

void GuiSleepMP::keyTyped(char c, int keyCode)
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
            // deferred: mc->thePlayer->sendChatMessage(trimmed);
            // EntityPlayerSP / EntityClientPlayerMP not ported for multiplayer.
        }
        clearMessage();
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
    // deferred: Packet19EntityAction — networking not implemented yet.
    /*if (mc.thePlayer instanceof EntityClientPlayerMP)
    }
        NetClientHandler nch = ((EntityClientPlayerMP)mc.thePlayer).sendQueue;
        nch.addToSendQueue(new Packet19EntityAction(mc.thePlayer, 3));
    }*/
    mc->displayGuiScreen(nullptr);
}

} // namespace RevisionEngine
