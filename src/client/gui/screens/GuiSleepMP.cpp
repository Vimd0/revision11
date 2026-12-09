#include "client/gui/screens/GuiSleepMP.h"

#include "client/gui/components/GuiButton.h"
#include "client/gui/screens/GuiChat.h"
#include "locale/StringTranslate.h"
#include "client/GameSettings.h"

#include "client/Minecraft.h"
#include "world/entity/player/EntityClientPlayerMP.h"
#include "network/NetClientHandler.h"
#include "network/packet/Packet19EntityAction.h"

namespace RevisionEngine
{

void GuiSleepMP::initGui()
{
    const bool touchscreen = mc != nullptr && mc->gameSettings != nullptr && mc->gameSettings->touchscreen;
    if (!touchscreen)
    {
        // Desktop keeps the original in-bed screen: no buttons and
        // no mouse input. Chat is opened from the keyboard instead.
        return;
    }
    StringTranslate* stringtranslate = StringTranslate::getInstance();
    controlList.push_back(new GuiButton(2, width / 2 - 100, height - 64, stringtranslate->translateKey("key.chat")));
    controlList.push_back(new GuiButton(1, width / 2 - 100, height - 40, stringtranslate->translateKey("multiplayer.stopSleeping")));
}

void GuiSleepMP::keyTyped(const std::string&, int keyCode)
{
    if (keyCode == 1)
    {
        stopSleeping();
        return;
    }
    if (mc == nullptr || mc->gameSettings == nullptr ||
        mc->gameSettings->touchscreen)
    {
        return;
    }
    // "T" or "/"" opens chat while the in-bed screen is displayed.
    // Closing chat returns here because the player is still sleeping.
    if (keyCode == mc->gameSettings->keyBindChat->keyCode)
    {
        mc->displayGuiScreen(new GuiChat());
    }
    else if (keyCode == mc->gameSettings->keyBindCommand->keyCode)
    {
        mc->displayGuiScreen(new GuiChat(std::string("/")));
    }
}

bool GuiSleepMP::doesGuiPauseGame()
{
    // Keep the world ticking so the sleep timer and nightmares advance.
    return false;
}

void GuiSleepMP::actionPerformed(GuiButton* guibutton)
{
    if (guibutton->id == 1)
    {
        stopSleeping();
    }
    else if (guibutton->id == 2)
    {
        // Open the ordinary chat screen; closing it returns to the in-bed
        // screen while the player remains asleep.
        mc->displayGuiScreen(new GuiChat(true));
    }
}

void GuiSleepMP::stopSleeping()
{
    // Java: if the local player is a multiplayer client, tell the server we
    // left the bed (Packet19EntityAction state 3 = leave bed). The screen stays
    // open until the wake-up packet clears the sleeping state.
    EntityClientPlayerMP* mp = dynamic_cast<EntityClientPlayerMP*>(mc->thePlayer);
    if (mp != nullptr)
    {
        mp->sendQueue->addToSendQueue(new Packet19EntityAction(mp, 3));
        return;
    }
    // InBedChatScreen::sendWakeUp's local-world branch.
    if (mc->thePlayer != nullptr)
    {
        mc->thePlayer->wakeUpPlayer(false, true, true);
    }
    mc->displayGuiScreen(nullptr);
}

} // namespace RevisionEngine
