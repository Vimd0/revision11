#include "network/NetServerHandler.h"

#include "world/entity/Entity.h"
#include "client/gui/screens/ChatAllowedCharacters.h"
#include "world/entity/player/EntityOtherPlayerMP.h"
#include "world/entity/player/EntityPlayer.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/item/ItemStack.h"
#include "network/packet/Packet0KeepAlive.h"
#include "network/packet/Packet1Login.h"
#include "network/packet/Packet10Flying.h"
#include "network/packet/Packet14BlockDig.h"
#include "network/packet/Packet15Place.h"
#include "network/packet/Packet16BlockItemSwitch.h"
#include "network/packet/Packet7UseEntity.h"
#include "network/packet/Packet18Animation.h"
#include "network/packet/Packet19EntityAction.h"
#include "network/packet/Packet20NamedEntitySpawn.h"
#include "network/packet/Packet29DestroyEntity.h"
#include "network/packet/Packet3Chat.h"
#include "network/packet/Packet38EntityStatus.h"
#include "network/packet/Packet33RelEntityMoveLook.h"
#include "network/packet/Packet34EntityTeleport.h"
#include "network/packet/Packet4UpdateTime.h"
#include "network/packet/Packet5PlayerInventory.h"
#include "network/packet/Packet50PreChunk.h"
#include "network/packet/Packet51MapChunk.h"
#include "network/packet/Packet53BlockChange.h"
#include "network/packet/Packet6SpawnPosition.h"
#include "network/packet/Packet9Respawn.h"
#include "network/packet/Packet201PlayerInfo.h"
#include "network/packet/Packet255KickDisconnect.h"
#include "network/packet/Packet2Handshake.h"
#include "network/packet/Packet21PickupSpawn.h"
#include "network/packet/Packet22Collect.h"
#include "world/entity/projectile/EntityDragonFireball.h"
#include "network/packet/Packet23VehicleSpawn.h"
#include "network/packet/Packet24MobSpawn.h"
#include "network/packet/Packet25EntityPainting.h"
#include "network/packet/Packet40EntityMetadata.h"
#include "network/packet/Packet26EntityExpOrb.h"
#include "network/packet/Packet28EntityVelocity.h"
#include "network/packet/Packet30Entity.h"
#include "network/packet/Packet31RelEntityMove.h"
#include "network/packet/Packet32EntityLook.h"
#include "network/packet/Packet33RelEntityMoveLook.h"
#include "world/entity/item/EntityBoat.h"
#include "world/entity/item/EntityItem.h"
#include "world/entity/EntityLiving.h"
#include "world/entity/item/EntityMinecart.h"
#include "world/entity/EntityMob.h"
#include "world/entity/EntityPainting.h"
#include "world/entity/EntityItemFrame.h"
#include "world/entity/EntityXPOrb.h"
#include "world/inventory/Container.h"
#include "world/inventory/ContainerChest.h"
#include "world/inventory/ContainerFurnace.h"
#include "world/inventory/ContainerWorkbench.h"
#include "world/entity/player/InventoryPlayer.h"
#include "world/inventory/Slot.h"
#include "client/renderer/entity/EnumArt.h"
#include "world/level/block/entity/TileEntityChest.h"
#include "world/level/block/entity/TileEntityFurnace.h"
#include "network/packet/Packet100OpenWindow.h"
#include "network/packet/Packet101CloseWindow.h"
#include "network/packet/Packet102WindowClick.h"
#include "network/packet/Packet103SetSlot.h"
#include "network/packet/Packet104WindowItems.h"
#include "network/packet/Packet105UpdateProgressbar.h"
#include "network/Socket.h"
#include "world/level/block/Block.h"
#include "client/Minecraft.h"
#include "server/LanServerManager.h"
#include "server/ServerConfigurationManager.h"
#include "server/BanEntry.h"
#include "util/MathHelper.h"
#include "world/level/chunk/Chunk.h"
#include "world/level/chunk/ChunkCoordinates.h"
#include "world/level/WorldChunkManager.h"
#include "world/level/EnumWorldType.h"
#include "world/level/chunk/NibbleArray.h"
#include "world/level/World.h"

#include <algorithm>
#include <cstdio>

#include "platform/AppPlatform.h"
#include <utility>

