#pragma once

#include "client/gui/GuiScreen.h"

#include <string>

namespace RevisionEngine::util
{
    class GameSettings;
}

namespace RevisionEngine
{

// Key binding settings screen.
class GuiControls : public GuiScreen
{
public:
    GuiControls(GuiScreen* parent, util::GameSettings* gamesettings);
    ~GuiControls() = default;

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void actionPerformed(GuiButton* button) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;
    void keyTyped(const std::string& c, int keyCode) override;

private:
    GuiScreen* parentScreen;
    std::string screenTitle;
    util::GameSettings* options;
    int buttonId;  // index of binding being rebound, or -1 if none
};

} // namespace RevisionEngine

