#pragma once

#include "world/level/block/BlockContainer.h"

namespace RevisionEngine::util
{
class AxisAlignedBB;
class Random;
}

namespace RevisionEngine
{

class TileEntity;
class TileEntityPiston;
class World;

// Moving block used while a piston pushes.
class BlockPistonMoving : public BlockContainer
{
    friend class Block;
public:
    BlockPistonMoving(int i);

    int getRenderType() override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int idDropped(int i, RevisionEngine::util::Random& random, int j) override;
    RevisionEngine::util::AxisAlignedBB* getAxisAlignedBB(World* world, int i, int j, int k, int l, float f, int i1);
    TileEntity* getBlockEntity() override;
    void onBlockAdded(World* world, int i, int j, int k) override;
    void onBlockRemoval(World* world, int i, int j, int k) override;
    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    bool canPlaceBlockOnSide(World* world, int i, int j, int k, int l) override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    void dropBlockAsItemWithChance(World* world, int i, int j, int k, int l, float f, int i1) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;

    static TileEntity* getNewTileEntity(int i, int j, int k, bool flag, bool flag1);

private:
    TileEntityPiston* getTileEntityAtLocation(IBlockAccess* iblockaccess, int i, int j, int k);
};

} // namespace RevisionEngine