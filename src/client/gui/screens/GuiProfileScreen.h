#pragma once

#include "client/gui/GuiScreen.h"

namespace RevisionEngine
{

class GuiButton;
class GuiTextField;

// Edit the player name, pick a skin and preview the player model.
// Reached from the profile button on the title screen.
class GuiProfileScreen : public GuiScreen
{
public:
    explicit GuiProfileScreen(GuiScreen* parent);
    ~GuiProfileScreen() = default;

    void initGui() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void keyTyped(const std::string& c, int keyCode) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;
    void mouseMovedOrUp(int mouseX, int mouseY, int button) override;
    void rotatePreview(float degrees) override;
    void animatePreview(int direction) override;
    float previewRotateDeadzone() const override;
    float previewAnimateDeadzone() const override;
    void shoulderButton(int direction) override;
    bool doesGuiPauseGame() override;
    void actionPerformed(GuiButton* button) override;

private:
    void renderPlayerPreview(int mouseX, int mouseY, float partialTicks);
    bool isInsidePreview(int mouseX, int mouseY) const;
    void cycleSkin(int dir);
    void uploadSkin();

    GuiScreen* parent;
    GuiTextField* nameBox;
    GuiButton* doneButton;
    GuiButton* uploadSkinButton;
    GuiButton* skinLeftButton;
    GuiButton* skinRightButton;
    PlayerSkinPreview preview;
    bool rotatingPreview;
    int lastPreviewMouseX;
};

} // namespace RevisionEngine
