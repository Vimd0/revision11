#pragma once

#include "client/gui/GuiScreen.h"

namespace RevisionEngine
{

// Console-style startup intro: fades the Mojang logo in and out, followed by
// the Vimdo logo, then hands off to the main menu.
class GuiIntro : public GuiScreen
{
public:
    GuiIntro();
    ~GuiIntro() = default;

    void initGui() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void keyTyped(const std::string& c, int keyCode) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;
    bool doesGuiPauseGame() override;

private:
    void advanceStage();
    float currentAlpha() const;
    int currentStageLength() const;
    const char* currentLogo() const;
    int currentLogoSize() const;

    int ticks;
    int stage;
    bool musicStarted;
};

} // namespace RevisionEngine
