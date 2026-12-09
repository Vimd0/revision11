#pragma once

#include "network/NetHandler.h"
#include "util/Random.h"

#include <map>
#include <string>
#include <vector>

namespace RevisionEngine::client
{
class Minecraft;
}

namespace RevisionEngine
{

class Entity;
class GuiSavingLevelString;
class MapStorage;
class NetworkManager;
class Packet0KeepAlive;
class Packet1Login;
class Packet2Handshake;
class Packet3Chat;
class Packet4UpdateTime;
class Packet17Sleep;
class Packet18Animation;
class Packet20NamedEntitySpawn;
class Packet21PickupSpawn;
class Packet22Collect;
class Packet23VehicleSpawn;
class Packet24MobSpawn;
class Packet25EntityPainting;
class Packet26EntityExpOrb;
class Packet28EntityVelocity;
class Packet29DestroyEntity;
class Packet30Entity;
class Packet34EntityTeleport;
class Packet38EntityStatus;
class Packet39AttachEntity;
class Packet40EntityMetadata;
class Packet41EntityEffect;
class Packet42RemoveEntityEffect;
class Packet43Experience;
class Packet50PreChunk;
class Packet51MapChunk;
class Packet52MultiBlockChange;
class Packet53BlockChange;
class Packet54PlayNoteBlock;
class Packet60Explosion;
class Packet61DoorChange;
class Packet70Bed;
class Packet71Weather;
class Packet100OpenWindow;
class Packet101CloseWindow;
class Packet103SetSlot;
class Packet104WindowItems;
class Packet105UpdateProgressbar;
class Packet106Transaction;
class Packet130UpdateSign;
class Packet131MapData;
class Packet200Statistic;
class Packet201PlayerInfo;
class Packet250CustomPayload;
class Packet254ServerPing;
class Packet255KickDisconnect;
class Packet5PlayerInventory;
class Packet6SpawnPosition;
class Packet8UpdateHealth;
class Packet9Respawn;
class Packet10Flying;
class WorldClient;

// Client-side packet handler that updates the local world from the server.
class NetClientHandler : public NetHandler
{
public:
    NetClientHandler(client::Minecraft* minecraft, const std::string& s, int i);
    NetClientHandler(const NetClientHandler&) = delete;
    NetClientHandler& operator=(const NetClientHandler&) = delete;
    ~NetClientHandler() override;

    void addToSendQueue(Packet* packet);
    void func_28117_a(Packet* packet);
    void disconnect();

    std::string field_1209_a;

    void processReadPackets();
    void handleLogin(Packet1Login* packet1login) override;
    void handlePickupSpawn(Packet21PickupSpawn* packet21pickupspawn) override;
    void handleVehicleSpawn(Packet23VehicleSpawn* packet23vehiclespawn) override;
    void handleEntityExpOrb(Packet26EntityExpOrb* packet26entityexporb) override;
    void handleWeather(Packet71Weather* packet71weather) override;
    void handleEntityPainting(Packet25EntityPainting* packet25entitypainting) override;
    void handleEntityVelocity(Packet28EntityVelocity* packet28entityvelocity) override;
    void handleEntityMetadata(Packet40EntityMetadata* packet40entitymetadata) override;
    void handleNamedEntitySpawn(Packet20NamedEntitySpawn* packet20namedentityspawn) override;
    void handleEntityTeleport(Packet34EntityTeleport* packet34entityteleport) override;
    void handleEntity(Packet30Entity* packet30entity) override;
    void handleDestroyEntity(Packet29DestroyEntity* packet29destroyentity) override;
    void handleFlying(Packet10Flying* packet10flying) override;
    void handlePreChunk(Packet50PreChunk* packet50prechunk) override;
    void handleMultiBlockChange(Packet52MultiBlockChange* packet52multiblockchange) override;
    void handleMapChunk(Packet51MapChunk* packet51mapchunk) override;
    void handleBlockChange(Packet53BlockChange* packet53blockchange) override;
    void handleKickDisconnect(Packet255KickDisconnect* packet255kickdisconnect) override;
    void handleErrorMessage(const std::string& s, const std::vector<std::string>& arguments) override;
    void handleCollect(Packet22Collect* packet22collect) override;
    void handleChat(Packet3Chat* packet3chat) override;
    void handleArmAnimation(Packet18Animation* packet18animation) override;
    void handleSleep(Packet17Sleep* packet17sleep) override;
    void handleHandshake(Packet2Handshake* packet2handshake) override;
    void handleMobSpawn(Packet24MobSpawn* packet24mobspawn) override;
    void handleUpdateTime(Packet4UpdateTime* packet4updatetime) override;
    void handleSpawnPosition(Packet6SpawnPosition* packet6spawnposition) override;
    void handleAttachEntity(Packet39AttachEntity* packet39attachentity) override;
    void handleEntityStatus(Packet38EntityStatus* packet38entitystatus) override;
    void handleHealth(Packet8UpdateHealth* packet8updatehealth) override;
    void handleExperience(Packet43Experience* packet43experience) override;
    void handleRespawn(Packet9Respawn* packet9respawn) override;
    void handleExplosion(Packet60Explosion* packet60explosion) override;
    void handleOpenWindow(Packet100OpenWindow* packet100openwindow) override;
    void handleSetSlot(Packet103SetSlot* packet103setslot) override;
    void handleContainerTransaction(Packet106Transaction* packet106transaction) override;
    void handleWindowItems(Packet104WindowItems* packet104windowitems) override;
    void handleUpdateSign(Packet130UpdateSign* packet130updatesign) override;
    void handleUpdateProgressbar(Packet105UpdateProgressbar* packet105updateprogressbar) override;
    void handlePlayerInventory(Packet5PlayerInventory* packet5playerinventory) override;
    void handleCloseWindow(Packet101CloseWindow* packet101closewindow) override;
    void handleNotePlay(Packet54PlayNoteBlock* packet54playnoteblock) override;
    void handleBed(Packet70Bed* packet70bed) override;
    void handleItemData(Packet131MapData* packet131mapdata) override;
    void handleDoorChange(Packet61DoorChange* packet61doorchange) override;
    void handleStatistic(Packet200Statistic* packet200statistic) override;
    void handleEntityEffect(Packet41EntityEffect* packet41entityeffect) override;
    void handleRemoveEntityEffect(Packet42RemoveEntityEffect* packet42removeentityeffect) override;
    bool isServerHandler() override;
    bool canProcessPacket(Packet* packet) const override;
    void handlePlayerInfo(Packet201PlayerInfo* packet201playerinfo) override;
    void handleKeepAlive(Packet0KeepAlive* packet0keepalive) override;
    void handleServerPing(Packet254ServerPing* packet254serverping) override;
    void func_44028_a(Packet250CustomPayload* packet250custompayload) override;

private:
    Entity* getEntityByID(int i);

    bool disconnected;
    bool loginReceived;
    bool serverSpawnKnown;
    int serverSpawnX;
    int serverSpawnY;
    int serverSpawnZ;
    NetworkManager* netManager;
    client::Minecraft* mc;
    WorldClient* worldClient;
    bool field_1210_g;
    MapStorage* mapStorage;
    std::map<std::string, GuiSavingLevelString*> playerInfoMap;
    std::vector<GuiSavingLevelString*> playerNames;
    int currentServerMaxPlayers;
    util::Random rand;
};

} // namespace RevisionEngine