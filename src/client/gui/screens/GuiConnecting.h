#pragma once

#include "client/gui/GuiScreen.h"
#include "client/multiplayer/ThreadConnectToServer.h"

#include <memory>
#include <string>

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class NetClientHandler;

// connecting to a multiplayer server. Shows a "Connecting..." or "Authorizing..."
// message while ThreadConnectToServer establishes a NetClientHandler on a worker thread.
// Pumps incoming packets each update.
class GuiConnecting : public GuiScreen
{
public:
    GuiConnecting(client::Minecraft* minecraft, const std::string& host, int port);
    ~GuiConnecting() override = default;

    void initGui() override;
    void updateScreen() override;
    void drawScreen(int mouseX, int mouseY, float partialTicks) override;

protected:
    void keyTyped(const std::string& c, int keyCode) override;
    void actionPerformed(GuiButton* button) override;

private:
    std::shared_ptr<GuiConnectingState> state;
    std::string host;
    int port;
};

} // namespace RevisionEngine