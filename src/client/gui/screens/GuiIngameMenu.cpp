#include "client/gui/screens/GuiIngameMenu.h"

#include "client/gui/FontRenderer.h"
#include "client/gui/screens/GuiAchievements.h"
#include "client/gui/components/GuiButton.h"
#include "client/gui/screens/GuiMainMenu.h"
#include "client/gui/screens/GuiOptions.h"
#include "client/gui/screens/GuiShareToLan.h"
#include "client/gui/screens/GuiStats.h"
#include "util/MathHelper.h"
#include "locale/StatCollector.h"
#include "stats/StatList.h"
#include "stats/StatFileWriter.h"
#include "world/level/World.h"

#include "client/Minecraft.h"

namespace RevisionEngine
{

GuiIngameMenu::GuiIngameMenu() : updateCounter2(0), updateCounter(0)
{
}

void GuiIngameMenu::initGui()
{
    updateCounter2 = 0;
    controlList.clear();
    int offset = -16;
    controlList.push_back(new GuiButton(1, width / 2 - 100, height / 4 + 120 + offset, StatCollector::translateToLocal("menu.returnToMenu")));
    if (mc->isMultiplayerWorld())
    {
        controlList.back()->displayString = StatCollector::translateToLocal("menu.disconnect");
    }
    controlList.push_back(new GuiButton(4, width / 2 - 100, height / 4 + 24 + offset, StatCollector::translateToLocal("menu.returnToGame")));
    controlList.push_back(new GuiButton(0, width / 2 - 100, height / 4 + 96 + offset, 98, 20, StatCollector::translateToLocal("menu.options")));
    controlList.push_back(new GuiButton(5, width / 2 - 100, height / 4 + 48 + offset, 98, 20, StatCollector::translateToLocal("gui.achievements")));
    controlList.push_back(new GuiButton(6, width / 2 + 2, height / 4 + 48 + offset, 98, 20, StatCollector::translateToLocal("gui.stats")));
    controlList.push_back(new GuiButton(7, width / 2 + 2, height / 4 + 96 + offset, 98, 20, StatCollector::translateToLocal("menu.shareToLan")));
    controlList.back()->enabled = !mc->isMultiplayerWorld() && !mc->isIntegratedServerRunning();
}

void GuiIngameMenu::actionPerformed(GuiButton* guibutton)
{
    if (guibutton->id == 0)
    {
        mc->displayGuiScreen(new GuiOptions(this, mc->gameSettings));
    }
    if (guibutton->id == 1)
    {
        mc->statFileWriter->readStat(StatList::leaveGameStat, 1);
        if (mc->isMultiplayerWorld())
        {
            mc->theWorld->sendQuittingDisconnectingPacket();
        }
        mc->changeWorld1(nullptr);
        mc->displayGuiScreen(new GuiMainMenu());
    }
    if (guibutton->id == 4)
    {
        mc->displayGuiScreen(nullptr);
        mc->setIngameFocus();
    }
    if (guibutton->id == 5)
    {
        mc->displayGuiScreen(new GuiAchievements(mc->statFileWriter));
    }
    if (guibutton->id == 6)
    {
        mc->displayGuiScreen(new GuiStats(this, mc->statFileWriter));
    }
    if (guibutton->id == 7)
    {
        mc->displayGuiScreen(new GuiShareToLan(this));
    }
}

void GuiIngameMenu::updateScreen()
{
    GuiScreen::updateScreen();
    updateCounter++;
}

void GuiIngameMenu::drawScreen(int mouseX, int mouseY, float f)
{
    drawDefaultBackground();
    if (mc->theWorld != nullptr)
    {
        bool flag = !mc->theWorld->quickSaveWorld(updateCounter2++);
        if (flag || updateCounter < 20)
        {
            float f1 = (static_cast<float>(updateCounter % 10) + f) / 10.0f;
            f1 = util::MathHelper::sin(f1 * 3.141593f * 2.0f) * 0.2f + 0.8f;
            int k = static_cast<int>(255.0f * f1);
            drawString(fontRenderer, "Saving level..", 8, height - 16, k << 16 | k << 8 | k);
        }
    }
    drawCenteredString(fontRenderer, "Game menu", width / 2, 40, 0xffffff);
    GuiScreen::drawScreen(mouseX, mouseY, f);
}

} // namespace RevisionEngine
