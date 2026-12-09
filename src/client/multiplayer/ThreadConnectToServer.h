#pragma once

#include <memory>
#include <mutex>
#include <string>

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class NetClientHandler;

// Shared connection state for the background connect thread.
struct GuiConnectingState
{
    std::mutex mutex;
    NetClientHandler* handler;
    bool cancelled;
    bool hasError;
    std::string error;

    GuiConnectingState() : handler(nullptr), cancelled(false), hasError(false)
    {
    }
};

// Background thread that connects to a multiplayer server.
class ThreadConnectToServer
{
public:
    ThreadConnectToServer(client::Minecraft* minecraft, const std::string& s, int i,
        std::shared_ptr<GuiConnectingState> state);

    // Spawns the connection worker and deletes this object.
    void start();

private:
    client::Minecraft* mc;
    std::string hostName;
    int port;
    std::shared_ptr<GuiConnectingState> state;
};

} // namespace RevisionEngine