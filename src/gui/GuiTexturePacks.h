#pragma once

#include "GuiScreen.h"

#include <string>

namespace RevisionEngine
{

class GuiButton;
class GuiTexturePackSlot;

namespace util
{
class GameSettings;
}
class GuiTexturePacks : public GuiScreen
{
public:
    GuiTexturePacks(GuiScreen* parent);
    GuiTexturePacks(GuiScreen* parent, util::GameSettings* gamesettings);
    virtual ~GuiTexturePacks() = default;

    void initGui() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;
    void mouseClickMove(int mouseX, int mouseY, int clickedButton, long timeSinceLastClick) override;
    void mouseMovedOrUp(int mouseX, int mouseY, int button) override;

protected:
    void actionPerformed(GuiButton* button) override;

private:
    GuiScreen* guiScreen;
    int refreshTimer;
    std::string fileLocation;
    GuiTexturePackSlot* guiTexturePackSlot;
};

} // namespace RevisionEngine
