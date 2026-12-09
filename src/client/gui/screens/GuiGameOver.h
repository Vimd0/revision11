#pragma once

#include "client/gui/GuiScreen.h"

namespace RevisionEngine
{

// Death screen with respawn and title screen buttons.
class GuiGameOver : public GuiScreen
{
public:
    GuiGameOver();
    ~GuiGameOver() = default;

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void keyTyped(const std::string& c, int keyCode) override;
    bool doesGuiPauseGame() override;
    void actionPerformed(GuiButton* button) override;
};

} // namespace RevisionEngine