namespace RevisionEngine
{

namespace
{

constexpr int kChunkRadius = 4;
constexpr int kChunksPerTick = 32;
constexpr int kChunksBeforePlay = 9;
constexpr int kChunkDataSize = 16 * 128 * 16;
constexpr int kChunkNibbleSize = kChunkDataSize / 2;

const int kPlaceOffsetX[6] = { 0, 0, 0, 0, -1, 1 };
const int kPlaceOffsetY[6] = { -1, 1, 0, 0, 0, 0 };
const int kPlaceOffsetZ[6] = { 0, 0, -1, 1, 0, 0 };

bool isUsernameTaken(const LanServerManager* lanServer, const NetServerHandler* self, const std::string& candidate)
{
    if (lanServer == nullptr)
    {
        return false;
    }
    const EntityPlayer* host = lanServer->getHostPlayer();
    if (host != nullptr && host->username == candidate)
    {
        return true;
    }
    bool taken = false;
    lanServer->forEachOtherHandler(self, [&taken, &candidate](NetServerHandler* other)
    {
        if (other != nullptr && other->getUsername() == candidate)
        {
            taken = true;
        }
    });
    return taken;
}

std::string makeUniqueUsername(const LanServerManager* lanServer, const NetServerHandler* self, const std::string& base)
{
    if (!isUsernameTaken(lanServer, self, base))
    {
        return base;
    }
    for (int suffix = 2; suffix < 10000; ++suffix)
    {
        const std::string candidate = base + "_(" + std::to_string(suffix) + ")";
        if (!isUsernameTaken(lanServer, self, candidate))
        {
            return candidate;
        }
    }
    return base;
}

} // namespace

NetServerHandler::NetServerHandler(LanServerManager* server, std::unique_ptr<Socket> socket, World* world) : server(server), world(world), netManager(std::make_unique<NetworkManager>(std::move(socket), "LAN Client", this)), playerEntity(nullptr), state(ConnectionState::WaitingForHandshake), ticksExisted(0), ticksSinceLastKeepAlive(0), entitySyncCounter(0), openContainer(nullptr), openTileEntity(nullptr), openWindowId(-1), nextWindowId(1), chunkIndex(0), lastChunkCenterX(0), lastChunkCenterZ(0), streamedChunkCount(0), loginSent(false), clientX(0.0), clientY(0.0), clientZ(0.0), clientYaw(0.0f), clientPitch(0.0f), clientOnGround(true), lastMyX(0), lastMyY(0), lastMyZ(0), lastHostX(0), lastHostY(0), lastHostZ(0), lastMyYaw(0), lastMyPitch(0), lastHostYaw(0), lastHostPitch(0), remoteIp(socket != nullptr ? socket->getRemoteAddress() : std::string()), playerNumber(0), requestedSkin(0)
{
    sendHandshake();
    REV11_LOG_DEBUG("[srv] accepted from %s\n", remoteIp.c_str());
}

NetServerHandler::~NetServerHandler()
{
    closeConnection();
}

bool NetServerHandler::isServerHandler()
{
    return true;
}

void NetServerHandler::sendHandshake()
{
    sendPacket(new Packet2Handshake("-"));
}

void NetServerHandler::disconnect()
{
    if (netManager != nullptr)
    {
        netManager->networkShutdown("disconnect.endOfStream", {});
    }
    closeConnection();
}

void NetServerHandler::sendPacket(Packet* packet)
{
    if (netManager == nullptr || state == ConnectionState::Closed)
    {
        delete packet;
        return;
    }
    netManager->addToSendQueue(packet);
}

const std::string& NetServerHandler::getUsername() const
{
    return username;
}

EntityOtherPlayerMP* NetServerHandler::getPlayerEntity() const
{
    return playerEntity;
}

bool NetServerHandler::isInWorld() const
{
    return state == ConnectionState::Playing && playerEntity != nullptr;
}

void NetServerHandler::handleKeepAlive(Packet0KeepAlive* packet0keepalive)
{
    // Java measures latency here; accepting the reply is enough to keep the
    // activity counters happy on both ends. The joiner echoes our randomId,
    // and GuiDownloadTerrain probes with randomId 0.
    (void)packet0keepalive;
}

void NetServerHandler::handleHandshake(Packet2Handshake* packet2handshake)
{
    if (state != ConnectionState::WaitingForHandshake)
    {
        return;
    }
    username = packet2handshake->username;
    state = ConnectionState::WaitingForLogin;
}

void NetServerHandler::handleLogin(Packet1Login* packet1login)
{
    if (state != ConnectionState::WaitingForLogin)
    {
        return;
    }
    (void)packet1login;
    REV11_LOG_DEBUG("[srv] handleLogin '%s'\n", packet1login->username.c_str());
    if (username.empty())
    {
        username = packet1login->username;
    }
    username = makeUniqueUsername(server, this, username);
    playerNumber = server != nullptr ? server->allocatePlayerNumber(username) : 0;
    requestedSkin = packet1login->playerSkin >= 0 && packet1login->playerSkin <= 9 ? packet1login->playerSkin : 0;

    // ServerConfigurationManager.allowUserToConnect: bans, whitelist, name steal.
    const ServerConfigurationManager* config = server->getConfigurationManager();
    if (config != nullptr)
    {
        std::string denyReason;
        if (config->getBannedPlayers().isBanned(username))
        {
            const BanEntry* entry = config->getBannedPlayers().getEntry(username);
            denyReason = "You are banned from this server!\nReason: " + entry->getBanReason();
            if (!entry->getBanEndDate().empty())
            {
                denyReason += "\nYour ban will be removed on " + BanEntry::formatDate(entry->getBanEndDate());
            }
        }
        else if (!config->isAllowedToLogin(username))
        {
            denyReason = "You are not white-listed on this server!";
        }
        else if (config->getBannedIPs().isBanned(remoteIp))
        {
            const BanEntry* entry = config->getBannedIPs().getEntry(remoteIp);
            denyReason = "Your IP address is banned from this server!\nReason: " + entry->getBanReason();
            if (!entry->getBanEndDate().empty())
            {
                denyReason += "\nYour ban will be removed on " + BanEntry::formatDate(entry->getBanEndDate());
            }
        }
        else if (server->getHostPlayer() != nullptr
            && config->areCommandsAllowed(username)
            && server->getHostPlayer()->username == username)
        {
            // IntegratedPlayerList.allowUserToConnect: "That name is already taken."
            denyReason = "That name is already taken.";
        }
        if (!denyReason.empty())
        {
            netManager->networkShutdown("disconnect.genericReason", { denyReason });
            return;
        }
    }

    EntityPlayer* hostPlayer = server->getHostPlayer();
    if (hostPlayer == nullptr || world == nullptr)
    {
        netManager->networkShutdown("disconnect.genericReason", { "Host session unavailable" });
        return;
    }

    // Spawn guests on the host player's current column. world->getSpawnPoint()
    // can be (0,0) (void) for a world whose spawn was never persisted, which
    // drops every guest into the void before any terrain streams in. The host
    // entity is the authoritative "where the playable terrain is" point.
    const int hostColX = static_cast<int>(std::floor(hostPlayer->posX));
    const int hostColZ = static_cast<int>(std::floor(hostPlayer->posZ));
    const double spawnX = static_cast<double>(hostColX) + 0.5;
    const double spawnZ = static_cast<double>(hostColZ) + 0.5;
    double spawnY = static_cast<double>(world->getTopSolidOrLiquidBlock(hostColX, hostColZ)) + 1.0;
    if (spawnY <= 1.0)
    {
        // Void column: keep the guest at the host's own height instead.
        spawnY = hostPlayer->posY;
    }
    const int spawnBlockY = static_cast<int>(std::floor(spawnY)) - 1;
    playerEntity = new EntityOtherPlayerMP(world, username);
    playerEntity->setPlayerNumber(playerNumber);
    playerEntity->setSkinSelection(requestedSkin);
    playerEntity->applySkin();
    playerEntity->setPositionAndRotation(spawnX, spawnY, spawnZ, 0.0f, 0.0f);
    world->spawnEntityInWorld(playerEntity);

    clientX = spawnX;
    clientY = spawnY;
    clientZ = spawnZ;
    clientYaw = 0.0f;
    clientPitch = 0.0f;

    Packet1Login* login = new Packet1Login();
    login->protocolVersion = hostPlayer->entityId;
    login->mapSeed = world->getWorldSeed();
    login->field_46032_d = EnumWorldType::DEFAULT;
    login->serverMode = server->getServerMode();
    login->worldType = 0;
    login->difficultySetting = static_cast<std::int8_t>(world->difficultySetting);
    login->worldHeight = static_cast<std::int8_t>(128);
    login->maxPlayers = 8;
    login->playerSkin = static_cast<std::int8_t>(requestedSkin);
    login->playerNumber = static_cast<std::int8_t>(playerNumber);
    sendPacket(login);

    sendPacket(new Packet6SpawnPosition(hostColX, spawnBlockY, hostColZ));

    Packet4UpdateTime* updateTime = new Packet4UpdateTime();
    updateTime->time = world->getWorldTime();
    sendPacket(updateTime);

    const int spawnChunkX = hostColX >> 4;
    const int spawnChunkZ = hostColZ >> 4;
    sentChunks.clear();
    chunkQueue.clear();
    chunkIndex = 0;
    streamedChunkCount = 0;
    lastChunkCenterX = spawnChunkX;
    lastChunkCenterZ = spawnChunkZ;
    buildChunkQueue(spawnChunkX, spawnChunkZ);
    state = ConnectionState::StreamingChunks;
}

void NetServerHandler::buildChunkQueue(int centerX, int centerZ)
{
    // Keep whatever is still pending; the client may be mid-stream from an
    // older centre. Re-centring only appends chunks it has not received yet.
    chunkQueue.erase(
        std::remove_if(chunkQueue.begin(), chunkQueue.end(), [&](const std::pair<int, int>& c) {
            return sentChunks.find(c) != sentChunks.end();
        }),
        chunkQueue.end());
    chunkIndex = 0;

    for (int dx = -kChunkRadius; dx <= kChunkRadius; dx++)
    {
        for (int dz = -kChunkRadius; dz <= kChunkRadius; dz++)
        {
            const std::pair<int, int> coord(centerX + dx, centerZ + dz);
            if (sentChunks.find(coord) == sentChunks.end())
            {
                chunkQueue.push_back(coord);
            }
        }
    }
    // Nearest first so the terrain under the player resolves before the rim.
    std::sort(chunkQueue.begin(), chunkQueue.end(),
        [centerX, centerZ](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            const int da = (a.first - centerX) * (a.first - centerX) + (a.second - centerZ) * (a.second - centerZ);
            const int db = (b.first - centerX) * (b.first - centerX) + (b.second - centerZ) * (b.second - centerZ);
            if (da != db)
            {
                return da < db;
            }
            if (a.first != b.first)
            {
                return a.first < b.first;
            }
            return a.second < b.second;
        });
}

void NetServerHandler::unloadDistantChunks(int centerX, int centerZ)
{
    // Release client chunks outside the streaming radius so it stops drawing
    // and re-lighting terrain the player has walked away from.
    for (std::set<std::pair<int, int>>::iterator it = sentChunks.begin(); it != sentChunks.end();)
    {
        const int dx = it->first - centerX;
        const int dz = it->second - centerZ;
        if (dx > kChunkRadius || dx < -kChunkRadius || dz > kChunkRadius || dz < -kChunkRadius)
        {
            Packet50PreChunk* preChunk = new Packet50PreChunk();
            preChunk->xPosition = it->first;
            preChunk->yPosition = it->second;
            preChunk->mode = false;
            sendPacket(preChunk);
            it = sentChunks.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void NetServerHandler::sendChunk(int chunkX, int chunkZ)
{
    Chunk* chunk = world->getChunkFromChunkCoords(chunkX, chunkZ);
    if (chunk == nullptr)
    {
        // Generation failed (or the chunk was unloaded); do not mark it sent,
        // otherwise a re-centred queue would never retry it.
        return;
    }
    sentChunks.insert(std::make_pair(chunkX, chunkZ));
    streamedChunkCount++;

    Packet50PreChunk* preChunk = new Packet50PreChunk();
    preChunk->xPosition = chunkX;
    preChunk->yPosition = chunkZ;
    preChunk->mode = true;
    sendPacket(preChunk);

    std::vector<std::uint8_t> buffer;
    buffer.reserve(static_cast<std::size_t>(kChunkDataSize) + 3 * kChunkNibbleSize);
    buffer.insert(buffer.end(), chunk->blocks, chunk->blocks + kChunkDataSize);
    buffer.insert(buffer.end(), chunk->data->data, chunk->data->data + kChunkNibbleSize);
    buffer.insert(buffer.end(), chunk->blocklightMap->data, chunk->blocklightMap->data + kChunkNibbleSize);
    buffer.insert(buffer.end(), chunk->skylightMap->data, chunk->skylightMap->data + kChunkNibbleSize);

    Packet51MapChunk* mapChunk = new Packet51MapChunk();
    mapChunk->xPosition = chunkX * 16;
    mapChunk->yPosition = 0;
    mapChunk->zPosition = chunkZ * 16;
    mapChunk->xSize = 16;
    mapChunk->ySize = 128;
    mapChunk->zSize = 16;
    mapChunk->chunk = std::move(buffer);
    mapChunk->chunkSize = static_cast<int>(mapChunk->chunk.size());
    // Biome ids ride along with the chunk so the client tints with the host's
    // biomes. Without them the client regenerates its own and flat or
    // custom-biome worlds render the bedrock/void colour as fog.
    WorldChunkManager* biomeMgr = world->getWorldChunkManager();
    if (biomeMgr != nullptr)
    {
        biomeMgr->getBiomeIds(chunkX * 16, chunkZ * 16, mapChunk->biomes);
    }
    sendPacket(mapChunk);
}

void NetServerHandler::completeLoginToClient()
{
    state = ConnectionState::Playing;
    loginSent = true;

    Packet10Flying* flying = new Packet10Flying();
    flying->moving = true;
    flying->rotating = true;
    flying->onGround = true;
    flying->xPosition = clientX;
    flying->yPosition = clientY;
    flying->zPosition = clientZ;
    flying->stance = clientY + 1.62;
    sendPacket(flying);

    if (playerEntity != nullptr)
    {
        lastMyX = static_cast<int>(util::MathHelper::floor_double(playerEntity->posX * 32.0));
        lastMyY = static_cast<int>(util::MathHelper::floor_double(playerEntity->posY * 32.0));
        lastMyZ = static_cast<int>(util::MathHelper::floor_double(playerEntity->posZ * 32.0));
        lastMyYaw = toAngleByte(playerEntity->rotationYaw);
        lastMyPitch = toAngleByte(playerEntity->rotationPitch);
    }
    EntityPlayer* hostPlayer = server->getHostPlayer();
    if (hostPlayer != nullptr)
    {
        lastHostX = static_cast<int>(util::MathHelper::floor_double(hostPlayer->posX * 32.0));
        lastHostY = static_cast<int>(util::MathHelper::floor_double(hostPlayer->posY * 32.0));
        lastHostZ = static_cast<int>(util::MathHelper::floor_double(hostPlayer->posZ * 32.0));
        lastHostYaw = toAngleByte(hostPlayer->rotationYaw);
        lastHostPitch = toAngleByte(hostPlayer->rotationPitch);
    }
    announcePlayer();
}

void NetServerHandler::announcePlayer()
{
    if (playerEntity == nullptr)
    {
        return;
    }
    server->forEachOtherHandler(this, [this](NetServerHandler* other)
    {
        if (playerEntity != nullptr)
        {
            other->sendPacket(new Packet20NamedEntitySpawn(playerEntity));
            // Tell other clients this player joined (tab list / chat tooltip).
            other->sendPacket(new Packet201PlayerInfo(username, true, 0));
        }
    });
    // Java ServerConfigurationManager: the join line goes to every player
    // (including the joiner) as a yellow Packet3Chat, and to the host's HUD.
    server->forEachHandler([this](NetServerHandler* other) {other->sendPacket(new Packet3Chat("\247e" + username + "\247e joined the game."));
    });
    server->printToHostChat("\247e" + username + "\247e joined the game.");
    EntityPlayer* hostPlayer = server->getHostPlayer();
    if (hostPlayer != nullptr)
    {
        sendPacket(new Packet20NamedEntitySpawn(hostPlayer));
        sendPacket(new Packet201PlayerInfo(hostPlayer->username, true, 0));
    }
    server->forEachOtherHandler(this, [this](NetServerHandler* other) {
        EntityOtherPlayerMP* otherPlayer = other->getPlayerEntity();
        if (otherPlayer != nullptr)
        {
            sendPacket(new Packet20NamedEntitySpawn(otherPlayer));
            sendPacket(new Packet201PlayerInfo(other->getUsername(), true, 0));
        }
    });
}

bool NetServerHandler::tick()
{
    if (state == ConnectionState::Closed)
    {
        return false;
    }

    if (netManager != nullptr)
    {
        netManager->processReadPackets();
    }

    if (++ticksSinceLastKeepAlive >= 20)
    {
        ticksSinceLastKeepAlive = 0;
        Packet0KeepAlive* keepAlive = new Packet0KeepAlive();
        keepAlive->randomId = static_cast<int>(ticksExisted) * 31 + 17;
        sendPacket(keepAlive);
    }

    if (state == ConnectionState::StreamingChunks)
    {
        for (int i = 0; i < kChunksPerTick && chunkIndex < chunkQueue.size(); i++)
        {
            sendChunk(chunkQueue[chunkIndex].first, chunkQueue[chunkIndex].second);
            chunkIndex++;
        }
        // Gate on chunks actually sent, not on queue position, so a
        // re-centred queue can never satisfy the gate with stale entries.
        if (streamedChunkCount >= kChunksBeforePlay && !loginSent)
        {
            completeLoginToClient();
        }
    }

    if (state == ConnectionState::Playing && playerEntity != nullptr)
    {
        const int centerX = static_cast<int>(clientX) >> 4;
        const int centerZ = static_cast<int>(clientZ) >> 4;
        if (centerX != lastChunkCenterX || centerZ != lastChunkCenterZ)
        {
            lastChunkCenterX = centerX;
            lastChunkCenterZ = centerZ;
            buildChunkQueue(centerX, centerZ);
            unloadDistantChunks(centerX, centerZ);
        }
        else if (chunkIndex >= chunkQueue.size())
        {
            // Queue drained: re-check occasionally in case a chunk was
            // skipped, so the client is never stranded without a pending send.
            buildChunkQueue(centerX, centerZ);
        }
        for (int i = 0; i < kChunksPerTick && chunkIndex < chunkQueue.size(); i++)
        {
            sendChunk(chunkQueue[chunkIndex].first, chunkQueue[chunkIndex].second);
            chunkIndex++;
        }
    }

    if (state == ConnectionState::Playing && playerEntity != nullptr)
    {
        reapplyClientPosition();
        ticksExisted++;
        broadcastThisPlayerMovement();
        broadcastHostPlayerMovement();
        syncWorldEntities();
        tickOpenContainer();
        if (ticksExisted % 100 == 0)
        {
            Packet10Flying* ping = new Packet10Flying();
            ping->onGround = true;
            sendPacket(ping);
        }
    }

    return state != ConnectionState::Closed;
}

void NetServerHandler::syncWorldEntities()
{
    if (world == nullptr)
    {
        return;
    }
    entitySyncCounter++;

    constexpr int kTeleportThreshold = 4 * 32; // 4 blocks
    std::set<int> seen;

    for (Entity* entity : world->getLoadedEntityList())
    {
        if (entity == nullptr || entity->isDead || entity == playerEntity)
        {
            continue;
        }
        // Host player is rendered via Packet20NamedEntitySpawn at login; the
        // per-tick host movement is relayed separately.
        if (entity == server->getHostPlayer())
        {
            continue;
        }
        seen.insert(entity->entityId);

        auto* item = dynamic_cast<EntityItem*>(entity);
        auto* orb = dynamic_cast<EntityXPOrb*>(entity);
        auto* boat = dynamic_cast<EntityBoat*>(entity);
        auto* minecart = dynamic_cast<EntityMinecart*>(entity);
        auto* painting = dynamic_cast<EntityPainting*>(entity);
        auto* itemFrame = dynamic_cast<EntityItemFrame*>(entity);
        auto* living = dynamic_cast<EntityLiving*>(entity);
        if (item == nullptr && orb == nullptr && boat == nullptr && minecart == nullptr && painting == nullptr && itemFrame == nullptr && living == nullptr)
        {
            continue; // unsupported entity kind
        }

        const bool isNew = trackedEntities.find(entity->entityId) == trackedEntities.end();
        if (isNew)
        {
            if (item != nullptr)
            {
                sendPacket(new Packet21PickupSpawn(item));
            }
            else if (orb != nullptr)
            {
                Packet26EntityExpOrb* orbPacket = new Packet26EntityExpOrb();
                orbPacket->entityId = entity->entityId;
                orbPacket->posX = static_cast<int>(entity->posX * 32.0);
                orbPacket->posY = static_cast<int>(entity->posY * 32.0);
                orbPacket->posZ = static_cast<int>(entity->posZ * 32.0);
                orbPacket->count = 1;
                sendPacket(orbPacket);
            }
            else if (boat != nullptr || minecart != nullptr)
            {
                Packet23VehicleSpawn* spawn = new Packet23VehicleSpawn();
                spawn->entityId = entity->entityId;
                spawn->xPosition = static_cast<int>(entity->posX * 32.0);
                spawn->yPosition = static_cast<int>(entity->posY * 32.0);
                spawn->zPosition = static_cast<int>(entity->posZ * 32.0);
                spawn->type = minecart != nullptr ? 1 : 1;
                sendPacket(spawn);
            }
            else if (painting != nullptr)
            {
                Packet25EntityPainting* paintingPacket = new Packet25EntityPainting();
                paintingPacket->entityId = entity->entityId;
                paintingPacket->xPosition = painting->xPosition;
                paintingPacket->yPosition = painting->yPosition;
                paintingPacket->zPosition = painting->zPosition;
                paintingPacket->direction = painting->getDirection();
                paintingPacket->title = enumArtTitle(painting->art);
                sendPacket(paintingPacket);
            }
            else if (itemFrame != nullptr)
            {
                // Java 1.5.2 EntityTrackerEntry.java:521.
                Packet23VehicleSpawn* framePacket = new Packet23VehicleSpawn();
                framePacket->entityId = entity->entityId;
                framePacket->xPosition = itemFrame->xPosition;
                framePacket->yPosition = itemFrame->yPosition;
                framePacket->zPosition = itemFrame->zPosition;
                framePacket->type = 71;
                framePacket->throwerEntityId = itemFrame->getDirection();
                sendPacket(framePacket);
                // The displayed item lives in DataWatcher index 2; the client
                // needs it to render anything inside the frame.
                sendPacket(new Packet40EntityMetadata(entity->entityId, itemFrame->getDataWatcher()));
            }
            else if (dynamic_cast<EntityDragonFireball*>(entity) != nullptr)
            {
                Packet23VehicleSpawn* spawn = new Packet23VehicleSpawn();
                spawn->entityId = entity->entityId;
                spawn->xPosition = static_cast<int>(entity->posX * 32.0);
                spawn->yPosition = static_cast<int>(entity->posY * 32.0);
                spawn->zPosition = static_cast<int>(entity->posZ * 32.0);
                spawn->speedX = static_cast<int>(entity->motionX * 8000.0);
                spawn->speedY = static_cast<int>(entity->motionY * 8000.0);
                spawn->speedZ = static_cast<int>(entity->motionZ * 8000.0);
                spawn->type = 79;
                sendPacket(spawn);
            }
            else if (living != nullptr)
            {
                sendPacket(new Packet24MobSpawn(living));
            }
            trackedEntities.insert(entity->entityId);
            const int x = static_cast<int>(entity->posX * 32.0);
            const int y = static_cast<int>(entity->posY * 32.0);
            const int z = static_cast<int>(entity->posZ * 32.0);
            trackedPositions[entity->entityId] = { x, y, z, 0, 0 };
            continue;
        }

        // Movement sync a few times a second (Java EntityTrackerEntry cadence).
        if (entitySyncCounter % 6 != 0)
        {
            continue;
        }
        const int x = static_cast<int>(entity->posX * 32.0);
        const int y = static_cast<int>(entity->posY * 32.0);
        const int z = static_cast<int>(entity->posZ * 32.0);
        const int yaw = static_cast<int>(static_cast<std::int8_t>((entity->rotationYaw * 256.0f) / 360.0f));
        const int pitch = static_cast<int>(static_cast<std::int8_t>((entity->rotationPitch * 256.0f) / 360.0f));
        auto& last = trackedPositions[entity->entityId];
        const int dx = x - std::get<0>(last);
        const int dy = y - std::get<1>(last);
        const int dz = z - std::get<2>(last);

        if (std::abs(dx) > kTeleportThreshold || std::abs(dy) > kTeleportThreshold || std::abs(dz) > kTeleportThreshold)
        {
            sendEntityTeleport(entity);
            trackedPositions[entity->entityId] = { x, y, z, yaw, pitch };
            continue;
        }
        else if (dx == 0 && dy == 0 && dz == 0)
        {
            if (yaw != std::get<3>(last) || pitch != std::get<4>(last))
            {
                Packet32EntityLook* look = new Packet32EntityLook();
                look->entityId = entity->entityId;
                look->yaw = static_cast<std::int8_t>(yaw);
                look->pitch = static_cast<std::int8_t>(pitch);
                sendPacket(look);
            }
        }
        else if (yaw == std::get<3>(last) && pitch == std::get<4>(last))
        {
            Packet31RelEntityMove* move = new Packet31RelEntityMove();
            move->entityId = entity->entityId;
            move->xPosition = static_cast<std::int8_t>(dx);
            move->yPosition = static_cast<std::int8_t>(dy);
            move->zPosition = static_cast<std::int8_t>(dz);
            sendPacket(move);
        }
        else
        {
            Packet33RelEntityMoveLook* moveLook = new Packet33RelEntityMoveLook();
            moveLook->entityId = entity->entityId;
            moveLook->xPosition = static_cast<std::int8_t>(dx);
            moveLook->yPosition = static_cast<std::int8_t>(dy);
            moveLook->zPosition = static_cast<std::int8_t>(dz);
            moveLook->yaw = static_cast<std::int8_t>(yaw);
            moveLook->pitch = static_cast<std::int8_t>(pitch);
            sendPacket(moveLook);
        }
        trackedPositions[entity->entityId] = { x, y, z, yaw, pitch };
    }

    // Despawns: entities gone from the world list.
    for (auto it = trackedEntities.begin(); it != trackedEntities.end();)
    {
        if (seen.find(*it) == seen.end())
        {
            Packet29DestroyEntity* destroy = new Packet29DestroyEntity();
            destroy->entityId = *it;
            sendPacket(destroy);
            trackedPositions.erase(*it);
            it = trackedEntities.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void NetServerHandler::sendEntityTeleport(Entity* entity)
{
    Packet34EntityTeleport* teleport = new Packet34EntityTeleport();
    teleport->entityId = entity->entityId;
    teleport->xPosition = static_cast<int>(entity->posX * 32.0);
    teleport->yPosition = static_cast<int>(entity->posY * 32.0);
    teleport->zPosition = static_cast<int>(entity->posZ * 32.0);
    teleport->yaw = static_cast<std::int8_t>((entity->rotationYaw * 256.0f) / 360.0f);
    teleport->pitch = static_cast<std::int8_t>((entity->rotationPitch * 256.0f) / 360.0f);
    sendPacket(teleport);
}

void NetServerHandler::sendEntityMove(Entity*, int, int, int, int, int)
{
    // Kept for API symmetry; movement is handled in syncWorldEntities.
}

void NetServerHandler::reapplyClientPosition()
{
    playerEntity->setPosition(clientX, clientY, clientZ);
    playerEntity->rotationYaw = clientYaw;
    playerEntity->rotationPitch = clientPitch;
    playerEntity->onGround = clientOnGround;
    playerEntity->motionX = 0.0;
    playerEntity->motionY = 0.0;
    playerEntity->motionZ = 0.0;
}

void NetServerHandler::handleFlying(Packet10Flying* packet10flying)
{
    if (state != ConnectionState::Playing || playerEntity == nullptr)
    {
        return;
    }
    if (packet10flying->moving)
    {
        clientX = packet10flying->xPosition;
        clientY = packet10flying->yPosition;
        clientZ = packet10flying->zPosition;
    }
    if (packet10flying->rotating)
    {
        clientYaw = packet10flying->yaw;
        clientPitch = packet10flying->pitch;
    }
    clientOnGround = packet10flying->onGround;
}

std::int8_t NetServerHandler::toAngleByte(float f)
{
    return static_cast<std::int8_t>(f * 256.0f / 360.0f);
}

void NetServerHandler::broadcastThisPlayerMovement()
{
    if (playerEntity == nullptr || playerEntity->isDead)
    {
        return;
    }
    const int x = static_cast<int>(util::MathHelper::floor_double(playerEntity->posX * 32.0));
    const int y = static_cast<int>(util::MathHelper::floor_double(playerEntity->posY * 32.0));
    const int z = static_cast<int>(util::MathHelper::floor_double(playerEntity->posZ * 32.0));
    const std::int8_t yaw = toAngleByte(playerEntity->rotationYaw);
    const std::int8_t pitch = toAngleByte(playerEntity->rotationPitch);
    if (x == lastMyX && y == lastMyY && z == lastMyZ && yaw == lastMyYaw && pitch == lastMyPitch)
    {
        return;
    }

    const int dx = x - lastMyX;
    const int dy = y - lastMyY;
    const int dz = z - lastMyZ;
    const bool teleport = dx < -127 || dx > 127 || dy < -127 || dy > 127 || dz < -127 || dz > 127;
    lastMyX = x;
    lastMyY = y;
    lastMyZ = z;
    lastMyYaw = yaw;
    lastMyPitch = pitch;

    server->forEachOtherHandler(this, [this, teleport, dx, dy, dz, yaw, pitch](NetServerHandler* other) {
        if (teleport)
        {
            other->sendPacket(new Packet34EntityTeleport(playerEntity));
            return;
        }
        Packet33RelEntityMoveLook* packet = new Packet33RelEntityMoveLook();
        packet->entityId = playerEntity->entityId;
        packet->xPosition = static_cast<std::int8_t>(dx);
        packet->yPosition = static_cast<std::int8_t>(dy);
        packet->zPosition = static_cast<std::int8_t>(dz);
        packet->yaw = yaw;
        packet->pitch = pitch;
        packet->rotating = true;
        other->sendPacket(packet);
    });
}

void NetServerHandler::broadcastHostPlayerMovement()
{
    EntityPlayer* hostPlayer = server->getHostPlayer();
    if (hostPlayer == nullptr || hostPlayer->isDead)
    {
        return;
    }
    const int x = static_cast<int>(util::MathHelper::floor_double(hostPlayer->posX * 32.0));
    const int y = static_cast<int>(util::MathHelper::floor_double(hostPlayer->posY * 32.0));
    const int z = static_cast<int>(util::MathHelper::floor_double(hostPlayer->posZ * 32.0));
    const std::int8_t yaw = toAngleByte(hostPlayer->rotationYaw);
    const std::int8_t pitch = toAngleByte(hostPlayer->rotationPitch);
    if (x == lastHostX && y == lastHostY && z == lastHostZ && yaw == lastHostYaw && pitch == lastHostPitch)
    {
        return;
    }

    const int dx = x - lastHostX;
    const int dy = y - lastHostY;
    const int dz = z - lastHostZ;
    const bool teleport = dx < -127 || dx > 127 || dy < -127 || dy > 127 || dz < -127 || dz > 127;
    lastHostX = x;
    lastHostY = y;
    lastHostZ = z;
    lastHostYaw = yaw;
    lastHostPitch = pitch;

    if (teleport)
    {
        sendPacket(new Packet34EntityTeleport(hostPlayer));
        return;
    }
    Packet33RelEntityMoveLook* packet = new Packet33RelEntityMoveLook();
    packet->entityId = hostPlayer->entityId;
    packet->xPosition = static_cast<std::int8_t>(dx);
    packet->yPosition = static_cast<std::int8_t>(dy);
    packet->zPosition = static_cast<std::int8_t>(dz);
    packet->yaw = yaw;
    packet->pitch = pitch;
    packet->rotating = true;
    sendPacket(packet);
}

void NetServerHandler::handleChat(Packet3Chat* packet3chat)
{
    if (state != ConnectionState::Playing)
    {
        return;
    }

    // Commands (chat lines starting with '/') run through the command manager.
    const std::string& message = packet3chat->message;
    // Java NetServerHandler.handleChat: reject >100 chars, then trim, then
    // kick on any character ChatAllowedCharacters.isAllowedCharacter rejects.
    if (message.length() > 100)
    {
        kickPlayerFromServer("Chat message too long");
        return;
    }

    // Trim leading/trailing whitespace.
    const auto start = message.find_first_not_of(" \t\r\n");
    const auto end = message.find_last_not_of(" \t\r\n");
    if (start == std::string::npos)
    {
        return;
    }
    const std::string trimmed = message.substr(start, end - start + 1);

    // Iterate UTF-8 code points (the port's strings are UTF-8 where Java
    // indexes UTF-16 chars).
    for (std::size_t i = 0; i < trimmed.size();)
    {
        const unsigned char c0 = static_cast<unsigned char>(trimmed[i]);
        std::size_t advance = 1;
        int cp = c0;
        if (c0 >= 0xC2 && c0 < 0xE0 && i + 1 < trimmed.size())
        {
            advance = 2;
            cp = ((c0 & 0x1F) << 6) | (trimmed[i + 1] & 0x3F);
        }
        else if (c0 >= 0xE0 && c0 < 0xF0 && i + 2 < trimmed.size())
        {
            advance = 3;
            cp = ((c0 & 0x0F) << 12) | ((trimmed[i + 1] & 0x3F) << 6) | (trimmed[i + 2] & 0x3F);
        }
        else if (c0 >= 0xF0 && c0 < 0xF8 && i + 3 < trimmed.size())
        {
            advance = 4;
            cp = ((c0 & 0x07) << 18) | ((trimmed[i + 1] & 0x3F) << 12) | ((trimmed[i + 2] & 0x3F) << 6) | (trimmed[i + 3] & 0x3F);
        }
        if (!ChatAllowedCharacters::isAllowedCharacter(cp))
        {
            kickPlayerFromServer("Illegal characters in chat");
            return;
        }
        i += advance;
    }

    if (!trimmed.empty() && trimmed[0] == '/')
    {
        client::Minecraft::theMinecraft->runCommand(trimmed, this);
        return;
    }

    const std::string line = "<" + username + "> " + trimmed;
    server->broadcastChat(line);
    // broadcastChat does not reach the host's HUD (host is not a connected
    // handler), so the chat hook delivers the line locally as well.
    server->printToHostChat(line);
}

std::string NetServerHandler::getCommandSenderName() const
{
    return username;
}

void NetServerHandler::sendChatToPlayer(const std::string& s)
{
    sendPacket(new Packet3Chat(s));
}

bool NetServerHandler::canCommandSenderUseCommand(int level, const std::string& commandName)
{
    if (commandName == "tell" || commandName == "help" || commandName == "me")
    {
        return true;
    }
    if (commandName == "seed")
    {
        return true;
    }
    // The "Allow cheats" toggle covers levels 0-2 for everyone (Java:
    // commandsAllowedForAll handles the host; the toggle gates remote cheats).
    if (server->isAllowCommands() && level <= 2)
    {
        return true;
    }
    const ServerConfigurationManager* config = server->getConfigurationManager();
    return config != nullptr && config->areCommandsAllowed(username);
}

ChunkCoordinates NetServerHandler::getPlayerCoordinates() const
{
    if (playerEntity != nullptr)
    {
        return ChunkCoordinates(static_cast<int>(playerEntity->posX), static_cast<int>(playerEntity->posY), static_cast<int>(playerEntity->posZ));
    }
    return ChunkCoordinates();
}

World* NetServerHandler::getEntityWorld() const
{
    return world;
}

void NetServerHandler::tryBreakBlock(int x, int y, int z)
{
    const double distance = playerEntity->getDistanceSq(static_cast<double>(x) + 0.5, static_cast<double>(y) + 0.5, static_cast<double>(z) + 0.5);
    if (distance > 36.0)
    {
        return;
    }
    const int blockId = world->getBlockId(x, y, z);
    if (blockId <= 0)
    {
        return;
    }
    world->removeBlockTileEntity(x, y, z);
    world->setBlockWithNotify(x, y, z, 0);
    server->broadcastBlockChange(x, y, z, 0, 0);
}

void NetServerHandler::handleBlockDig(Packet14BlockDig* packet14blockdig)
{
    if (state != ConnectionState::Playing || playerEntity == nullptr)
    {
        return;
    }
    if (packet14blockdig->status == 0 || packet14blockdig->status == 1 || packet14blockdig->status == 4)
    {
        tryBreakBlock(packet14blockdig->xPosition, packet14blockdig->yPosition, packet14blockdig->zPosition);
    }
}

Entity* NetServerHandler::findEntityById(int entityId) const
{
    if (world == nullptr)
    {
        return nullptr;
    }
    for (Entity* entity : world->getLoadedEntityList())
    {
        if (entity != nullptr && entity->entityId == entityId)
        {
            return entity;
        }
    }
    return nullptr;
}

void NetServerHandler::handleUseEntity(Packet7UseEntity* packet7useentity)
{
    if (state != ConnectionState::Playing || playerEntity == nullptr)
    {
        return;
    }

    Entity* target = findEntityById(packet7useentity->targetEntity);
    if (target == nullptr || target == playerEntity)
    {
        return;
    }

    if (packet7useentity->isLeftClick == 0)
    {
        if (dynamic_cast<EntityOtherPlayerMP*>(target) == nullptr)
        {
            playerEntity->useCurrentItemOnEntity(target);
        }
        return;
    }

    if (playerEntity->getDistanceSq(target->posX, target->posY, target->posZ) <= 36.0)
    {
        playerEntity->attackTargetEntityWithCurrentItem(target);
        server->forEachOtherHandler(this, [this](NetServerHandler* other) {
            other->sendPacket(new Packet18Animation(playerEntity, 1));
        });
    }
}

void NetServerHandler::handleCloseWindow(Packet101CloseWindow* packet101closewindow)
{
    (void)packet101closewindow;
    if (state != ConnectionState::Playing)
    {
        return;
    }
    closeContainerWindow();
}

void NetServerHandler::handleWindowClick(Packet102WindowClick* packet102windowclick)
{
    if (state != ConnectionState::Playing || openContainer == nullptr || playerEntity == nullptr)
    {
        return;
    }
    if (packet102windowclick->window_Id != openWindowId)
    {
        return;
    }
    if (packet102windowclick->inventorySlot < 0 || packet102windowclick->inventorySlot >= static_cast<int>(openContainer->inventorySlots.size()))
    {
        return;
    }

    // The host container is authoritative: run the click and echo the slot.
    openContainer->slotClick(packet102windowclick->inventorySlot, packet102windowclick->mouseClick, packet102windowclick->holdingShift, playerEntity);
    Slot* slot = openContainer->inventorySlots[packet102windowclick->inventorySlot];
    sendSlot(openWindowId, packet102windowclick->inventorySlot, slot->getStack());
    sendWindowItems(openWindowId, openContainer);
}

void NetServerHandler::handlePlace(Packet15Place* packet15place)
{
    if (state != ConnectionState::Playing || playerEntity == nullptr)
    {
        return;
    }

    // Right-click on an interactable block opens the host-side window.
    const int targetId = world->getBlockId(packet15place->xPosition, packet15place->yPosition, packet15place->zPosition);
    if (targetId == Block::chest->blockID || targetId == Block::stoneOvenIdle->blockID || targetId == Block::stoneOvenActive->blockID || targetId == Block::workbench->blockID)
    {
        tryOpenBlockWindow(packet15place->xPosition, packet15place->yPosition, packet15place->zPosition, targetId);
        return;
    }

    ItemStack* held = playerEntity->getCurrentEquippedItem();
    if (held == nullptr)
    {
        return;
    }
    const int id = held->itemID;
    if (id <= 0 || id >= 256)
    {
        return;
    }
    const int face = packet15place->direction;
    if (face < 0 || face > 5)
    {
        return;
    }
    const int nx = packet15place->xPosition + kPlaceOffsetX[face];
    const int ny = packet15place->yPosition + kPlaceOffsetY[face];
    const int nz = packet15place->zPosition + kPlaceOffsetZ[face];
    if (world->getBlockId(nx, ny, nz) != 0)
    {
        return;
    }
    if (!world->setBlockAndMetadataWithNotify(nx, ny, nz, id, 0))
    {
        return;
    }
    server->broadcastBlockChange(nx, ny, nz, id, 0);
}

void NetServerHandler::tryOpenBlockWindow(int x, int y, int z, int blockId)
{
    TileEntity* tileEntity = world->getBlockTileEntity(x, y, z);
    if (tileEntity == nullptr)
    {
        return;
    }

    Container* container = nullptr;
    int inventoryType = 0;
    std::string title;
    int slotCount = 0;

    if (auto* chest = dynamic_cast<TileEntityChest*>(tileEntity))
    {
        container = new ContainerChest(playerEntity->inventory, chest);
        inventoryType = 0; // chest
        title = "chest";
        slotCount = chest->getSizeInventory();
    }
    else if (auto* furnace = dynamic_cast<TileEntityFurnace*>(tileEntity))
    {
        container = new ContainerFurnace(playerEntity->inventory, furnace);
        inventoryType = 2; // furnace
        title = "furnace";
        slotCount = 3;
    }
    else if (blockId == Block::workbench->blockID)
    {
        container = new ContainerWorkbench(playerEntity->inventory, world, x, y, z);
        inventoryType = 1; // crafting
        title = "crafting";
        slotCount = 10;
    }

    if (container == nullptr)
    {
        return;
    }

    closeContainerWindow();
    openContainer = container;
    openTileEntity = tileEntity;
    openWindowId = nextWindowId++;
    container->windowId = openWindowId;
    openContainerWindow(openWindowId, inventoryType, title, slotCount);
    sendWindowItems(openWindowId, container);
}

void NetServerHandler::openContainerWindow(int windowId, int inventoryType, const std::string& title, int slotCount)
{
    Packet100OpenWindow* open = new Packet100OpenWindow();
    open->windowId = windowId;
    open->inventoryType = inventoryType;
    open->windowTitle = title;
    open->slotsCount = slotCount;
    sendPacket(open);
}

void NetServerHandler::sendWindowItems(int windowId, Container* container)
{
    Packet104WindowItems* items = new Packet104WindowItems();
    items->windowId = windowId;
    for (Slot* slot : container->inventorySlots)
    {
        items->itemStack.push_back(slot->getStack());
    }
    sendPacket(items);
}

void NetServerHandler::sendSlot(int windowId, int slot, ItemStack* stack)
{
    Packet103SetSlot* setSlot = new Packet103SetSlot();
    setSlot->windowId = windowId;
    setSlot->itemSlot = slot;
    setSlot->myItemStack = stack;
    sendPacket(setSlot);
}

void NetServerHandler::closeContainerWindow()
{
    if (openContainer != nullptr)
    {
        openContainer->onCraftGuiClosed(playerEntity);
        delete openContainer;
        openContainer = nullptr;
        openTileEntity = nullptr;
        openWindowId = -1;
    }
}

void NetServerHandler::tickOpenContainer()
{
    // Keep the client's furnace progress bar and held cursor stack in sync.
    if (openContainer == nullptr || openTileEntity == nullptr)
    {
        return;
    }
    if (auto* furnace = dynamic_cast<TileEntityFurnace*>(openTileEntity))
    {
        Packet105UpdateProgressbar* progress = new Packet105UpdateProgressbar();
        progress->windowId = openWindowId;
        progress->progressBar = 0;
        progress->progressBarValue = furnace->furnaceCookTime;
        sendPacket(progress);
        Packet105UpdateProgressbar* burn = new Packet105UpdateProgressbar();
        burn->windowId = openWindowId;
        burn->progressBar = 1;
        burn->progressBarValue = furnace->furnaceBurnTime;
        sendPacket(burn);
    }
}

void NetServerHandler::handleBlockItemSwitch(Packet16BlockItemSwitch* packet16blockitemswitch)
{
    if (state != ConnectionState::Playing || playerEntity == nullptr)
    {
        return;
    }
    int slot = packet16blockitemswitch->id;
    if (slot < 0)
    {
        slot = 0;
    }
    if (slot > 8)
    {
        slot = 8;
    }
    playerEntity->inventory->currentItem = slot;
    int held = 0;
    ItemStack* stack = playerEntity->getCurrentEquippedItem();
    if (stack != nullptr)
    {
        held = stack->itemID;
    }
    server->forEachOtherHandler(this, [this, held](NetServerHandler* other) {
        Packet5PlayerInventory* packet = new Packet5PlayerInventory();
        packet->entityID = playerEntity->entityId;
        packet->slot = 0;
        packet->itemID = held;
        packet->itemDamage = 0;
        other->sendPacket(packet);
    });
}

void NetServerHandler::handleArmAnimation(Packet18Animation* packet18animation)
{
    if (state != ConnectionState::Playing || playerEntity == nullptr)
    {
        return;
    }
    if (packet18animation->animate == 1)
    {
        playerEntity->swingItem();
    }
    server->forEachOtherHandler(this, [this, packet18animation](NetServerHandler* other) {
        other->sendPacket(new Packet18Animation(playerEntity, packet18animation->animate));
    });
}

void NetServerHandler::handleEntityAction(Packet19EntityAction* packet19entityaction)
{
    if (state != ConnectionState::Playing || playerEntity == nullptr)
    {
        return;
    }
    if (packet19entityaction->state == 3)
    {
        // Leave bed: wake the host-side proxy and tell every client to stop
        // rendering sleep (entity status 2).
        playerEntity->wakeUpPlayer(true, true, false);
        server->forEachOtherHandler(this, [this](NetServerHandler* other) {
            Packet38EntityStatus* status = new Packet38EntityStatus();
            status->entityId = playerEntity->entityId;
            status->entityStatus = 2;
            other->sendPacket(status);
        });
    }
}

void NetServerHandler::handleRespawn(Packet9Respawn* packet9respawn)
{
    (void)packet9respawn;
    if (state != ConnectionState::Playing || playerEntity == nullptr)
    {
        return;
    }
    const ChunkCoordinates spawn = world->getSpawnPoint();
    const double spawnX = static_cast<double>(spawn.posX) + 0.5;
    const double spawnZ = static_cast<double>(spawn.posZ) + 0.5;
    const double spawnY = static_cast<double>(world->getTopSolidOrLiquidBlock(spawn.posX, spawn.posZ)) + 1.0;
    playerEntity->setPositionAndRotation(spawnX, spawnY, spawnZ, 0.0f, 0.0f);
    clientX = spawnX;
    clientY = spawnY;
    clientZ = spawnZ;
    clientYaw = 0.0f;
    clientPitch = 0.0f;

    Packet10Flying* flying = new Packet10Flying();
    flying->moving = true;
    flying->rotating = true;
    flying->onGround = true;
    flying->xPosition = spawnX;
    flying->yPosition = spawnY;
    flying->zPosition = spawnZ;
    flying->stance = spawnY + 1.62;
    sendPacket(flying);

    server->forEachOtherHandler(this, [this](NetServerHandler* other) {other->sendPacket(new Packet34EntityTeleport(playerEntity));});
}

void NetServerHandler::handleKickDisconnect(Packet255KickDisconnect* packet255kickdisconnect)
{
    (void)packet255kickdisconnect;
    closeConnection();
}

void NetServerHandler::handleErrorMessage(const std::string& s, const std::vector<std::string>& arguments)
{
    (void)s;
    (void)arguments;
    closeConnection();
}

void NetServerHandler::closeConnection()
{
    const bool wasInWorld = state == ConnectionState::Playing;
    const std::string leavingName = username;
    if (playerEntity != nullptr && world != nullptr && !playerEntity->isDead)
    {
        world->setEntityDead(playerEntity);
    }
    playerEntity = nullptr;
    if (state != ConnectionState::Closed)
    {
        state = ConnectionState::Closed;
    }
    if (wasInWorld)
    {
        // Remove the leaving player from every other client's tab list.
        server->forEachOtherHandler(this, [&leavingName](NetServerHandler* other)
        {other->sendPacket(new Packet201PlayerInfo(leavingName, false, 9999));});
        // Java: the leave line also goes to every other player.
        server->forEachOtherHandler(this, [&leavingName](NetServerHandler* other) {other->sendPacket(new Packet3Chat("\247e" + leavingName + "\247e left the game."));});
        server->printToHostChat("\247e" + leavingName + "\247e left the game.");
    }
}

void NetServerHandler::kickPlayerFromServer(const std::string& reason)
{
    if (netManager != nullptr && state != ConnectionState::Closed)
    {
        netManager->addToSendQueue(new Packet255KickDisconnect(reason));
        netManager->networkShutdown("disconnect.kick", { reason });
    }
    closeConnection();
}

} // namespace RevisionEngine