#pragma once

#include "client/gui/GuiScreen.h"

#include <string>

namespace RevisionEngine
{

class GuiButton;
class GuiTexturePackSlot;
class TexturePackBase;

namespace util
{
class GameSettings;
}
// Texture pack selection screen.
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
    void scrollScreen(float amount) override;
    void noteTexturePackApplied();

protected:
    void actionPerformed(GuiButton* button) override;

private:
    GuiScreen* guiScreen;
    int refreshTimer;
    std::string fileLocation;
    GuiTexturePackSlot* guiTexturePackSlot;
    TexturePackBase* packAtOpen;
};

} // namespace RevisionEngine
