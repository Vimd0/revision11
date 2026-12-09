#pragma once

#include "client/gui/GuiScreen.h"

namespace RevisionEngine
{

// Pause menu opened during play.
class GuiIngameMenu : public GuiScreen
{
public:
    GuiIngameMenu();
    ~GuiIngameMenu() = default;

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void updateScreen() override;
    void actionPerformed(GuiButton* button) override;

private:
    int updateCounter2;
    int updateCounter;
};

} // namespace RevisionEngine

