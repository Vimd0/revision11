#include "server/LanServerManager.h"
#include <cstdio>

#include "platform/AppPlatform.h"

#include "world/entity/player/EntityOtherPlayerMP.h"
#include "network/NetworkManager.h"
#include "network/packet/Packet255KickDisconnect.h"
#include "network/packet/Packet29DestroyEntity.h"
#include "network/packet/Packet3Chat.h"
#include "network/packet/Packet53BlockChange.h"
#include "network/Socket.h"
#include "network/NetServerHandler.h"
#include "server/ThreadLanServerPing.h"

#include <stdexcept>
#include <string>

namespace RevisionEngine
{

LanServerManager::LanServerManager() : port(0), running(false)
{
}

LanServerManager::~LanServerManager()
{
    terminate();
}

std::string LanServerManager::start(const std::string& motd, const LanServerContext& newContext)
{
    if (running)
    {
        return address;
    }

    context = newContext;

    std::unique_ptr<Socket> listener = std::make_unique<Socket>();
    try
    {
        listener->listen(0);
    }
    catch (const std::runtime_error&)
    {
        return "";
    }

    listenerSocket = std::move(listener);
    port = listenerSocket->getLocalPort();
    address = "127.0.0.1:" + std::to_string(port);

    ThreadLanServerPing::start(motd, address);

    listenThread = std::make_unique<ServerListenThread>(listenerSocket.get(), [this](std::unique_ptr<Socket> client)
    {
        if (client == nullptr)
        {
            return;
        }
        std::lock_guard<std::mutex> lock(acceptMutex);
        pendingAccepts.push_back(std::move(client));
    });
    if (!listenThread->start())
    {
        ThreadLanServerPing::stop();
        listenerSocket.reset();
        listenThread.reset();
        address.clear();
        port = 0;
        return "";
    }

    running = true;
    return address;
}

void LanServerManager::terminate()
{
    if (tickDepth > 0)
    {
        stopRequested = true;
        return;
    }
    if (listenThread != nullptr)
    {
        listenThread->stop();
        listenThread.reset();
    }
    ThreadLanServerPing::stop();

    for (auto& connection : activeConnections)
    {
        connection->sendPacket(new Packet255KickDisconnect("Server closed"));
        connection->disconnect();
    }
    activeConnections.clear();
    {
        std::lock_guard<std::mutex> lock(playerNumberMutex);
        playerNumbers.clear();
        nextPlayerNumber = 1;
    }

    {
        std::lock_guard<std::mutex> lock(acceptMutex);
        pendingAccepts.clear();
    }

    listenerSocket.reset();
    port = 0;
    address.clear();
    running = false;
}

void LanServerManager::tick()
{
    if (!running)
    {
        return;
    }
    static int probe = 0;
    if (++probe % 120 == 0)
    {
        REV11_LOG_DEBUG("[listen] tick probe running=1 bound=%d port=%u active=%d pending=%d\n", (listenerSocket != nullptr && listenerSocket->isListening()) ? 1 : 0, static_cast<unsigned>(port), static_cast<int>(activeConnections.size()), static_cast<int>(pendingAccepts.size()));
    }
    serviceAcceptQueue();
    {
        struct TickGuard
        {
            int& depth;
            ~TickGuard() { --depth; }
        } guard{tickDepth};
        ++tickDepth;

        for (auto it = activeConnections.begin(); it != activeConnections.end();)
        {
            NetServerHandler* handler = it->get();
            EntityOtherPlayerMP* entity = handler->getPlayerEntity();
            if (!handler->tick())
            {
                if (entity != nullptr && entity->isDead)
                {
                    const int entityId = entity->entityId;
                    forEachOtherHandler(handler, [entityId](NetServerHandler* other) { Packet29DestroyEntity* packet = new Packet29DestroyEntity(); packet->entityId = entityId; other->sendPacket(packet); });
                }
                it = activeConnections.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }

    if (stopRequested)
    {
        stopRequested = false;
        terminate();
    }
}

void LanServerManager::serviceAcceptQueue()
{
    for (;;)
    {
        std::unique_ptr<Socket> client;
        {
            std::lock_guard<std::mutex> lock(acceptMutex);
            if (pendingAccepts.empty())
            {
                return;
            }
            client = std::move(pendingAccepts.front());
            pendingAccepts.pop_front();
        }
        activeConnections.push_back(std::make_unique<NetServerHandler>(this, std::move(client), context.world));
    }
}

bool LanServerManager::isRunning() const
{
    return running;
}

unsigned short LanServerManager::getPort() const
{
    return port;
}

EntityPlayer* LanServerManager::getHostPlayer() const
{
    return context.hostPlayer;
}

World* LanServerManager::getWorld() const
{
    return context.world;
}

int LanServerManager::getServerMode() const
{
    return context.serverMode;
}

bool LanServerManager::isAllowCommands() const
{
    return context.allowCommands;
}

ServerConfigurationManager* LanServerManager::getConfigurationManager() const
{
    return configurationManager;
}

void LanServerManager::setConfigurationManager(ServerConfigurationManager* manager)
{
    configurationManager = manager;
}

void LanServerManager::printToHostChat(const std::string& line)
{
    if (context.chatHook)
    {
        context.chatHook(line);
    }
}

void LanServerManager::broadcastChat(const std::string& message)
{
    forEachHandler([&message](NetServerHandler* handler)
    {
        Packet3Chat* packet = new Packet3Chat();
        packet->message = message;
        handler->sendPacket(packet);
    });
}

void LanServerManager::broadcastBlockChange(int x, int y, int z, int type, int metadata)
{
    forEachHandler([x, y, z, type, metadata](NetServerHandler* handler)
    {
        Packet53BlockChange* packet = new Packet53BlockChange();
        packet->xPosition = x;
        packet->yPosition = y;
        packet->zPosition = z;
        packet->type = type;
        packet->metadata = metadata;
        handler->sendPacket(packet);
    });
}

int LanServerManager::allocatePlayerNumber(const std::string& username)
{
    std::lock_guard<std::mutex> lock(playerNumberMutex);
    auto it = playerNumbers.find(username);
    if (it != playerNumbers.end())
    {
        return it->second;
    }
    const int number = nextPlayerNumber++;
    playerNumbers[username] = number;
    return number;
}

void LanServerManager::forEachHandler(const std::function<void(NetServerHandler*)>& fn) const
{
    for (const auto& connection : activeConnections)
    {
        fn(connection.get());
    }
}

void LanServerManager::forEachOtherHandler(const NetServerHandler* except, const std::function<void(NetServerHandler*)>& fn) const
{
    for (const auto& connection : activeConnections)
    {
        if (connection.get() != except)
        {
            fn(connection.get());
        }
    }
}

} // namespace RevisionEngine