#include "world/level/WorldClient.h"

#include "network/NetClientHandler.h"
#include "util/EnvironmentMode.h"
#include "world/level/IWorldAccess.h"
#include "network/packet/Packet255KickDisconnect.h"
#include "world/level/chunk/ChunkProviderClient.h"
#include "world/level/storage/MapStorage.h"
#include "world/level/storage/SaveHandlerMP.h"
#include "world/level/WorldBlockPositionType.h"
#include "world/level/WorldInfo.h"
#include "world/level/dimension/WorldProvider.h"
#include "world/level/WorldSettings.h"
#include "world/entity/Entity.h"

#include <algorithm>

namespace RevisionEngine
{

WorldClient::WorldClient(NetClientHandler* netclienthandler, WorldSettings* worldsettings, int i, int j) : World(new SaveHandlerMP(), "MpServer", WorldProvider::getProviderForDimension(i), worldsettings), sendQueue(netclienthandler), field_20915_C(nullptr)
{
    setSpawnPoint(ChunkCoordinates(8, 64, 8));
    difficultySetting = j;
    delete mapStorage;
    mapStorage = new MapStorage(nullptr);
    delete chunkProvider;
    field_20915_C = new ChunkProviderClient(this);
    chunkProvider = field_20915_C;
}

WorldClient::~WorldClient()
{
    for (WorldBlockPositionType* worldblockpositiontype : blocksToReceive)
    {
        delete worldblockpositiontype;
    }
    blocksToReceive.clear();
    // Entities that arrived in the spawn queue but were never ticked into the
    // world are not in loadedEntityList, so the base destructor does not know about them.
    for (Entity* entity : entitySpawnQueue)
    {
        if (entity != nullptr && std::find(loadedEntityList.begin(), loadedEntityList.end(), entity) == loadedEntityList.end())
        {
            delete entity;
        }
    }
    entitySpawnQueue.clear();
}

void WorldClient::tick()
{
    // /tick off: keep pumping packets and applying incoming chunks so the
    // player stays live, but do not advance the client's day/night clock.
    // (World::tick, which owns the clock in singleplayer, is frozen too.)
    if (tickingEnabled)
    {
        setWorldTime(getWorldTime() + 1);
    }
    // Legacy chunk colours have to follow the clock too.
    const int skylight = calculateSkylightSubtracted(1.0f);
    if (skylight != skylightSubtracted)
    {
        skylightSubtracted = skylight;
        if (util::EnvironmentMode::usesLegacyLighting())
        {
            for (IWorldAccess* iworldaccess : worldAccesses)
            {
                iworldaccess->updateAllRenderers();
            }
        }
    }
    for (int i = 0; i < 10 && !entitySpawnQueue.empty(); i++)
    {
        Entity* entity = entitySpawnQueue.front();
        entitySpawnQueue.erase(entitySpawnQueue.begin());
        if (std::find(loadedEntityList.begin(), loadedEntityList.end(), entity) == loadedEntityList.end())
        {
            spawnEntityInWorld(entity);
        }
    }
    sendQueue->processReadPackets();
    for (int j = 0; j < static_cast<int>(blocksToReceive.size()); j++)
    {
        WorldBlockPositionType* worldblockpositiontype = blocksToReceive[j];
        if (--worldblockpositiontype->acceptCountdown == 0)
        {
            World::setBlockAndMetadata(worldblockpositiontype->posX, worldblockpositiontype->posY, worldblockpositiontype->posZ, worldblockpositiontype->blockID, worldblockpositiontype->metadata);
            World::markBlockNeedsUpdate(worldblockpositiontype->posX, worldblockpositiontype->posY, worldblockpositiontype->posZ);
            delete worldblockpositiontype;
            blocksToReceive.erase(blocksToReceive.begin() + j);
            j--;
        }
    }
}

void WorldClient::invalidateBlockReceiveRegion(int i, int j, int k, int l, int i1, int j1)
{
    for (int k1 = 0; k1 < static_cast<int>(blocksToReceive.size()); k1++)
    {
        WorldBlockPositionType* worldblockpositiontype = blocksToReceive[k1];
        if (worldblockpositiontype->posX >= i && worldblockpositiontype->posY >= j && worldblockpositiontype->posZ >= k && worldblockpositiontype->posX <= l && worldblockpositiontype->posY <= i1 && worldblockpositiontype->posZ <= j1)
        {
            delete worldblockpositiontype;
            blocksToReceive.erase(blocksToReceive.begin() + k1);
            k1--;
        }
    }
}

IChunkProvider* WorldClient::getChunkProvider()
{
    field_20915_C = new ChunkProviderClient(this);
    return field_20915_C;
}

void WorldClient::setSpawnLocation()
{
    setSpawnPoint(ChunkCoordinates(8, 64, 8));
}

void WorldClient::updateBlocksAndPlayCaveSounds()
{
}

void WorldClient::scheduleBlockUpdate(int, int, int, int, int)
{
}

bool WorldClient::tickUpdates(bool)
{
    return false;
}

void WorldClient::doPreChunk(int i, int j, bool flag)
{
    if (flag)
    {
        field_20915_C->loadChunk(i, j);
    }
    else
    {
        field_20915_C->func_539_c(i, j);
    }
    if (!flag)
    {
        markBlocksDirty(i * 16, 0, j * 16, i * 16 + 15, worldHeight, j * 16 + 15);
    }
}

bool WorldClient::spawnEntityInWorld(Entity* entity)
{
    bool flag = World::spawnEntityInWorld(entity);
    entityList.push_back(entity);
    if (!flag)
    {
        entitySpawnQueue.push_back(entity);
    }
    return flag;
}

void WorldClient::setEntityDead(Entity* entity)
{
    World::setEntityDead(entity);
    entityList.erase(std::remove(entityList.begin(), entityList.end(), entity), entityList.end());
}

void WorldClient::obtainEntitySkin(Entity* entity)
{
    World::obtainEntitySkin(entity);
    entitySpawnQueue.erase(std::remove(entitySpawnQueue.begin(), entitySpawnQueue.end(), entity), entitySpawnQueue.end());
}

void WorldClient::releaseEntitySkin(Entity* entity)
{
    World::releaseEntitySkin(entity);
    if (std::find(entityList.begin(), entityList.end(), entity) != entityList.end())
    {
        entitySpawnQueue.push_back(entity);
    }
}

void WorldClient::addEntityToWorld(int i, Entity* entity)
{
    Entity* entity1 = getEntityByID(i);
    if (entity1 != nullptr)
    {
        setEntityDead(entity1);
    }
    entity->entityId = i;
    if (!spawnEntityInWorld(entity))
    {
        entitySpawnQueue.push_back(entity);
    }
    entityHashSet.addKey(i, entity);
}

Entity* WorldClient::getEntityByID(int i)
{
    return entityHashSet.lookup(i);
}

Entity* WorldClient::removeEntityFromWorld(int i)
{
    Entity* entity = entityHashSet.removeObject(i);
    if (entity != nullptr)
    {
        entityList.erase(std::remove(entityList.begin(), entityList.end(), entity), entityList.end());
        setEntityDead(entity);
    }
    return entity;
}

bool WorldClient::setBlockMetadata(int i, int j, int k, int l)
{
    int i1 = getBlockId(i, j, k);
    int j1 = getBlockMetadata(i, j, k);
    if (World::setBlockMetadata(i, j, k, l))
    {
        blocksToReceive.push_back(new WorldBlockPositionType(this, i, j, k, i1, j1));
        return true;
    }
    return false;
}

bool WorldClient::setBlockAndMetadata(int i, int j, int k, int l, int i1)
{
    int j1 = getBlockId(i, j, k);
    int k1 = getBlockMetadata(i, j, k);
    if (World::setBlockAndMetadata(i, j, k, l, i1))
    {
        blocksToReceive.push_back(new WorldBlockPositionType(this, i, j, k, j1, k1));
        return true;
    }
    return false;
}

bool WorldClient::setBlock(int i, int j, int k, int l)
{
    int i1 = getBlockId(i, j, k);
    int j1 = getBlockMetadata(i, j, k);
    if (World::setBlock(i, j, k, l))
    {
        blocksToReceive.push_back(new WorldBlockPositionType(this, i, j, k, i1, j1));
        return true;
    }
    return false;
}

bool WorldClient::setBlockAndMetadataAndInvalidate(int i, int j, int k, int l, int i1)
{
    invalidateBlockReceiveRegion(i, j, k, i, j, k);
    if (World::setBlockAndMetadata(i, j, k, l, i1))
    {
        notifyBlockChange(i, j, k, l);
        return true;
    }
    return false;
}

void WorldClient::sendQuittingDisconnectingPacket()
{
    sendQueue->func_28117_a(new Packet255KickDisconnect("Quitting"));
}

void WorldClient::updateWeather()
{
    // Pocket worlds have no weather cycle.
    if (!worldProvider->hasWeather() || isPocketWorldFeature())
    {
        prevRainingStrength = rainingStrength = 0.0F;
        prevThunderingStrength = thunderingStrength = 0.0F;
        lastLightningBolt = 0;
        lightningFlash = 0;
        return;
    }
    if (lastLightningBolt > 0)
    {
        lastLightningBolt--;
    }
    prevRainingStrength = rainingStrength;
    if (worldInfo->getIsRaining())
    {
        rainingStrength += 0.01F;
    }
    else
    {
        rainingStrength -= 0.01F;
    }
    if (rainingStrength < 0.0F)
    {
        rainingStrength = 0.0F;
    }
    if (rainingStrength > 1.0F)
    {
        rainingStrength = 1.0F;
    }
    prevThunderingStrength = thunderingStrength;
    if (worldInfo->getIsThundering())
    {
        thunderingStrength += 0.01F;
    }
    else
    {
        thunderingStrength -= 0.01F;
    }
    if (thunderingStrength < 0.0F)
    {
        thunderingStrength = 0.0F;
    }
    if (thunderingStrength > 1.0F)
    {
        thunderingStrength = 1.0F;
    }
}

} // namespace RevisionEngine