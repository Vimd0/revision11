#pragma once

#include "client/gui/GuiScreen.h"

#include <string>

namespace RevisionEngine
{

class GuiButton;

class GuiShareToLan : public GuiScreen
{
public:
    explicit GuiShareToLan(GuiScreen* parentScreen);

    void initGui() override;
    void actionPerformed(GuiButton* button) override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;

private:
    void updateButtons();

    GuiScreen* parentScreen;
    GuiButton* buttonAllowCommandsToggle;
    GuiButton* buttonGameMode;
    std::string gameMode;
    bool allowCommands;
};

} // namespace RevisionEngine