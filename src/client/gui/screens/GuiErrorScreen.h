#pragma once

#include "client/gui/GuiScreen.h"

namespace RevisionEngine
{

class GuiButton;

// Generic screen that shows a fatal error message.
class GuiErrorScreen : public GuiScreen
{
public:
    GuiErrorScreen();
    virtual ~GuiErrorScreen() = default;

    void initGui() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;

protected:
    void actionPerformed(GuiButton* button) override;
    void keyTyped(const std::string& c, int key) override;

private:
    int field_28098_a;
};

} // namespace RevisionEngine
