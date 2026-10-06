#pragma once

#include "GuiScreen.h"

#include <string>

namespace RevisionEngine::util
{
class GameSettings;
}

namespace RevisionEngine
{

class GuiMiscellaneous : public GuiScreen
{
public:
    GuiMiscellaneous(GuiScreen* parent, util::GameSettings* gamesettings);
    ~GuiMiscellaneous() = default;

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void actionPerformed(GuiButton* button) override;

private:
    GuiScreen* parentGuiScreen;
    std::string screenTitle;
    util::GameSettings* guiGameSettings;
};

} // namespace RevisionEngine