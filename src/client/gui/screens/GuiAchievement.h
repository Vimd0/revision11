#pragma once

#include "client/gui/Gui.h"
#include <string>

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class Achievement;
class RenderItem;

// Draws achievement and statistic toasts in the corner of the screen.
class GuiAchievement : public Gui
{
public:
    GuiAchievement(client::Minecraft* minecraft);

    void queueTakenAchievement(Achievement* achievement);
    void queueAchievementInformation(Achievement* achievement);
    void updateAchievementWindow();

private:
    void updateAchievementWindowScale();

    client::Minecraft* theGame;
    int achievementWindowWidth;
    int achievementWindowHeight;
    std::string achievementGetLocalText;
    std::string achievementStatName;
    Achievement* theAchievement;
    long long achievementTime;
    RenderItem* itemRender;
    bool haveAchiement;
};

} // namespace RevisionEngine
