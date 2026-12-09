#pragma once

#include "client/gui/GuiScreen.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

class FontRenderer;
class Tessellator;

// End credits screen.
class GuiWinGame : public GuiScreen
{
public:
    GuiWinGame();
    explicit GuiWinGame(bool creditsOnlyMode);
    virtual ~GuiWinGame() = default;

    void initGui() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;

    bool doesGuiPauseGame() override;

protected:
    void keyTyped(const std::string& c, int key) override;
    void actionPerformed(GuiButton* button) override;

private:
    void func_41041_e();
    void func_41040_b(int mouseX, int mouseY, float partialTicks);
    float contentScrollTicks() const;

    int updateCounter;
    std::vector<std::string> field_41044_b;
    std::vector<int> field_41045_c;
    int field_41042_d;
    float field_41043_e;
    bool creditsOnly;
    bool trailerStarted;
};

} // namespace RevisionEngine
