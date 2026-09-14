#pragma once

#include "GuiScreen.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

class GuiDisconnected : public GuiScreen
{
public:
    GuiDisconnected(const std::string& errorMessage, const std::string& errorDetail);
    ~GuiDisconnected() = default;

    void initGui() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;

protected:
    void keyTyped(char c, int keyCode) override;
    void actionPerformed(GuiButton* button) override;

private:
    std::string errorMessage;
    std::string errorDetail;
};

} // namespace RevisionEngine

