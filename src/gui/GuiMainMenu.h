#pragma once

#include "GuiScreen.h"

#include <random>
#include <string>

namespace RevisionEngine
{

class GuiButton;

class GuiMainMenu : public GuiScreen
{
public:
    GuiMainMenu();
    ~GuiMainMenu() = default;

    void initGui() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void updateScreen() override;
    void keyTyped(const std::string& c, int keyCode) override;
    bool doesGuiPauseGame() override;
    void actionPerformed(GuiButton* button) override;

private:
    void renderSkybox(int mouseX, int mouseY, float partialTicks);
    void func_35355_b(int mouseX, int mouseY, float partialTicks);
    void rotateAndBlurSkybox(float partialTicks);

    float updateCounter;
    std::string splashText;
    GuiButton* multiplayerButton;
    int field_35357_f;
    int viewportTexture;
    static std::mt19937 rand;
};

} // namespace RevisionEngine

