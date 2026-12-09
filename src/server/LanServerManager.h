#pragma once

#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "server/ServerListenThread.h"

namespace RevisionEngine
{

class EntityPlayer;
class NetServerHandler;
class ServerConfigurationManager;
class Socket;
class World;

// Shared state for the LAN advertise and discovery threads.
struct LanServerContext
{
    World* world = nullptr;
    EntityPlayer* hostPlayer = nullptr;
    int serverMode = 0;
    bool allowCommands = false;
    std::function<void(const std::string&)> chatHook;
};

// Publishes the integrated server to the LAN and tracks clients.
class LanServerManager
{
public:
    LanServerManager();
    ~LanServerManager();

    std::string start(const std::string& motd, const LanServerContext& context);

    void terminate();
    void tick();

    bool isRunning() const;
    unsigned short getPort() const;

    EntityPlayer* getHostPlayer() const;
    int getServerMode() const;
    bool isAllowCommands() const;

    ServerConfigurationManager* getConfigurationManager() const;
    void setConfigurationManager(ServerConfigurationManager* manager);
    void printToHostChat(const std::string& line);
    void broadcastChat(const std::string& message);
    void broadcastBlockChange(int x, int y, int z, int type, int metadata);
    int allocatePlayerNumber(const std::string& username);
    void forEachHandler(const std::function<void(NetServerHandler*)>& fn) const;
    void forEachOtherHandler(const NetServerHandler* except, const std::function<void(NetServerHandler*)>& fn) const;

private:
    void serviceAcceptQueue();

    std::unique_ptr<Socket> listenerSocket;
    std::unique_ptr<ServerListenThread> listenThread;
    unsigned short port;
    bool running;
    std::string address;

    LanServerContext context;
    ServerConfigurationManager* configurationManager = nullptr;
    std::vector<std::unique_ptr<NetServerHandler>> activeConnections;
    std::deque<std::unique_ptr<Socket>> pendingAccepts;
    std::mutex acceptMutex;
    std::mutex playerNumberMutex;
    std::map<std::string, int> playerNumbers;
    int nextPlayerNumber = 1;
    int tickDepth = 0;
    bool stopRequested = false;
};

} // namespace RevisionEngine