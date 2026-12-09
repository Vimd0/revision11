#pragma once

#include "world/level/chunk/ChunkCoordIntPair.h"
#include "world/level/EnumSkyBlock.h"

#include <cstdint>
#include <unordered_map>
#include <vector>

namespace RevisionEngine::util
{
class AxisAlignedBB;
class Random;
}

namespace RevisionEngine
{

class Entity;
class IChunkProvider;
class NibbleArray;
class TileEntity;
class World;

// A 16x16 column of blocks with light data, entities and tile entities.
class Chunk
{
public:
    static bool isLit;

    std::uint8_t* blocks;
    int* precipitationHeightMap;
    bool* updateSkylightColumns;
    bool isChunkLoaded;
    World* worldObj;
    NibbleArray* data;
    NibbleArray* skylightMap;
    NibbleArray* blocklightMap;
    std::uint8_t* heightMap;
    int lowestBlockHeight;
    const int xPosition;
    const int zPosition;
    std::unordered_map<ChunkPosition, TileEntity*> chunkTileEntityMap;
    std::vector<std::vector<Entity*>> entities;
    bool isTerrainPopulated;
    bool isModified;
    bool neverSave;
    bool hasEntities;
    std::int64_t lastSaveTime;
    bool field_35846_u;

    Chunk(World* world, int i, int j);
    Chunk(World* world, std::uint8_t* abyte0, int i, int j);
    virtual ~Chunk();

    Chunk(const Chunk&) = delete;
    Chunk& operator=(const Chunk&) = delete;

    virtual bool isAtLocation(int i, int j);
    virtual int getHeightValue(int i, int j);
    virtual void func_1014_a();
    virtual void generateHeightMap();
    virtual void generateSkylightMap();
    virtual void func_4143_d();
    virtual int getBlockID(int i, int j, int k);
    virtual bool setBlockIDWithMetadata(int i, int j, int k, int l, int i1);
    virtual bool setBlockID(int i, int j, int k, int l);
    virtual int getBlockMetadata(int i, int j, int k);
    virtual bool setBlockMetadata(int i, int j, int k, int l);
    virtual int getSavedLightValue(EnumSkyBlock enumskyblock, int i, int j, int k);
    virtual void setLightValue(EnumSkyBlock enumskyblock, int i, int j, int k, int l);
    virtual int getBlockLightValue(int i, int j, int k, int l);
    virtual void addEntity(Entity* entity);
    virtual void removeEntity(Entity* entity);
    virtual void removeEntityAtIndex(Entity* entity, int i);
    virtual bool canBlockSeeTheSky(int i, int j, int k);
    virtual TileEntity* getChunkBlockTileEntity(int i, int j, int k);
    virtual void addTileEntity(TileEntity* tileentity);
    virtual void setChunkBlockTileEntity(int i, int j, int k, TileEntity* tileentity);
    virtual void removeChunkBlockTileEntity(int i, int j, int k);
    virtual void onChunkLoad();
    virtual void onChunkUnload();
    virtual void setChunkModified();
    virtual void getEntitiesWithinAABBForEntity(Entity* entity, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<Entity*>& list);
    virtual bool needsSaving(bool flag);
    virtual int setChunkData(std::uint8_t* abyte0, int i, int j, int k, int l, int i1, int j1, int k1);
    virtual RevisionEngine::util::Random* getRandomWithSeed(long l);
    virtual bool isEmpty();
    virtual void removeUnknownBlocks();
    virtual void populateChunk(IChunkProvider* ichunkprovider, IChunkProvider* ichunkprovider1, int i, int j);
    virtual int getPrecipitationHeight(int i, int j);
    virtual void updateSkylight();
    virtual ChunkCoordIntPair getChunkCoordIntPair();

private:
    void propagateSkylightOcclusion(int i, int j);
    void updateSkylight_do();
    void checkSkylightNeighborHeight(int i, int j, int k);
    void updateSkylightNeighborHeight(int i, int j, int k, int l);
    void relightBlock(int i, int j, int k);

    bool field_40741_v;
    bool ownsBlocks;
};

} // namespace RevisionEngine
