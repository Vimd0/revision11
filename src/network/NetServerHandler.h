#pragma once

#include "network/command/ICommandSender.h"
#include "network/NetHandler.h"
#include "network/NetworkManager.h"

#include <cstdint>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace RevisionEngine
{

class Entity;
class Container;
class EntityOtherPlayerMP;
class ItemStack;
class LanServerManager;
class TileEntity;
class World;

class NetServerHandler : public NetHandler, public ICommandSender
{
public:
    enum class ConnectionState
    {
        WaitingForHandshake,
        WaitingForLogin,
        StreamingChunks,
        Playing,
        Closed
    };

    NetServerHandler(LanServerManager* server, std::unique_ptr<Socket> socket, World* world);
    ~NetServerHandler() override;

    NetServerHandler(const NetServerHandler&) = delete;
    NetServerHandler& operator=(const NetServerHandler&) = delete;

    bool isServerHandler() override;

    void handleErrorMessage(const std::string& s, const std::vector<std::string>& arguments) override;
    void handleKeepAlive(Packet0KeepAlive* packet0keepalive) override;
    void handleHandshake(Packet2Handshake* packet2handshake) override;
    void handleLogin(Packet1Login* packet1login) override;
    void handleFlying(Packet10Flying* packet10flying) override;
    void handleChat(Packet3Chat* packet3chat) override;
    void handleBlockDig(Packet14BlockDig* packet14blockdig) override;
    void handlePlace(Packet15Place* packet15place) override;
    void handleBlockItemSwitch(Packet16BlockItemSwitch* packet16blockitemswitch) override;
    void handleUseEntity(Packet7UseEntity* packet7useentity) override;
    void handleCloseWindow(Packet101CloseWindow* packet101closewindow) override;
    void handleWindowClick(Packet102WindowClick* packet102windowclick) override;
    void handleArmAnimation(Packet18Animation* packet18animation) override;
    void handleEntityAction(Packet19EntityAction* packet19entityaction) override;
    void handleRespawn(Packet9Respawn* packet9respawn) override;
    void handleKickDisconnect(Packet255KickDisconnect* packet255kickdisconnect) override;

    std::string getCommandSenderName() const override;
    void sendChatToPlayer(const std::string& s) override;
    bool canCommandSenderUseCommand(int level, const std::string& commandName) override;
    ChunkCoordinates getPlayerCoordinates() const override;
    World* getEntityWorld() const override;

    bool tick();

    const std::string& getUsername() const;
    EntityOtherPlayerMP* getPlayerEntity() const;
    bool isInWorld() const;

    const std::string& getRemoteIp() const
    {
        return remoteIp;
    }

    void sendPacket(Packet* packet);
    void disconnect();
    void kickPlayerFromServer(const std::string& reason);

private:
    void sendHandshake();
    void buildChunkQueue(int centerX, int centerZ);
    void unloadDistantChunks(int centerX, int centerZ);
    void sendChunk(int chunkX, int chunkZ);
    void completeLoginToClient();
    void announcePlayer();
    void broadcastThisPlayerMovement();
    void broadcastHostPlayerMovement();
    void closeConnection();
    void reapplyClientPosition();
    void tryBreakBlock(int x, int y, int z);
    Entity* findEntityById(int entityId) const;

    void syncWorldEntities();
    void sendEntityTeleport(Entity* entity);
    void sendEntityMove(Entity* entity, int lastX, int lastY, int lastZ, int lastYaw, int lastPitch);

    void tryOpenBlockWindow(int x, int y, int z, int blockId);
    void openContainerWindow(int windowId, int inventoryType, const std::string& title, int slotCount);
    void closeContainerWindow();
    void sendWindowItems(int windowId, Container* container);
    void sendSlot(int windowId, int slot, ItemStack* stack);
    void tickOpenContainer();

    std::set<int> trackedEntities;
    std::map<int, std::tuple<int, int, int, int, int>> trackedPositions;
    int entitySyncCounter;

    // Open remote window state.
    Container* openContainer;
    TileEntity* openTileEntity;
    int openWindowId;
    int nextWindowId;

    static std::int8_t toAngleByte(float f);

    LanServerManager* server;
    World* world;
    std::unique_ptr<NetworkManager> netManager;
    std::string username;
    std::string remoteIp;
    int playerNumber;
    int requestedSkin;
    EntityOtherPlayerMP* playerEntity;
    ConnectionState state;
    int ticksExisted;
    int ticksSinceLastKeepAlive;

    std::vector<std::pair<int, int>> chunkQueue;
    std::size_t chunkIndex;
    std::set<std::pair<int, int>> sentChunks;
    int lastChunkCenterX;
    int lastChunkCenterZ;
    int streamedChunkCount;
    bool loginSent;

    double clientX;
    double clientY;
    double clientZ;
    float clientYaw;
    float clientPitch;
    bool clientOnGround;

    int lastMyX;
    int lastMyY;
    int lastMyZ;
    int lastHostX;
    int lastHostY;
    int lastHostZ;
    std::int8_t lastMyYaw;
    std::int8_t lastMyPitch;
    std::int8_t lastHostYaw;
    std::int8_t lastHostPitch;
};

} // namespace RevisionEngine