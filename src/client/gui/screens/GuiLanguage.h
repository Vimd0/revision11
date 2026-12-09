#pragma once

#include "client/gui/GuiScreen.h"

#include <string>

namespace RevisionEngine::util
{
    class GameSettings;
}

namespace RevisionEngine
{

class GuiSmallButton;
class GuiSlotLanguage;

// Language selection screen.
class GuiLanguage : public GuiScreen
{
public:
    GuiLanguage(GuiScreen* parent, util::GameSettings* gamesettings);
    ~GuiLanguage() = default;

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void updateScreen() override;
    void actionPerformed(GuiButton* button) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;
    void mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick) override;
    void mouseMovedOrUp(int mouseX, int mouseY, int button) override;
    void scrollScreen(float amount) override;

    // Accessors used by GuiSlotLanguage (Java's static package-private
    // func_44005_a / func_46028_b accessors).
    util::GameSettings* getGameSettings() const { return gameSettings; }
    GuiSmallButton* getDoneButton() const { return doneButton; }

private:
    GuiScreen* parentScreen;
    int refreshCounter;
    GuiSlotLanguage* slotLanguage;
    util::GameSettings* gameSettings;
    GuiSmallButton* doneButton;
};

} // namespace RevisionEngine

