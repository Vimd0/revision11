#include "client/gui/screens/GuiAchievement.h"
#include "stats/Achievement.h"
#include "client/gui/FontRenderer.h"
#include "client/renderer/entity/RenderItem.h"
#include "client/renderer/RenderHelper.h"
#include "client/renderer/RenderEngine.h"
#include "locale/StatCollector.h"
#include "util/MathHelper.h"
#include "client/gui/ScaledResolution.h"
#include "platform/GL.h"

#include "client/Minecraft.h"

#include <chrono>

namespace RevisionEngine
{

GuiAchievement::GuiAchievement(client::Minecraft* minecraft) : theGame(minecraft), achievementWindowWidth(0), achievementWindowHeight(0), theAchievement(nullptr), achievementTime(0), haveAchiement(false)
{
    itemRender = new RenderItem();
}

void GuiAchievement::queueTakenAchievement(Achievement* achievement)
{
    achievementGetLocalText = StatCollector::translateToLocal("achievement.get");
    achievementStatName = StatCollector::translateToLocal(achievement->func_44020_i());
    achievementTime = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    theAchievement = achievement;
    haveAchiement = false;
}

void GuiAchievement::queueAchievementInformation(Achievement* achievement)
{
    achievementGetLocalText = StatCollector::translateToLocal(achievement->func_44020_i());
    achievementStatName = achievement->getDescription();
    achievementTime = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count() - 2500LL;
    theAchievement = achievement;
    haveAchiement = true;
}

void GuiAchievement::updateAchievementWindowScale()
{
    glViewport(0, 0, theGame->displayWidth, theGame->displayHeight);
    glMatrixMode(5889);
    glLoadIdentity();
    glMatrixMode(5888);
    glLoadIdentity();
    achievementWindowWidth = theGame->displayWidth;
    achievementWindowHeight = theGame->displayHeight;
    ScaledResolution scaledresolution(*theGame->gameSettings, theGame->displayWidth, theGame->displayHeight);
    achievementWindowWidth = scaledresolution.getScaledWidth();
    achievementWindowHeight = scaledresolution.getScaledHeight();
    glClear(256);
    glMatrixMode(5889);
    glLoadIdentity();
    glOrtho(0.0, achievementWindowWidth, achievementWindowHeight, 0.0, 1000.0, 3000.0);
    glMatrixMode(5888);
    glLoadIdentity();
    glTranslatef(0.0f, 0.0f, -2000.0f);
}

void GuiAchievement::updateAchievementWindow()
{
    if (theAchievement == nullptr || achievementTime == 0LL)
    {
        return;
    }
    long long now = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    double d = static_cast<double>(now - achievementTime) / 3000.0;
    if (!haveAchiement && (d < 0.0 || d > 1.0))
    {
        achievementTime = 0LL;
        return;
    }
    updateAchievementWindowScale();
    glDisable(2929);
    glDepthMask(false);
    double d1 = d * 2.0;
    if (d1 > 1.0)
    {
        d1 = 2.0 - d1;
    }
    d1 *= 4.0;
    d1 = 1.0 - d1;
    if (d1 < 0.0)
    {
        d1 = 0.0;
    }
    d1 *= d1;
    d1 *= d1;
    int i = achievementWindowWidth - 160;
    int j = 0 - static_cast<int>(d1 * 36.0);
    int k = theGame->renderEngine->getTexture("/achievement/bg.png");
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glEnable(3553);
    theGame->renderEngine->bindTexture(k);
    glDisable(2896);
    drawTexturedModalRect(i, j, 96, 202, 160, 32);
    if (haveAchiement)
    {
        theGame->fontRenderer->drawSplitString(achievementStatName, i + 30, j + 7, 120, -1);
    }
    else
    {
        theGame->fontRenderer->drawString(achievementGetLocalText, i + 30, j + 7, 0xFFFFFF00);
        theGame->fontRenderer->drawString(achievementStatName, i + 30, j + 18, -1);
    }
    RenderHelper::func_41089_c();
    glDisable(2896);
    glEnable(32826);
    glEnable(2903);
    glEnable(2896);
    itemRender->renderItemIntoGUI(theGame->fontRenderer, theGame->renderEngine, theAchievement->theItemStack, i + 8, j + 8);
    glDisable(2896);
    glDepthMask(true);
    glEnable(2929);
}

} // namespace RevisionEngine
