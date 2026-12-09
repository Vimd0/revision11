#pragma once

#include "client/gui/GuiScreen.h"

#include <string>
#include <vector>

namespace RevisionEngine
{

// Error screen shown after the client disconnects from a server.
class GuiDisconnected : public GuiScreen
{
public:
    GuiDisconnected(GuiScreen* parentScreen, const std::string& errorMessageKey, const std::string& errorDetailKey, const std::vector<std::string>& formatArgs);
    ~GuiDisconnected() = default;

    void initGui() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;

protected:
    void keyTyped(const std::string& c, int keyCode) override;
    void actionPerformed(GuiButton* button) override;

private:
    GuiScreen* parentIn;
    std::string errorMessage;
    std::string errorDetail;
    std::vector<std::string> formatArgs;
    std::vector<std::string> detailLines;
};

} // namespace RevisionEngine
