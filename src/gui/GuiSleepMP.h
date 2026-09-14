#pragma once

#include "GuiChat.h"

namespace RevisionEngine
{

class GuiSleepMP : public GuiChat
{
public:
    GuiSleepMP() = default;
    ~GuiSleepMP() = default;

    void initGui() override;
    void onGuiClosed() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;

protected:
    void keyTyped(char c, int keyCode) override;
    void actionPerformed(GuiButton* button) override;

private:
    void stopSleeping();
};

} // namespace RevisionEngine

