#pragma once

#include "GuiScreen.h"

#include <string>

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class NetClientHandler;

// connecting to a multiplayer server. Shows a "Connecting..." or "Authorizing..."
// message. Networking (ThreadConnectToServer, NetClientHandler) is not implemented yet.
// Is drawable, but will immediately show a cancel button.
class GuiConnecting : public GuiScreen
{
public:
    GuiConnecting(client::Minecraft* minecraft, const std::string& host, int port);
    ~GuiConnecting() = default;

    void initGui() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;

protected:
    void keyTyped(char c, int keyCode) override;
    void actionPerformed(GuiButton* button) override;

private:
    NetClientHandler* clientHandler;
    bool cancelled;
    std::string host;
    int port;
};

} // namespace RevisionEngine

