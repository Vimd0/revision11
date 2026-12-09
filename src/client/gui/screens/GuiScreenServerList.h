#pragma once

#include "client/gui/GuiScreen.h"

#include <string>

namespace RevisionEngine
{

class GuiTextField;

// Screen that asks for a server address before joining.
class GuiScreenServerList : public GuiScreen
{
public:
    GuiScreenServerList(GuiScreen* parent, class ServerNBTStorage* server);
    ~GuiScreenServerList() = default;

    void initGui() override;
    void onGuiClosed() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;

protected:
    void keyTyped(const std::string& c, int keyCode) override;
    void actionPerformed(GuiButton* button) override;
    void mouseClicked(int mouseX, int mouseY, int button) override;

private:
    GuiScreen* parentScreen;
    GuiTextField* serverTextField;
    class ServerNBTStorage* serverNBTStorage;
};

} // namespace RevisionEngine

