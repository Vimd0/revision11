#pragma once

#include "client/gui/GuiScreen.h"

#include <random>
#include <string>
#include <vector>

namespace RevisionEngine
{

class Block;
class GuiButton;
class ModelBiped;

// Title screen with the main menu buttons.
class GuiMainMenu : public GuiScreen
{
public:
    GuiMainMenu();
    ~GuiMainMenu() = default;

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void updateScreen() override;
    void keyTyped(const std::string& c, int keyCode) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;
    void mouseMovedOrUp(int mouseX, int mouseY, int button) override;
    void rotatePreview(float degrees) override;
    void animatePreview(int direction) override;
    float previewRotateDeadzone() const override;
    float previewAnimateDeadzone() const override;
    bool doesGuiPauseGame() override;
    void actionPerformed(GuiButton* button) override;

private:
    struct LetterBlock
    {
        float y = 0.0f;
        float yO = 0.0f;
        float ya = 0.0f;
    };

    void renderSkybox(int mouseX, int mouseY, float partialTicks);
    void func_35355_b(int mouseX, int mouseY, float partialTicks);
    void rotateAndBlurSkybox(float partialTicks);
    void renderMinecraftLogo(float partialTicks, float idleShift);
    bool isInsidePreview(int mouseX, int mouseY) const;
    bool isInsideLogo(int mouseX, int mouseY) const;
    void drawNotice();
    void tickLogo();

    void resetIdleTimer();
    float idleLogoEase() const;
    float idleLogoShift() const;

    float updateCounter;
    std::string splashText;
    std::string noticeText;
    GuiButton* multiplayerButton;
    int field_35357_f;
    int viewportTexture;
    static std::mt19937 rand;
    std::vector<std::vector<LetterBlock>> letterBlocks;
    int logoWidth;
    bool rareLogo;
    PlayerSkinPreview preview;
    bool rotatingPreview;
    int lastPreviewMouseX;

    float idleTicks;
    float idleFade;
    double lastIdleFrameTime;
    bool hasLastMouse;
    int lastMouseX;
    int lastMouseY;
};

} // namespace RevisionEngine

