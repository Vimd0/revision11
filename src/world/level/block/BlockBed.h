#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine::util
{
class Random;
}

namespace RevisionEngine
{

class ChunkCoordinates;
class EntityPlayer;
class IBlockAccess;
class World;

// Bed that sets the spawn point and skips the night.
class BlockBed : public Block
{
    friend class Block;
public:
    inline static const int headBlockToFootBlockMap[4][2] = {{0, 1}, {-1, 0}, {0, -1}, {1, 0}};

    BlockBed(int i);

    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    int getBlockTextureFromSideAndMetadata(int i, int j) override;
    int getRenderType() override;
    bool renderAsNormalBlock() override;
    bool isOpaqueCube() override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    int getMobilityFlag() override;
    void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    void dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1) override;

    static int getDirectionFromMetadata(int i);
    static bool isBlockFootOfBed(int i);
    static bool isBedOccupied(int i);
    static void setBedOccupied(World* world, int i, int j, int k, bool flag);
    static ChunkCoordinates* getNearestEmptyChunkCoordinates(World* world, int i, int j, int k, int l);

private:
    void setBounds();
};

} // namespace RevisionEngine
