#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

class World;
class IBlockAccess;

// Lever that toggles redstone power.
class BlockLever : public Block
{
    friend class Block;
public:
    BlockLever(int i, int j);

    RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;
    bool canPlaceBlockOnSide(World* world, int i, int j, int k, int l) override;
    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    void onBlockPlaced(World* world, int i, int j, int k, int l) override;
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    void onBlockClicked(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    void onBlockRemoval(World* world, int i, int j, int k) override;
    bool isPoweringTo(World* world, int i, int j, int k, int l) override;
    bool isIndirectlyPoweringTo(World* world, int i, int j, int k, int l) override;
    bool canProvidePower() override;

private:
    bool checkIfAttachedToBlock(World* world, int i, int j, int k);
};

} // namespace RevisionEngine
