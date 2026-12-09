#pragma once

#include "client/gui/GuiScreen.h"

#include <string>

namespace RevisionEngine
{

class TileEntitySign;

// Sign text editor.
class GuiEditSign : public GuiScreen
{
public:
    explicit GuiEditSign(TileEntitySign* tileentitysign);

    void initGui() override;
    void onGuiClosed() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;

protected:
    void keyTyped(const std::string& c, int keyCode) override;
    void actionPerformed(GuiButton* button) override;

private:
    std::string screenTitle;
    TileEntitySign* entitySign;
    int updateCounter;
    int editLine;
    bool keyboardVisible;
};

} // namespace RevisionEngine
