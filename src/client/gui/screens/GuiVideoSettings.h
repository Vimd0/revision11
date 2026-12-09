#pragma once

#include "client/gui/GuiScreen.h"

#include <string>

namespace RevisionEngine::util
{
    class GameSettings;
}

namespace RevisionEngine
{

// Video and graphics settings screen.
class GuiVideoSettings : public GuiScreen
{
public:
    GuiVideoSettings(GuiScreen* parent, util::GameSettings* gamesettings);
    ~GuiVideoSettings() = default;

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void actionPerformed(GuiButton* button) override;

private:
    GuiScreen* parentGuiScreen;
    std::string screenTitle;
    util::GameSettings* guiGameSettings;
    bool field_40231_d;  // true when JVM is 64-bit (far render distance safe)
};

} // namespace RevisionEngine

