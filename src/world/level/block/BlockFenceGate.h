#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Fence gate that opens by hand or redstone.
class BlockFenceGate : public Block
{
    friend class Block;
public:
    BlockFenceGate(int i, int j);

    static bool isFenceGateOpen(int i);
    static int func_35290_f(int i);

    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;
    virtual bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    virtual RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    virtual void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    virtual bool shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    virtual void onBlockPlacedBy(World* world, int i, int j, int k, EntityLiving* entityliving) override;
    virtual bool blockActivated(World* world, int i, int j, int k, EntityPlayer* entityplayer) override;
    virtual void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
};

} // namespace RevisionEngine
