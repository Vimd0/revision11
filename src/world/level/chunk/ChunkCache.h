#pragma once

#include "world/level/EnumSkyBlock.h"
#include "world/level/IBlockAccess.h"

namespace RevisionEngine
{

class Chunk;
class Material;
class TileEntity;
class World;
class WorldChunkManager;

// Block access over a small rectangle of loaded chunks.
class ChunkCache : public IBlockAccess
{
public:
    ChunkCache(World* world, int i, int j, int k, int l, int i1, int j1);
    ~ChunkCache();

    int getBlockId(int i, int j, int k) override;
    TileEntity* getBlockTileEntity(int i, int j, int k) override;
    float getBrightness(int i, int j, int k, int l) override;
    int getLightBrightnessForSkyBlocks(int i, int j, int k, int l) override;
    float getLightBrightness(int i, int j, int k) override;
    int getLightValue(int i, int j, int k);
    int getLightValueExt(int i, int j, int k, bool flag);
    int getBlockMetadata(int i, int j, int k) override;
    Material* getBlockMaterial(int i, int j, int k) override;
    WorldChunkManager* getWorldChunkManager() override;
    bool isBlockOpaqueCube(int i, int j, int k) override;
    bool isBlockNormalCube(int i, int j, int k) override;
    bool isAirBlock(int i, int j, int k) override;
    int getSkyBlockTypeBrightness(EnumSkyBlock enumskyblock, int i, int j, int k);
    int getSpecialBlockBrightness(EnumSkyBlock enumskyblock, int i, int j, int k);
    int getWorldHeight() override;

private:
    int chunkX;
    int chunkZ;
    int chunkArrayWidth;
    int chunkArrayDepth;
    Chunk** chunkArray;
    World* worldObj;
};

} // namespace RevisionEngine

