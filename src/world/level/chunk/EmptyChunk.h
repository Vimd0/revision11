#pragma once

#include "world/level/chunk/Chunk.h"

#include <cstdint>

namespace RevisionEngine
{

class Entity;
class TileEntity;
class World;

// Chunk placeholder that ignores all block and entity changes.
class EmptyChunk : public Chunk
{
public:
    EmptyChunk(World* world, int i, int j);
    EmptyChunk(World* world, std::uint8_t* abyte0, int i, int j);

    bool isAtLocation(int i, int j) override;
    int getHeightValue(int i, int j) override;
    void func_1014_a() override;
    void generateHeightMap() override;
    void generateSkylightMap() override;
    void func_4143_d() override;
    int getBlockID(int i, int j, int k) override;
    bool setBlockIDWithMetadata(int i, int j, int k, int l, int i1) override;
    bool setBlockID(int i, int j, int k, int l) override;
    int getBlockMetadata(int i, int j, int k) override;
    bool setBlockMetadata(int i, int j, int k, int l) override;
    int getSavedLightValue(EnumSkyBlock enumskyblock, int i, int j, int k) override;
    void setLightValue(EnumSkyBlock enumskyblock, int i, int j, int k, int l) override;
    int getBlockLightValue(int i, int j, int k, int l) override;
    void addEntity(Entity* entity) override;
    void removeEntity(Entity* entity) override;
    void removeEntityAtIndex(Entity* entity, int i) override;
    bool canBlockSeeTheSky(int i, int j, int k) override;
    TileEntity* getChunkBlockTileEntity(int i, int j, int k) override;
    void addTileEntity(TileEntity* tileentity) override;
    void setChunkBlockTileEntity(int i, int j, int k, TileEntity* tileentity) override;
    void removeChunkBlockTileEntity(int i, int j, int k) override;
    void onChunkLoad() override;
    void onChunkUnload() override;
    void setChunkModified() override;
    void getEntitiesWithinAABBForEntity(Entity* entity, RevisionEngine::util::AxisAlignedBB* axisalignedbb, std::vector<Entity*>& list) override;
    bool needsSaving(bool flag) override;
    int setChunkData(std::uint8_t* abyte0, int i, int j, int k, int l, int i1, int j1, int k1) override;
    RevisionEngine::util::Random* getRandomWithSeed(long l) override;
    bool isEmpty() override;
};

} // namespace RevisionEngine
