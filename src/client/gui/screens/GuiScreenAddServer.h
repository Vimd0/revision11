#pragma once

#include "client/gui/GuiScreen.h"

#include <string>

namespace RevisionEngine
{

class GuiTextField;

// Screen that adds or edits a multiplayer server entry.
class GuiScreenAddServer : public GuiScreen
{
public:
    GuiScreenAddServer(GuiScreen* parent, class ServerNBTStorage* server);
    ~GuiScreenAddServer() = default;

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
    GuiTextField* serverName;
    GuiTextField* serverAddress;
    class ServerNBTStorage* serverNBTStorage;
};

} // namespace RevisionEngine

