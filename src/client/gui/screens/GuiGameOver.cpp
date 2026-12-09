#include "client/gui/screens/GuiGameOver.h"

#include "world/entity/player/EntityPlayer.h"
#include "client/gui/FontRenderer.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/screens/GuiMainMenu.h"
#include "world/level/storage/ISaveFormat.h"
#include "world/level/storage/ISaveHandler.h"
#include "locale/StatCollector.h"
#include "world/level/World.h"
#include "world/level/WorldInfo.h"

#include "client/Minecraft.h"
#include "client/GameSettings.h"
#include "platform/GL.h"

#include <algorithm>

namespace RevisionEngine
{

GuiGameOver::GuiGameOver()
{
}

void GuiGameOver::initGui()
{
    controlList.clear();
    if (mc->theWorld != nullptr && mc->theWorld->getWorldInfo() != nullptr &&
        mc->theWorld->getWorldInfo()->isHardcoreModeEnabled())
    {
        controlList.push_back(new GuiButton(1, width / 2 - 100, height / 4 + 96, StatCollector::translateToLocal("deathScreen.deleteWorld")));
    }
    else
    {
        controlList.push_back(new GuiButton(1, width / 2 - 100, height / 4 + 72, StatCollector::translateToLocal("deathScreen.respawn")));
        controlList.push_back(new GuiButton(2, width / 2 - 100, height / 4 + 96, StatCollector::translateToLocal("deathScreen.titleScreen")));
        if (mc->session == nullptr)
        {
            controlList.back()->enabled = false;
        }
    }
}

void GuiGameOver::keyTyped(const std::string&, int)
{
    // Java: empty override (disables keyboard input on death screen)
}

void GuiGameOver::actionPerformed(GuiButton* guibutton)
{
    if (guibutton->id == 1)
    {
        if (mc->theWorld != nullptr && mc->theWorld->getWorldInfo() != nullptr &&
            mc->theWorld->getWorldInfo()->isHardcoreModeEnabled())
        {
            World* world = mc->theWorld;
            const std::string saveDirName = world->getSaveHandler()->getSaveDirectoryName();
            mc->changeWorld1(nullptr);
            ISaveFormat* isaveformat = mc->getSaveLoader();
            isaveformat->flushCache();
            isaveformat->deleteWorldDirectory(saveDirName);
            mc->displayGuiScreen(new GuiMainMenu());
        }
        else
        {
            if (mc->thePlayer != nullptr)
            {
                mc->thePlayer->respawnPlayer();
            }
            mc->displayGuiScreen(nullptr);
        }
    }
    if (guibutton->id == 2)
    {
        if (mc->isMultiplayerWorld())
        {
            mc->theWorld->sendQuittingDisconnectingPacket();
        }
        mc->changeWorld1(nullptr);
        mc->displayGuiScreen(new GuiMainMenu());
    }
}

void GuiGameOver::drawScreen(int mouseX, int mouseY, float f)
{
    if (mc->gameSettings != nullptr && mc->gameSettings->uiTheme == 1 && mc->thePlayer != nullptr)
    {
        const int deathFade = std::min(mc->thePlayer->deathTime, 21);
        const int alpha = static_cast<int>(220.0f * static_cast<float>(deathFade) / 21.0f);
        const int color = (alpha << 24) | 0x00200000;
        drawGradientRect(0, 0, width, height, color, color);
    }
    else
    {
        drawGradientRect(0, 0, width, height, 0x60500000, 0xa0803030);
    }
    glPushMatrix();
    glScalef(2.0f, 2.0f, 2.0f);
    if (mc->theWorld != nullptr && mc->theWorld->getWorldInfo() != nullptr &&
        mc->theWorld->getWorldInfo()->isHardcoreModeEnabled())
    {
        drawCenteredString(fontRenderer, StatCollector::translateToLocal("deathScreen.title.hardcore"), width / 2 / 2, 30, 0xffffff);
    }
    else
    {
        drawCenteredString(fontRenderer, StatCollector::translateToLocal("deathScreen.title"), width / 2 / 2, 30, 0xffffff);
    }
    glPopMatrix();
    if (mc->theWorld != nullptr && mc->theWorld->getWorldInfo() != nullptr && mc->theWorld->getWorldInfo()->isHardcoreModeEnabled())
    {
        drawCenteredString(fontRenderer, StatCollector::translateToLocal("deathScreen.hardcoreInfo"), width / 2, 144, 0xffffff);
    }
    if (mc->thePlayer != nullptr)
    {
        std::string scoreLine = StatCollector::translateToLocal("deathScreen.score") + ": \247e" + std::to_string(mc->thePlayer->getScore());
        drawCenteredString(fontRenderer, scoreLine, width / 2, 100, 0xffffff);
    }
    GuiScreen::drawScreen(mouseX, mouseY, f);
}

bool GuiGameOver::doesGuiPauseGame()
{
    return false;
}

} // namespace RevisionEngine
