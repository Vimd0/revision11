#pragma once

#include "world/level/block/Block.h"

namespace RevisionEngine
{

// Fence that blocks movement but not sight.
class BlockFence : public Block
{
    friend class Block;
public:
    BlockFence(int i, int j);
    BlockFence(int i, int j, Material* material);

    bool canPlaceBlockAt(World* world, int i, int j, int k) override;
    void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    int getRenderType() override;
    bool isFenceAt(IBlockAccess* iblockaccess, int i, int j, int k);
    bool shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    virtual RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
};

} // namespace RevisionEngine
