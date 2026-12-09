#pragma once

#include "world/level/block/BlockBreakable.h"

namespace RevisionEngine
{

class IBlockAccess;
class World;

// Nether portal that teleports entities.
class BlockPortal : public BlockBreakable
{
    friend class Block;
public:
    BlockPortal(int i, int j);

    RevisionEngine::util::AxisAlignedBB* getCollisionBoundingBoxFromPool(World* world, int i, int j, int k) override;
    void setBlockBoundsBasedOnState(IBlockAccess* iblockaccess, int i, int j, int k) override;
    bool isOpaqueCube() override;
    bool renderAsNormalBlock() override;
    bool tryToCreatePortal(World* world, int i, int j, int k);
    void onNeighborBlockChange(World* world, int i, int j, int k, int l) override;
    bool shouldSideBeRendered(IBlockAccess* iblockaccess, int i, int j, int k, int l) override;
    int quantityDropped(RevisionEngine::util::Random& random) override;
    int getRenderBlockPass() override;
    void onEntityCollidedWithBlock(World* world, int i, int j, int k, Entity* entity) override;
    void randomDisplayTick(World* world, int i, int j, int k, RevisionEngine::util::Random& random) override;
};

} // namespace RevisionEngine
