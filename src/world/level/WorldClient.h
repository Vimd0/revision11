#pragma once

#include "world/level/World.h"
#include "util/IntHashMap.h"

#include <vector>

namespace RevisionEngine
{

class ChunkProviderClient;
class Entity;
class NetClientHandler;
class WorldBlockPositionType;
class WorldSettings;

// Client-side world that follows chunks and entities sent by a server.
class WorldClient : public World
{
public:
    WorldClient(NetClientHandler* netclienthandler, WorldSettings* worldsettings, int i, int j);
    ~WorldClient() override;

    void tick() override;
    void invalidateBlockReceiveRegion(int i, int j, int k, int l, int i1, int j1);
    void setSpawnLocation() override;
    void scheduleBlockUpdate(int i, int j, int k, int l, int i1) override;
    bool tickUpdates(bool flag) override;
    void doPreChunk(int i, int j, bool flag);
    bool spawnEntityInWorld(Entity* entity) override;
    void setEntityDead(Entity* entity) override;
    void addEntityToWorld(int i, Entity* entity);
    Entity* getEntityByID(int i);
    Entity* removeEntityFromWorld(int i);
    bool setBlockMetadata(int i, int j, int k, int l) override;
    bool setBlockAndMetadata(int i, int j, int k, int l, int i1) override;
    bool setBlock(int i, int j, int k, int l) override;
    bool setBlockAndMetadataAndInvalidate(int i, int j, int k, int l, int i1);
    void sendQuittingDisconnectingPacket() override;

    NetClientHandler* const sendQueue;

protected:
    IChunkProvider* getChunkProvider() override;
    void updateBlocksAndPlayCaveSounds() override;
    void obtainEntitySkin(Entity* entity) override;
    void releaseEntitySkin(Entity* entity) override;
    void updateWeather() override;

private:
    std::vector<WorldBlockPositionType*> blocksToReceive;
    ChunkProviderClient* field_20915_C;
    util::IntHashMap<Entity*> entityHashSet;
    std::vector<Entity*> entityList;
    std::vector<Entity*> entitySpawnQueue;
};

} // namespace RevisionEngine